#!/usr/bin/env python3
"""rs_symdb.py — Symbol database & MIPS O32 ABI inference for RS64 (NRSE Rev A, USA)."""
import json
import os
import re

RS_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RS_ROOT = os.path.dirname(RS_DECOMP)
RS_ROM = os.path.join(RS_ROOT, "Star Wars - Rogue Squadron (USA) (Rev A).z64")

SEG_CFG = json.load(open(os.path.join(RS_DECOMP, "config", "segments.json")))["segments"]

MAIN_VMA_START = 0x80000400
MAIN_VMA_END = 0x800960E0
MAIN_BSS_START = 0x800FEDF0
MAIN_BSS_END = 0x80145D90

OVL_VMA_START = 0x800960E0

# Group definitions: each group has its own code segments and rodata/data segments
GROUPS = {
    "main": {
        "code_segs": ["main_text1", "main_text_lib", "main_text2", "main_text3"],
        "data_segs": ["main_rodata1", "main_data1", "main_data2"],
        "vma_end": MAIN_BSS_END,
        "ovl_prefix": "",
    },
    "ovl0": {
        "code_segs": ["ovl0_text"],
        "data_segs": ["ovl0_rodata", "ovl0_data"],
        "vma_end": 0x800FEDF0,
        "ovl_prefix": "ovl0_",
    },
    "ovl1": {
        "code_segs": ["ovl1_text"],
        "data_segs": ["ovl1_rodata", "ovl1_data"],
        "vma_end": 0x800C17A0,
        "ovl_prefix": "ovl1_",
    },
    "ovl2": {
        "code_segs": ["ovl2_text"],
        "data_segs": ["ovl2_rodata", "ovl2_data"],
        "vma_end": 0x800A2ED0,
        "ovl_prefix": "ovl2_",
    },
}


def seg_bounds(seg_name: str):
    sc = SEG_CFG[seg_name]
    v0 = int(sc["vma"], 16)
    return v0, v0 + sc["size"], sc["rom_off"], sc["section"]


def vma_to_foff(vma: int, group: str = "main") -> int:
    # Check main segments first
    for s in ("main_boot", "main_rodata1", "main_text1", "rsp_gfx_ucode", "main_text_lib",
              "main_data1", "main_text2", "rsp_asp_ucode", "main_text3", "main_data2"):
        v0, v1, r0, _ = seg_bounds(s)
        if v0 <= vma < v1:
            return r0 + (vma - v0)
    if group in ("ovl0", "ovl1", "ovl2"):
        for s in (f"{group}_rodata", f"{group}_text", f"{group}_data"):
            v0, v1, r0, _ = seg_bounds(s)
            if v0 <= vma < v1:
                return r0 + (vma - v0)
    raise ValueError(f"VMA {vma:#x} outside ROM image for group {group}")


def is_ro_data_vma(vma: int, group: str = "main") -> bool:
    for s in ("main_rodata1", "main_data1", "main_data2"):
        v0, v1, _, _ = seg_bounds(s)
        if v0 <= vma < v1:
            return True
    if group in ("ovl0", "ovl1", "ovl2"):
        for s in (f"{group}_rodata", f"{group}_data"):
            v0, v1, _, _ = seg_bounds(s)
            if v0 <= vma < v1:
                return True
    return False


def is_code_vma(vma: int, group: str = "main") -> bool:
    for s in GROUPS["main"]["code_segs"]:
        v0, v1, _, _ = seg_bounds(s)
        if v0 <= vma < v1:
            return True
    if group in ("ovl0", "ovl1", "ovl2"):
        for s in GROUPS[group]["code_segs"]:
            v0, v1, _, _ = seg_bounds(s)
            if v0 <= vma < v1:
                return True
    return False


