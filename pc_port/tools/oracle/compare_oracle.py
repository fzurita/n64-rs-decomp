#!/usr/bin/env python3
"""
compare_oracle.py — Headless Ares (BE) vs RS64 PC Port (LE) Differential Oracle Comparator.

Reads paired 8 MiB RDRAM snapshots (big-endian from rs_ares_oracle, little-endian from
pc_port_boot with RS_ORACLE_DUMP_DIR) plus optional rendered frames (.rgb24 vs .png),
normalizes endianness per field, and compares RS64 gameplay/AI/script/actor invariants:

  - Core game state: g_GameInfo (level, craft, flags, expansionPak), g_CurrentLevelId,
    g_LoopMode, g_MissionTime, g_FrameCount, g_MissionStats
  - Player craft state (g_Players / g_PlayerCraftVars): active, craftType, objId,
    pos(x,y,z), vel(x,y,z), health, maxHealth, yaw/pitch/roll, speed, statusFlags
  - Script state: g_ScriptFlags[128], g_GameCounters[128], g_ScriptBytes[32]
  - Active actor pool (nodes_pool -> GameObj[0..2047]): entity counts grouped by
    handler symbol name, plus per-actor (id, flags, pos, vel, ai.mode, ai.moveMode)
  - Optional visual diff: PSNR / MAE between Ares .rgb24 and RS64 .png frames

Usage:
  python3 pc_port/tools/oracle/compare_oracle.py \\
      --ares-dir <dir> --pc-dir <dir> [--map decomp/build/rs_game.map] [--json out.json]
"""
import argparse
import glob
import json
import math
import os
import re
import struct
import zlib
from collections import Counter

# RS64 retail VAs (identical in Ares BE RDRAM and RS64 LE sparse guest VA mirror)
VA_G_GAMEINFO         = 0x80121710
VA_G_CURRENT_LEVEL_ID = 0x80121740
VA_G_MISSION_STATS    = 0x80121748
VA_G_MISSION_TIME     = 0x80121774
VA_NODES_POOL         = 0x80121780
VA_G_PLAYERS          = 0x80128988
VA_G_PLAYER_CRAFT     = 0x8012898C
VA_G_GAME_COUNTERS    = 0x80128C30
VA_G_SCRIPT_FLAGS     = 0x80129470
VA_G_FRAME_COUNT      = 0x801298E0
VA_G_OBJ_LIST_IDS     = 0x8012A130
VA_G_SCRIPT_BYTES     = 0x8012A598
VA_G_LOOP_MODE        = 0x800FE610

class RdramView:
    def __init__(self, data: bytes, big_endian: bool):
        self.data = data
        self.be = big_endian
        self.e = ">" if big_endian else "<"
        self.size = len(data)

    def phys(self, va: int):
        if 0x80000000 <= va < 0x80000000 + self.size:
            return va - 0x80000000
        return None

    def u8(self, va: int) -> int:
        p = self.phys(va)
        return self.data[p] if p is not None and p + 1 <= self.size else 0

    def s8(self, va: int) -> int:
        p = self.phys(va)
        return struct.unpack_from("b", self.data, p)[0] if p is not None and p + 1 <= self.size else 0

    def u16(self, va: int) -> int:
        p = self.phys(va)
        return struct.unpack_from(self.e + "H", self.data, p)[0] if p is not None and p + 2 <= self.size else 0

    def s16(self, va: int) -> int:
        p = self.phys(va)
        return struct.unpack_from(self.e + "h", self.data, p)[0] if p is not None and p + 2 <= self.size else 0

    def u32(self, va: int) -> int:
        p = self.phys(va)
        return struct.unpack_from(self.e + "I", self.data, p)[0] if p is not None and p + 4 <= self.size else 0

    def s32(self, va: int) -> int:
        p = self.phys(va)
        return struct.unpack_from(self.e + "i", self.data, p)[0] if p is not None and p + 4 <= self.size else 0

    def f32(self, va: int) -> float:
        p = self.phys(va)
        if p is None or p + 4 > self.size:
            return 0.0
        v = struct.unpack_from(self.e + "f", self.data, p)[0]
        return v if math.isfinite(v) else 0.0

    def vec3f(self, va: int):
        return [round(self.f32(va), 4), round(self.f32(va + 4), 4), round(self.f32(va + 8), 4)]


def load_sym_map(map_path: str):
    syms = {}
    if not map_path or not os.path.exists(map_path):
        return syms
    rx = re.compile(r"^\s*0x(80[0-9a-fA-F]{6})\s+([A-Za-z_][A-Za-z0-9_]*)\s*$")
    with open(map_path, "r", errors="ignore") as f:
        for line in f:
            m = rx.match(line)
            if m:
                syms[int(m.group(1), 16)] = m.group(2)
    return syms


def load_pc_bin_syms(pc_bin: str):
    """Load host symbol table from -no-pie pc_port_boot ELF via nm for PC actor handler matching."""
    syms = {}
    if not pc_bin or not os.path.exists(pc_bin):
        return syms
    import subprocess
    r = subprocess.run(["nm", "-n", pc_bin], capture_output=True, text=True)
    if r.returncode != 0:
        return syms
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] in ("T", "t", "W", "w"):
            try:
                addr = int(parts[0], 16)
                name = parts[2]
                if name.startswith("__real_"):
                    name = name[7:]
                elif name.startswith("__wrap_"):
                    name = name[7:]
                syms[addr] = name
            except ValueError:
                pass
    return syms


def extract_invariants(mem: RdramView, syms: dict, is_pc: bool = False):
    inv = {}
    inv["game_info"] = {
        "level": mem.u8(VA_G_GAMEINFO + 0x00),
        "craft": mem.u8(VA_G_GAMEINFO + 0x01),
        "flags": mem.u32(VA_G_GAMEINFO + 0x10),
        "expansion_pak": mem.u8(VA_G_GAMEINFO + 0x23),
    }
    inv["current_level_id"] = mem.s32(VA_G_CURRENT_LEVEL_ID)
    inv["loop_mode"] = mem.s32(VA_G_LOOP_MODE)
    inv["mission_time"] = round(mem.f32(VA_G_MISSION_TIME), 4)
    inv["frame_count"] = mem.s32(VA_G_FRAME_COUNT)

    # PlayerCraftVars at g_PlayerCraftVars (0x8012898C)
    pc = VA_G_PLAYER_CRAFT
    inv["player"] = {
        "active": mem.u8(VA_G_PLAYERS + 0x00),
        "player_obj_id": mem.u16(VA_G_PLAYERS + 0x02),
        "pos": mem.vec3f(pc + 0x04),
        "vel": mem.vec3f(pc + 0x28),
        "craft_type": mem.u16(pc + 0xB4),
        "obj_id": mem.u16(pc + 0xB6),
        "health": round(mem.f32(pc + 0xC0), 4),
        "max_health": round(mem.f32(pc + 0xC4), 4),
        "yaw_pitch_roll": [round(mem.f32(pc + 0xCC), 4), round(mem.f32(pc + 0xD0), 4), round(mem.f32(pc + 0xD4), 4)],
        "speed": round(mem.f32(pc + 0xE8), 4),
        "target_speed": round(mem.f32(pc + 0xEC), 4),
        "status_flags": mem.u16(pc + 0x180),
    }

    # Script state (non-zero entries)
    inv["script_flags_nz"] = {
        i: mem.u8(VA_G_SCRIPT_FLAGS + i) for i in range(128) if mem.u8(VA_G_SCRIPT_FLAGS + i) != 0
    }
    inv["game_counters_nz"] = {
        i: mem.s32(VA_G_GAME_COUNTERS + i * 4) for i in range(128) if mem.s32(VA_G_GAME_COUNTERS + i * 4) != 0
    }
    inv["script_bytes_nz"] = {
        i: mem.u8(VA_G_SCRIPT_BYTES + i) for i in range(32) if mem.u8(VA_G_SCRIPT_BYTES + i) != 0
    }

    # Active actor pool (nodes_pool -> VoidPoolNode[2048]), deduplicated by GameObj VA
    pool_va = mem.u32(VA_NODES_POOL)
    actors = []
    seen_objs = set()
    handler_counts = Counter()
    if mem.phys(pool_va) is not None:
        for slot in range(0x800):
            obj_va = mem.u32(pool_va + slot * 8)
            if obj_va == 0 or obj_va in seen_objs or mem.phys(obj_va) is None:
                continue
            handler_va = mem.u32(obj_va + 0x00)
            if is_pc:
                if handler_va == 0 or (handler_va not in syms and not (0x80000400 <= handler_va < 0x80800000)):
                    continue
            else:
                if handler_va < 0x80000400 or handler_va >= 0x80800000:
                    continue
            seen_objs.add(obj_va)
            frame_va = mem.u32(obj_va + 0x08)
            ai_va = mem.u32(obj_va + 0x10)
            flags = mem.u16(obj_va + 0x14)
            oid = mem.u16(obj_va + 0x16)
            hname = syms.get(handler_va, f"0x{handler_va:08x}")
            if hname.startswith("ovl0_") and hname.endswith("_ref"):
                hname = hname[5:-4]
            handler_counts[hname] += 1
            pos = mem.vec3f(frame_va) if mem.phys(frame_va) is not None else None
            vel = mem.vec3f(frame_va + 0x24) if mem.phys(frame_va) is not None else None
            ai_info = None
            if mem.phys(ai_va) is not None:
                ai_info = {
                    "move_flags": mem.s16(ai_va + 0x110),
                    "move_mode": mem.s8(ai_va + 0x112),
                    "mode": mem.s16(ai_va + 0x19A),
                }
            actors.append({
                "slot": slot,
                "id": oid,
                "handler": hname,
                "flags": flags,
                "pos": pos,
                "vel": vel,
                "ai": ai_info,
            })

    inv["actor_count"] = len(actors)
    inv["actor_handlers"] = dict(sorted(handler_counts.items()))
    inv["actors_sample"] = actors[:64]
    return inv