class RSSymDB:
    def __init__(self, group: str = "main", decomp_dir: str = RS_DECOMP):
        self.group = group
        self.decomp_dir = decomp_dir
        self.ovl_prefix = GROUPS[group]["ovl_prefix"]
        self.fn_names = {}      # vma -> name
        self.data_names = {}    # vma -> name
        self.all_symbols = {}   # vma -> name
        self.global_types = {}  # vma -> ctype
        self.matched_vmas = set()
        self.funcs = []         # [(vma, size, name, seg_name, section)]

        # 1. Load linker/symbol_addrs.ld
        ld_path = os.path.join(decomp_dir, "linker", "symbol_addrs.ld")
        if os.path.exists(ld_path):
            for line in open(ld_path):
                m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
                if m:
                    nm, addr = m.group(1), int(m.group(2), 16)
                    # Only load overlay symbols that belong to our group!
                    if OVL_VMA_START <= addr < MAIN_BSS_START:
                        if group == "main" or not nm.startswith(self.ovl_prefix):
                            continue
                    self.all_symbols.setdefault(addr, nm)
                    if is_code_vma(addr, group):
                        self.fn_names.setdefault(addr, nm)
                    else:
                        self.data_names.setdefault(addr, nm)

        # 2. Load build/rs_game.map for matched symbols
        map_path = os.path.join(decomp_dir, "build", "rs_game.map")
        if os.path.exists(map_path):
            cur_out_sec = ""
            for line in open(map_path):
                ms = re.match(r"^(\.[A-Za-z0-9_.]+)\s+0x", line)
                if ms:
                    cur_out_sec = ms.group(1)
                m = re.match(r"^\s+0x0*([0-9a-fA-F]{8})\s+([A-Za-z_][A-Za-z0-9_]*)\s*$", line)
                if m:
                    addr = int(m.group(1), 16)
                    nm = m.group(2)
                    if cur_out_sec.startswith(".ovl") and not cur_out_sec.startswith(f".{group}."):
                        continue
                    self.all_symbols[addr] = nm
                    if is_code_vma(addr, group):
                        self.fn_names[addr] = nm
                    else:
                        self.data_names[addr] = nm

        # 3. Track matched ranges for our group's sections
        tu_map_p = os.path.join(decomp_dir, "config", "tu_map.json")
        matched_by_sec = {}
        if os.path.exists(tu_map_p):
            for t in json.load(open(tu_map_p)).get("tus", []):
                tv = int(t["text_vma"], 0)
                ts = int(t["text_size"])
                matched_by_sec.setdefault(t["section"], []).append((tv, tv + ts))

        # 4. Load config/functions.json
        fn_cat = json.load(open(os.path.join(decomp_dir, "config", "functions.json")))
        # Register main function names first (always visible to overlays!)
        for seg_name in GROUPS["main"]["code_segs"]:
            _, _, _, sec = seg_bounds(seg_name)
            for f in fn_cat.get(seg_name, []):
                vma = int(f["vma"], 0)
                sz = int(f["size"])
                nm = self.fn_names.get(vma) or f"func_{vma:08x}"
                self.fn_names[vma] = nm
                self.all_symbols.setdefault(vma, nm)
                if group == "main":
                    for ms, me in matched_by_sec.get(sec, []):
                        if ms <= vma < me:
                            self.matched_vmas.add(vma)
                            break
                    self.funcs.append((vma, sz, nm, seg_name, sec))

        if group in ("ovl0", "ovl1", "ovl2"):
            for seg_name in GROUPS[group]["code_segs"]:
                _, _, _, sec = seg_bounds(seg_name)
                for f in fn_cat.get(seg_name, []):
                    vma = int(f["vma"], 0)
                    sz = int(f["size"])
                    nm = self.fn_names.get(vma) or f"{self.ovl_prefix}func_{vma:08x}"
                    self.fn_names[vma] = nm
                    self.all_symbols[vma] = nm
                    for ms, me in matched_by_sec.get(sec, []):
                        if ms <= vma < me:
                            self.matched_vmas.add(vma)
                            break
                    self.funcs.append((vma, sz, nm, seg_name, sec))

        self.funcs.sort(key=lambda x: x[0])

    def ensure_data_symbol(self, vma: int) -> str:
        if vma in self.all_symbols:
            return self.all_symbols[vma]
        if OVL_VMA_START <= vma < MAIN_BSS_START and self.ovl_prefix:
            nm = f"{self.ovl_prefix}D_{vma:08x}"
        else:
            nm = f"D_{vma:08x}"
        self.data_names[vma] = nm
        self.all_symbols[vma] = nm
        return nm


def insn_gpr_effects(w: int):
    op = (w >> 26) & 0x3F
    rs = (w >> 21) & 0x1F
    rt = (w >> 16) & 0x1F
    rd = (w >> 11) & 0x1F
    fn = w & 0x3F
    reads, writes, base = set(), set(), None
    if w == 0:
        return reads, writes, base
    if op == 0x00:
        if fn in (0x00, 0x02, 0x03):
            reads.add(rt)
            if rd != 0: writes.add(rd)
        elif fn == 0x08:
            reads.add(rs)
        elif fn == 0x09:
            reads.add(rs)
            if rd != 0: writes.add(rd)
        elif fn in (0x10, 0x12):
            if rd != 0: writes.add(rd)
        elif fn in (0x11, 0x13):
            reads.add(rs)
        elif fn in (0x18, 0x19, 0x1A, 0x1B):
            reads.update((rs, rt))
        elif fn not in (0x0C, 0x0D):
            reads.update((rs, rt))
            if rd != 0: writes.add(rd)
    elif op == 0x01:
        reads.add(rs)
    elif op in (0x04, 0x05, 0x14, 0x15):
        reads.update((rs, rt))
    elif op in (0x06, 0x07, 0x16, 0x17):
        reads.add(rs)
    elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E):
        reads.add(rs)
        if rt != 0: writes.add(rt)
    elif op == 0x0F:
        if rt != 0: writes.add(rt)
    elif op in (0x10, 0x11):
        if rs in (0, 2) and rt != 0: writes.add(rt)
        elif rs in (4, 6): reads.add(rt)
    elif op in (0x1A, 0x1B, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x37):
        reads.add(rs); base = rs
        if rt != 0: writes.add(rt)
    elif op in (0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x3F):
        reads.update((rs, rt)); base = rs
    elif op in (0x31, 0x35, 0x39, 0x3D):
        reads.add(rs); base = rs
    reads.discard(0); writes.discard(0)
    return reads, writes, base


def insn_fpr_effects(w: int):
    op = (w >> 26) & 0x3F
    fmt = (w >> 21) & 0x1F
    ft = (w >> 16) & 0x1F
    fs = (w >> 11) & 0x1F
    fd = (w >> 6) & 0x1F
    fn = w & 0x3F
    reads, writes, mtc1 = {}, {}, None
    if op == 0x11:
        if fmt == 0:
            reads[fs] = "s"
        elif fmt == 4:
            writes[fs] = "s"; mtc1 = (ft, fs)
        elif fmt in (16, 17):
            k = "s" if fmt == 16 else "d"
            if fn in (0x00, 0x01, 0x02, 0x03):
                reads[fs] = k; reads[ft] = k; writes[fd] = k
            elif fn in (0x04, 0x05, 0x06, 0x07, 0x20, 0x21, 0x24, 0x0C, 0x0D, 0x0E, 0x0F):
                reads[fs] = k
                if fn == 0x20: writes[fd] = "s"
                elif fn == 0x21: writes[fd] = "d"
                elif fn in (0x0C, 0x0D, 0x0E, 0x0F, 0x24): writes[fd] = "w"
                else: writes[fd] = k
            elif fn >= 0x30:
                reads[fs] = k; reads[ft] = k
        elif fmt in (20, 21):
            reads[fs] = "w"
            if fn == 0x20: writes[fd] = "s"
            elif fn == 0x21: writes[fd] = "d"
    elif op == 0x31: writes[ft] = "s"
    elif op == 0x35: writes[ft] = "d"
    elif op == 0x39: reads[ft] = "s"
    elif op == 0x3D: reads[ft] = "d"
    return reads, writes, mtc1


def infer_global_types_from_rom(rom: bytes, fstart: int, size: int) -> dict:
    votes = {}
    reg_hi = {}
    op_type = {
        0x20: "s8", 0x24: "u8", 0x28: "u8",
        0x21: "s16", 0x25: "u16", 0x29: "u16",
        0x23: "s32", 0x2B: "s32",
        0x31: "f32", 0x39: "f32",
        0x35: "f64", 0x3D: "f64",
    }
    for off in range(0, size, 4):
        w = int.from_bytes(rom[fstart + off : fstart + off + 4], "big")
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        rt = (w >> 16) & 0x1F
        imm = w & 0xFFFF
        simm = imm - 0x10000 if (imm & 0x8000) else imm
        if op == 0x0F and rs == 0 and rt != 0:
            reg_hi[rt] = imm
            continue
        if rs in reg_hi and op in op_type:
            hi = reg_hi[rs]
            cand = ((hi << 16) + simm) & 0xFFFFFFFF
            if (((cand + 0x8000) >> 16) & 0xFFFF) == hi:
                votes.setdefault(cand, {})
                t = op_type[op]
                votes[cand][t] = votes[cand].get(t, 0) + 1
        if op == 0x00 and (w & 0x3F) not in (0x08, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D):
            reg_hi.pop((w >> 11) & 0x1F, None)
        elif op == 0x03 or (op in (0x01, 0x02, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17)):
            reg_hi.clear()
        elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E) or op in range(0x20, 0x28):
            reg_hi.pop(rt, None)

    out = {}
    for cand, cnts in votes.items():
        for t in ("f64", "f32", "s32", "s16", "u16", "s8", "u8"):
            if t in cnts:
                out[cand] = t
                break
    return out