def read_png_rgb(path: str):
    data = open(path, "rb").read()
    pos = 8
    idat = bytearray()
    w = h = 0
    while pos < len(data):
        ln, typ = struct.unpack_from(">I4s", data, pos)
        pos += 8
        chunk = data[pos : pos + ln]
        pos += ln + 4
        if typ == b"IHDR":
            w, h = struct.unpack_from(">II", chunk, 0)
        elif typ == b"IDAT":
            idat.extend(chunk)
    raw = zlib.decompress(bytes(idat))
    bpp = 4 if len(raw) == h * (1 + w * 4) else 3
    stride = w * bpp
    img = bytearray(h * stride)
    for y in range(h):
        ft = raw[y * (1 + stride)]
        row = raw[y * (1 + stride) + 1 : (y + 1) * (1 + stride)]
        out = y * stride
        for x in range(stride):
            a = img[out + x - bpp] if x >= bpp else 0
            b = img[out - stride + x] if y > 0 else 0
            c = img[out - stride + x - bpp] if (x >= bpp and y > 0) else 0
            v = row[x]
            if ft == 1: v = (v + a) & 0xFF
            elif ft == 2: v = (v + b) & 0xFF
            elif ft == 3: v = (v + ((a + b) >> 1)) & 0xFF
            elif ft == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                v = (v + pr) & 0xFF
            img[out + x] = v
    if bpp == 4:
        rgb = bytearray(w * h * 3)
        rgb[0::3] = img[0::4]
        rgb[1::3] = img[1::4]
        rgb[2::3] = img[2::4]
        return w, h, bytes(rgb)
    return w, h, bytes(img)


def compare_rgb_downsampled(rgb_a, wa, ha, rgb_b, wb, hb, grid=64):
    """Compare two RGB images resampled onto a grid x grid canvas (handles SD vs HD)."""
    abs_err = 0.0
    sq_err = 0.0
    n = grid * grid * 3
    for gy in range(grid):
        ya = int((gy + 0.5) * ha / grid)
        yb = int((gy + 0.5) * hb / grid)
        for gx in range(grid):
            xa = int((gx + 0.5) * wa / grid)
            xb = int((gx + 0.5) * wb / grid)
            oa = (ya * wa + xa) * 3
            ob = (yb * wb + xb) * 3
            for c in range(3):
                d = abs(rgb_a[oa + c] - rgb_b[ob + c])
                abs_err += d
                sq_err += d * d
    mae = abs_err / n
    mse = sq_err / n
    psnr = 99.0 if mse < 1e-9 else 10.0 * math.log10((255.0 * 255.0) / mse)
    return {"mae": round(mae, 2), "psnr_db": round(psnr, 2)}


def parse_dump_time(path: str):
    m = re.search(r"_t([0-9]+\.[0-9]+)s", os.path.basename(path))
    return float(m.group(1)) if m else 0.0


def diff_invariants(ares_inv, pc_inv):
    diffs = []
    if ares_inv["game_info"] != pc_inv["game_info"]:
        diffs.append(f"game_info: ares={ares_inv['game_info']} pc={pc_inv['game_info']}")
    if ares_inv["current_level_id"] != pc_inv["current_level_id"]:
        diffs.append(f"level_id: ares={ares_inv['current_level_id']} pc={pc_inv['current_level_id']}")
    # g_LoopMode (0x800FE610) is in ovl0 BSS, so only valid when gameplay (ovl0) is active
    if ares_inv["player"]["active"] and pc_inv["player"]["active"] and ares_inv["loop_mode"] != pc_inv["loop_mode"]:
        diffs.append(f"loop_mode: ares={ares_inv['loop_mode']} pc={pc_inv['loop_mode']}")

    ap, pp = ares_inv["player"], pc_inv["player"]
    pos_dist = math.sqrt(sum((a - b) ** 2 for a, b in zip(ap["pos"], pp["pos"])))
    vel_dist = math.sqrt(sum((a - b) ** 2 for a, b in zip(ap["vel"], pp["vel"])))
    if ap["active"] != pp["active"] or ap["craft_type"] != pp["craft_type"]:
        diffs.append(f"player active/craft: ares=({ap['active']},{ap['craft_type']}) pc=({pp['active']},{pp['craft_type']})")
    if abs(ap["health"] - pp["health"]) > 1e-3 or abs(ap["max_health"] - pp["max_health"]) > 1e-3:
        diffs.append(f"player health: ares={ap['health']}/{ap['max_health']} pc={pp['health']}/{pp['max_health']}")
    if pos_dist > 0.5:
        diffs.append(f"player pos delta={pos_dist:.3f}: ares={ap['pos']} pc={pp['pos']}")
    if vel_dist > 0.5:
        diffs.append(f"player vel delta={vel_dist:.3f}: ares={ap['vel']} pc={pp['vel']}")

    if ares_inv["script_flags_nz"] != pc_inv["script_flags_nz"]:
        diffs.append(f"script_flags: ares={ares_inv['script_flags_nz']} pc={pc_inv['script_flags_nz']}")
    if ares_inv["game_counters_nz"] != pc_inv["game_counters_nz"]:
        diffs.append(f"game_counters: ares={ares_inv['game_counters_nz']} pc={pc_inv['game_counters_nz']}")

    ah, ph = ares_inv["actor_handlers"], pc_inv["actor_handlers"]
    if ah != ph:
        only_a = {k: ah[k] - ph.get(k, 0) for k in ah if ah[k] != ph.get(k, 0)}
        only_p = {k: ph[k] - ah.get(k, 0) for k in ph if ph[k] != ah.get(k, 0)}
        diffs.append(f"actors total ares={ares_inv['actor_count']} pc={pc_inv['actor_count']} delta_ares={only_a} delta_pc={only_p}")

    return {
        "mission_time_ares": ares_inv["mission_time"],
        "mission_time_pc": pc_inv["mission_time"],
        "frame_count_ares": ares_inv["frame_count"],
        "frame_count_pc": pc_inv["frame_count"],
        "player_pos_delta": round(pos_dist, 4),
        "player_vel_delta": round(vel_dist, 4),
        "actor_count_ares": ares_inv["actor_count"],
        "actor_count_pc": pc_inv["actor_count"],
        "diffs": diffs,
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--ares-dir", required=True)
    ap.add_argument("--pc-dir", required=True)
    ap.add_argument("--map", default="decomp/build/rs_game.map")
    ap.add_argument("--pc-bin", default="pc_port/build_offline/pc_port_boot")
    ap.add_argument("--json", default="")
    args = ap.parse_args()

    syms = load_sym_map(args.map)
    pc_syms = dict(syms)
    pc_syms.update(load_pc_bin_syms(args.pc_bin))
    ares_bins = sorted(glob.glob(os.path.join(args.ares_dir, "rdram_*.bin")), key=parse_dump_time)
    pc_bins = sorted(glob.glob(os.path.join(args.pc_dir, "rdram_*.bin")), key=parse_dump_time)

    if not ares_bins or not pc_bins:
        print(f"ERROR: found {len(ares_bins)} Ares dumps and {len(pc_bins)} PC dumps")
        return 2

    # Pair each Ares dump with nearest-timestamp PC dump
    report = {"pairs": []}
    print(f"=== RS64 Headless Ares vs PC Port Differential Oracle ({len(ares_bins)} snapshots) ===")
    for ab in ares_bins:
        ta = parse_dump_time(ab)
        pb = min(pc_bins, key=lambda p: abs(parse_dump_time(p) - ta))
        tp = parse_dump_time(pb)
        a_mem = RdramView(open(ab, "rb").read(), big_endian=True)
        p_mem = RdramView(open(pb, "rb").read(), big_endian=False)
        a_inv = extract_invariants(a_mem, syms, is_pc=False)
        p_inv = extract_invariants(p_mem, pc_syms, is_pc=True)
        d = diff_invariants(a_inv, p_inv)
        entry = {
            "ares_file": os.path.basename(ab),
            "pc_file": os.path.basename(pb),
            "t_ares": ta,
            "t_pc": tp,
            "ares": a_inv,
            "pc": p_inv,
            "comparison": d,
        }
        report["pairs"].append(entry)
        status = "MATCH" if not d["diffs"] else f"{len(d['diffs'])} DIFF(S)"
        print(f"\n[t_ares={ta:.2f}s vs t_pc={tp:.2f}s] {status}")
        print(f"  level={a_inv['current_level_id']}/{p_inv['current_level_id']} "
              f"loop={a_inv['loop_mode']}/{p_inv['loop_mode']} "
              f"mission_t={a_inv['mission_time']:.2f}s/{p_inv['mission_time']:.2f}s "
              f"frames={a_inv['frame_count']}/{p_inv['frame_count']}")
        print(f"  player: active={a_inv['player']['active']}/{p_inv['player']['active']} "
              f"craft={a_inv['player']['craft_type']}/{p_inv['player']['craft_type']} "
              f"hp={a_inv['player']['health']}/{p_inv['player']['health']} "
              f"pos_delta={d['player_pos_delta']} vel_delta={d['player_vel_delta']}")
        print(f"  actors: ares={a_inv['actor_count']} pc={p_inv['actor_count']}")
        for msg in d["diffs"]:
            print(f"    DIFF: {msg}")

    # Optional visual frame comparison (Ares .rgb24 vs PC .png), paired by timestamp when available
    ares_frames = sorted(glob.glob(os.path.join(args.ares_dir, "frame_*.rgb24")), key=parse_dump_time)
    pc_pngs = sorted(glob.glob(os.path.join(args.pc_dir, "*.png")), key=parse_dump_time)
    if ares_frames and pc_pngs:
        print(f"\n=== Visual Frame Diff ({len(ares_frames)} Ares frames vs {len(pc_pngs)} PC PNGs) ===")
        vdiffs = []
        has_pc_times = any(parse_dump_time(p) > 0.0 for p in pc_pngs)
        for idx, af in enumerate(ares_frames):
            m = re.search(r"_(\d+)x(\d+)\.rgb24$", af)
            if not m:
                continue
            wa, ha = int(m.group(1)), int(m.group(2))
            rgb_a = open(af, "rb").read()
            if has_pc_times:
                ta = parse_dump_time(af)
                pf = min(pc_pngs, key=lambda p: abs(parse_dump_time(p) - ta))
            else:
                pf = pc_pngs[min(idx, len(pc_pngs) - 1)]
            wb, hb, rgb_b = read_png_rgb(pf)
            metrics = compare_rgb_downsampled(rgb_a, wa, ha, rgb_b, wb, hb)
            vdiffs.append({"ares": os.path.basename(af), "pc": os.path.basename(pf), **metrics})
            print(f"  {os.path.basename(af)} vs {os.path.basename(pf)}: MAE={metrics['mae']} PSNR={metrics['psnr_db']} dB")
        report["visual"] = vdiffs

    if args.json:
        with open(args.json, "w") as f:
            json.dump(report, f, indent=2)
        print(f"\nWrote JSON report: {args.json}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