def infer_all_abi_signatures(rom: bytes, db: RSSymDB) -> dict:
    caller_reads = {}
    for vma, sz, _, _, _ in db.funcs:
        f0 = vma_to_foff(vma, db.group)
        nw = sz // 4
        words = [int.from_bytes(rom[f0 + 4 * i : f0 + 4 * i + 4], "big") for i in range(nw)]
        for i, w in enumerate(words):
            if (w >> 26) != 0x03:
                continue
            tgt = ((vma + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if tgt not in db.fn_names:
                continue
            st = caller_reads.setdefault(tgt, {"f32": 0, "f64": 0, "v0": 0, "calls": 0})
            st["calls"] += 1
            f0_live = v0_live = True
            for j in range(i + 2, min(nw, i + 32)):
                wj = words[j]
                rg, wg, _ = insn_gpr_effects(wj)
                rf, wf, _ = insn_fpr_effects(wj)
                if f0_live:
                    if 0 in rf:
                        st["f64" if rf[0] == "d" else "f32"] += 1
                        f0_live = False
                    elif 0 in wf:
                        f0_live = False
                if v0_live:
                    if 2 in rg:
                        st["v0"] += 1
                        v0_live = False
                    elif 2 in wg:
                        v0_live = False
                opj = (wj >> 26) & 0x3F
                if opj in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (opj == 0 and (wj & 0x3F) in (0x08, 0x09)):
                    break

    sigs = {}
    for vma, sz, nm, _, _ in db.funcs:
        f0 = vma_to_foff(vma, db.group)
        nw = sz // 4
        words = [int.from_bytes(rom[f0 + 4 * i : f0 + 4 * i + 4], "big") for i in range(nw)]
        writes_v0 = False
        writes_f0 = None
        reads_a = set()
        reads_f12_14 = {}
        written_g = set()
        written_f = set()
        for w in words[:min(nw, 64)]:
            rg, wg, _ = insn_gpr_effects(w)
            rf, wf, _ = insn_fpr_effects(w)
            if 2 in wg: writes_v0 = True
            if 0 in wf: writes_f0 = "f64" if wf[0] == "d" else "f32"
            for r in rg:
                if 4 <= r <= 7 and r not in written_g: reads_a.add(r)
            for fr, fk in rf.items():
                if fr in (12, 14) and fr not in written_f:
                    reads_f12_14[fr] = "f64" if fk == "d" else "f32"
            written_g |= wg
            written_f |= set(wf.keys())

        cr = caller_reads.get(vma, {})
        if cr.get("f64", 0) > 0 and writes_f0:
            ret, ret_proven = "f64", True
        elif cr.get("f32", 0) > 0 and writes_f0:
            ret, ret_proven = "f32", True
        elif cr.get("v0", 0) > 0:
            ret, ret_proven = "s32", True
        elif not writes_v0 and not writes_f0 and cr.get("calls", 0) >= 1:
            ret, ret_proven = "void", True
        else:
            ret, ret_proven = (writes_f0 or ("s32" if writes_v0 else "void")), False

        params = []
        if 12 in reads_f12_14:
            params.append(reads_f12_14[12])
            if 14 in reads_f12_14:
                params.append(reads_f12_14[14])
        elif reads_a:
            mx = max(reads_a)
            for r in range(4, mx + 1):
                params.append("s32")
        pstr = ", ".join(params) if params else ""
        sigs[vma] = {
            "name": nm,
            "ret": ret,
            "ret_proven": ret_proven,
            "params": params,
            "decl": f"extern {ret} {nm}({pstr});",
        }
    return sigs
