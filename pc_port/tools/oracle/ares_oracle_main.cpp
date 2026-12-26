// rs_ares_oracle — Headless Ares differential oracle for RS64 (n64-rs-decomp).
//
// Runs a retail big-endian N64 ROM (.z64) through Ares's cycle-accurate N64
// core with deterministic controller input (--pad-script=<events.csv>), and
// snapshots both raw 8 MiB big-endian RDRAM (--dump-rdram-at / --dump-rdram-every)
// and rendered RGB24 frames (--target-seconds) for side-by-side comparison
// against RS64's native pc_port_boot via compare_oracle.py.
//
// Build: bash pc_port/tools/oracle/build_ares_oracle.sh

#include <nall/nall.hpp>
#include <nall/main.hpp>
#include <ares/ares.hpp>
#include <mia/mia.hpp>

namespace ares {
#include <ares/inline.hpp>
Scheduler scheduler;
}

#include <n64/n64.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct TargetSec {
  double targetSec = 0.0;
  std::string label;
  bool captured = false;
};

struct PadEvent {
  double tEmu = 0.0;
  std::string node;
  long value = 0;
};

struct PadScript {
  std::unordered_map<std::string, std::vector<PadEvent>> byNode;
  std::unordered_map<std::string, ares::Node::Input::Input> boundNodes;
  std::unordered_map<std::string, long> applied;
  auto empty() const -> bool { return byNode.empty(); }
};

static auto loadPadScript(const std::string& path, PadScript& script) -> bool {
  FILE* f = std::fopen(path.c_str(), "rb");
  if(!f) {
    std::fprintf(stderr, "[pad-script] ERROR: cannot open '%s'\n", path.c_str());
    return false;
  }
  auto trim = [](std::string& s) {
    size_t b = 0, e = s.size();
    while(b < e && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) b++;
    while(e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r' || s[e - 1] == '\n')) e--;
    s = s.substr(b, e - b);
  };
  char line[512];
  int lineno = 0;
  bool ok = true;
  while(std::fgets(line, sizeof(line), f)) {
    lineno++;
    std::string s(line);
    if(auto h = s.find('#'); h != std::string::npos) s.erase(h);
    if(auto c = s.find("//"); c != std::string::npos) s.erase(c);
    trim(s);
    if(s.empty()) continue;

    std::vector<std::string> parts;
    size_t start = 0;
    while(true) {
      size_t comma = s.find(',', start);
      parts.push_back(comma == std::string::npos ? s.substr(start) : s.substr(start, comma - start));
      if(comma == std::string::npos) break;
      start = comma + 1;
    }
    if(parts.size() != 3) {
      std::fprintf(stderr, "[pad-script] ERROR line %d: expected t,node,value: %s\n", lineno, s.c_str());
      ok = false;
      continue;
    }
    for(auto& p : parts) trim(p);
    char* endp = nullptr;
    double t = std::strtod(parts[0].c_str(), &endp);
    if(endp == parts[0].c_str() || *endp != '\0' || !(t >= 0.0)) { ok = false; continue; }
    endp = nullptr;
    long v = std::strtol(parts[2].c_str(), &endp, 10);
    if(endp == parts[2].c_str() || *endp != '\0') { ok = false; continue; }
    script.byNode[parts[1]].push_back(PadEvent{t, parts[1], v});
  }
  std::fclose(f);
  if(!ok) return false;
  for(auto& kv : script.byNode) {
    std::sort(kv.second.begin(), kv.second.end(),
              [](const PadEvent& a, const PadEvent& b) { return a.tEmu < b.tEmu; });
  }
  return true;
}

static auto parseTargets(const std::string& csv) -> std::vector<TargetSec> {
  std::vector<TargetSec> out;
  size_t start = 0;
  while(start < csv.size()) {
    size_t comma = csv.find(',', start);
    std::string tok = (comma == std::string::npos) ? csv.substr(start) : csv.substr(start, comma - start);
    if(!tok.empty()) {
      double sec = std::atof(tok.c_str());
      char lbl[32];
      if(std::fabs(sec - std::round(sec)) < 1e-6) {
        std::snprintf(lbl, sizeof(lbl), "t%02ds", (int)std::round(sec));
      } else {
        std::snprintf(lbl, sizeof(lbl), "t%.1fs", sec);
      }
      out.push_back(TargetSec{sec, lbl, false});
    }
    if(comma == std::string::npos) break;
    start = comma + 1;
  }
  return out;
}

static auto dumpRdramBE(const std::string& path) -> bool {
  const u32 sz = ares::Nintendo64::rdram.ram.size;
  std::vector<u8> buf(sz);
  for(u32 a = 0; a < sz; a += 4) {
    u32 w = (u32)ares::Nintendo64::rdram.ram.ares::Nintendo64::Memory::Writable::read<ares::Nintendo64::Word>(a);
    buf[a + 0] = (u8)(w >> 24);
    buf[a + 1] = (u8)(w >> 16);
    buf[a + 2] = (u8)(w >> 8);
    buf[a + 3] = (u8)(w & 0xFFu);
  }
  FILE* f = std::fopen(path.c_str(), "wb");
  if(!f) return false;
  bool ok = (std::fwrite(buf.data(), 1, buf.size(), f) == buf.size());
  std::fclose(f);
  return ok;
}

struct OracleDriver : ares::Platform {
  std::shared_ptr<vfs::directory> sysPak;
  std::shared_ptr<vfs::directory> gamePak;
  std::shared_ptr<vfs::directory> gamepadPak;

  std::string outDir;
  std::vector<TargetSec> videoTargets;
  std::vector<TargetSec> rdramTargets;
  u32 rdramEveryVi = 0;
  PadScript pad;

  std::chrono::steady_clock::time_point wallT0;
  std::mutex mtx;
  std::condition_variable cv;
  u64 deliveredFrames = 0;

  auto pak(ares::Node::Object node) -> std::shared_ptr<vfs::directory> override {
    if(node->name() == "Nintendo 64") return sysPak;
    if(node->name() == "Nintendo 64 Cartridge") return gamePak;
    if(node->name() == "Gamepad") return gamepadPak;
    return {};
  }

  auto status(string_view message) -> void override {
    std::fprintf(stderr, "[ares] %.*s\n", (int)message.size(), message.data());
  }

  auto audio(ares::Node::Audio::Stream stream) -> void override {
    f64 samples[8] = {};
    while(stream->pending()) stream->read(samples);
  }

  auto input(ares::Node::Input::Input node) -> void override {
    if(pad.empty() || !node) return;
    std::string nodeName{node->name().data(), node->name().size()};
    auto sit = pad.byNode.find(nodeName);
    if(sit == pad.byNode.end()) return;
    auto bit = pad.boundNodes.find(nodeName);
    if(bit == pad.boundNodes.end() || bit->second.get() != node.get()) return;

    double emuSec = (double)ares::Nintendo64::cpu.profile.cpuCycles / 93750000.0;
    long want = 0;
    bool have = false;
    for(const auto& e : sit->second) {
      if(e.tEmu <= emuSec) { want = e.value; have = true; }
      else break;
    }
    if(!have) return;

    if(auto btn = node->cast<ares::Node::Input::Button>()) {
      btn->setValue(want != 0);
    } else if(auto ax = node->cast<ares::Node::Input::Axis>()) {
      ax->setValue((s64)want);
    } else {
      return;
    }

    long& last = pad.applied[nodeName];
    if(last != want) {
      std::fprintf(stderr, "[ares-pad] t_emu=%.3fs node=%s value=%ld\n",
                   emuSec, nodeName.c_str(), want);
      last = want;
    }
  }

  auto video(ares::Node::Video::Screen, const u32* data, u32 pitch, u32 width, u32 height) -> void override {
    u64 frameIdx = 0;
    u64 cycles = 0;
    {
      std::lock_guard<std::mutex> lock(mtx);
      frameIdx = deliveredFrames;
      cycles = ares::Nintendo64::cpu.profile.cpuCycles;
    }
    double emuSec = (double)cycles / 93750000.0;
    double wallSec = std::chrono::duration<double>(std::chrono::steady_clock::now() - wallT0).count();

    // Check RDRAM dump targets
    std::string rdramTag;
    for(auto& tgt : rdramTargets) {
      if(!tgt.captured && emuSec >= tgt.targetSec) {
        tgt.captured = true;
        if(!rdramTag.empty()) rdramTag += "+";
        rdramTag += tgt.label;
      }
    }
    if(rdramEveryVi > 0 && frameIdx > 0 && (frameIdx % rdramEveryVi == 0)) {
      if(!rdramTag.empty()) rdramTag += "+";
      char b[32];
      std::snprintf(b, sizeof(b), "vi%05llu", (unsigned long long)frameIdx);
      rdramTag += b;
    }
    if(!rdramTag.empty()) {
      char rbuf[256];
      std::snprintf(rbuf, sizeof(rbuf), "%s/rdram_f%05llu_t%06.2fs_%s.bin",
                    outDir.c_str(), (unsigned long long)frameIdx, emuSec, rdramTag.c_str());
      if(dumpRdramBE(rbuf)) {
        std::fprintf(stderr, "[ares-oracle] RDRAM dump #%llu t_emu=%.3fs t_wall=%.2fs -> %s\n",
                     (unsigned long long)frameIdx, emuSec, wallSec, rbuf);
        std::fflush(stderr);
      }
    }

    // Check Video capture targets
    std::string vidTag;
    for(auto& tgt : videoTargets) {
      if(!tgt.captured && emuSec >= tgt.targetSec) {
        tgt.captured = true;
        if(!vidTag.empty()) vidTag += "+";
        vidTag += tgt.label;
      }
    }
    u32 stride = pitch >> 2;
    if(!vidTag.empty() && data != nullptr && width > 1 && height > 1 && stride >= width) {
      std::vector<u8> rgb((size_t)width * (size_t)height * 3u);
      size_t off = 0;
      for(u32 y = 0; y < height; y++) {
        const u32* row = data + (size_t)y * stride;
        for(u32 x = 0; x < width; x++) {
          u32 px = row[x];
          rgb[off + 0] = (u8)((px >> 16) & 0xFFu);
          rgb[off + 1] = (u8)((px >> 8) & 0xFFu);
          rgb[off + 2] = (u8)(px & 0xFFu);
          off += 3;
        }
      }
      char fbuf[256];
      std::snprintf(fbuf, sizeof(fbuf), "%s/frame_f%05llu_t%06.2fs_%s_%ux%u.rgb24",
                    outDir.c_str(), (unsigned long long)frameIdx, emuSec, vidTag.c_str(), width, height);
      FILE* rf = std::fopen(fbuf, "wb");
      if(rf) {
        std::fwrite(rgb.data(), 1, rgb.size(), rf);
        std::fclose(rf);
        std::fprintf(stderr, "[ares-oracle] FRAME dump #%llu t_emu=%.3fs %ux%u -> %s\n",
                     (unsigned long long)frameIdx, emuSec, width, height, fbuf);
        std::fflush(stderr);
      }
    }

    {
      std::lock_guard<std::mutex> lock(mtx);
      deliveredFrames++;
    }
    cv.notify_all();
  }
};

} // namespace

namespace nall {

auto main(Arguments arguments) -> void {
  string romArg, outDirArg;
  string videoTargetsArg = "8,12,16,20";
  string rdramTargetsArg = "8,12,16,20";
  string rdramEveryArg = "0";
  string maxEmuSecArg = "22.0";
  std::string padScriptArg;
  bool useInterpreter = arguments.take("--interpreter");

  for(u32 i = 0; i < arguments.size(); i++) {
    std::string s{arguments[i].data(), (size_t)std::strlen(arguments[i].data())};
    if(s.rfind("--out-dir=", 0) == 0) outDirArg = s.substr(10).c_str();
    else if(s.rfind("--rom=", 0) == 0) romArg = s.substr(6).c_str();
    else if(s.rfind("--pad-script=", 0) == 0) padScriptArg = s.substr(13);
    else if(s.rfind("--target-seconds=", 0) == 0) videoTargetsArg = s.substr(17).c_str();
    else if(s.rfind("--dump-rdram-at=", 0) == 0) rdramTargetsArg = s.substr(16).c_str();
    else if(s.rfind("--dump-rdram-every=", 0) == 0) rdramEveryArg = s.substr(19).c_str();
    else if(s.rfind("--max-emu-seconds=", 0) == 0) maxEmuSecArg = s.substr(18).c_str();
  }

  if(!romArg || !outDirArg) {
    std::fprintf(stderr,
      "Usage: rs_ares_oracle --rom=<rs.z64> --out-dir=<dir> [--pad-script=<events.csv>]\n"
      "                      [--target-seconds=8,12,16] [--dump-rdram-at=8,12,16]\n"
      "                      [--dump-rdram-every=60] [--max-emu-seconds=22.0] [--interpreter]\n");
    std::exit(2);
  }

  std::string outDirStd{outDirArg.data(), (size_t)std::strlen(outDirArg.data())};
  while(outDirStd.size() > 1 && outDirStd.back() == '/') outDirStd.pop_back();
  directory::create(string{outDirStd.c_str()});

  ares::Memory::FixedAllocator::get();

  OracleDriver driver;
  driver.outDir = outDirStd;
  driver.videoTargets = parseTargets(std::string{videoTargetsArg.data(), (size_t)std::strlen(videoTargetsArg.data())});
  driver.rdramTargets = parseTargets(std::string{rdramTargetsArg.data(), (size_t)std::strlen(rdramTargetsArg.data())});
  driver.rdramEveryVi = (u32)rdramEveryArg.natural();
  double maxEmuSec = std::atof(maxEmuSecArg.data());

  if(!padScriptArg.empty() && !loadPadScript(padScriptArg, driver.pad)) {
    std::exit(2);
  }

  ares::platform = &driver;

  auto game = mia::Medium::create("Nintendo 64");
  if(!game || game->load(romArg) != successful) {
    std::fprintf(stderr, "FATAL: mia failed to load ROM '%s'\n", romArg.data());
    std::exit(1);
  }
  driver.gamePak = game->pak;

  auto sys = mia::System::create("Nintendo 64");
  if(!sys || sys->load() != successful) {
    std::fprintf(stderr, "FATAL: mia failed to load N64 system pak\n");
    std::exit(1);
  }
  driver.sysPak = sys->pak;

  ares::Nintendo64::option("Quality", "SD");
  ares::Nintendo64::option("Supersampling", "false");
  ares::Nintendo64::option("Enable GPU acceleration", "true");
  ares::Nintendo64::option("Disable Video Interface Processing", "false");
  ares::Nintendo64::option("Weave Deinterlacing", "true");
  ares::Nintendo64::option("Homebrew Mode", "false");
  ares::Nintendo64::option("Deterministic Entropy", "true");
  ares::Nintendo64::option("Recompiler", useInterpreter ? "false" : "true");
  ares::Nintendo64::option("Expansion Pak", "true");
  ares::Nintendo64::option("Controller Pak Banks", "32KiB (Default)");

  ares::Node::System root;
  string region = game->pak->attribute("region");
  if(!region) region = "NTSC";
  string sysConfig = {"[Nintendo] Nintendo 64 (", (region.find("PAL") ? "PAL" : "NTSC"), ")"};
  if(!ares::Nintendo64::load(root, sysConfig)) {
    std::fprintf(stderr, "FATAL: ares::Nintendo64::load failed\n");
    std::exit(1);
  }

  if(auto slot = root->find<ares::Node::Port>("Cartridge Slot")) {
    slot->allocate();
    slot->connect();
  }

  auto gamepadMedia = mia::Pak::create("Nintendo 64");
  if(gamepadMedia) {
    gamepadMedia->pak->append("save.pak", 32_KiB);
    driver.gamepadPak = gamepadMedia->pak;
  }

  for(u32 id = 0; id < 4; id++) {
    if(auto port = root->find<ares::Node::Port>({"Controller Port ", 1 + id})) {
      auto peripheral = port->allocate("Gamepad");
      port->connect();
      if(id == 0 && peripheral && !driver.pad.empty()) {
        for(const auto& kv : driver.pad.byNode) {
          ares::Node::Input::Input found = {};
          if(auto btn = peripheral->find<ares::Node::Input::Button>(kv.first.c_str())) found = btn;
          else if(auto ax = peripheral->find<ares::Node::Input::Axis>(kv.first.c_str())) found = ax;
          if(!found) {
            std::fprintf(stderr, "FATAL: unknown gamepad node '%s'\n", kv.first.c_str());
            std::exit(2);
          }
          driver.pad.boundNodes[kv.first] = found;
        }
      }
    }
  }

  driver.wallT0 = std::chrono::steady_clock::now();
  root->power(false);
  std::fprintf(stderr, "[ares-oracle] powered N64: rdram=%u expPak=%d\n",
               ares::Nintendo64::rdram.ram.size, (int)ares::Nintendo64::system.expansionPak);
  std::fflush(stderr);

  while(true) {
    u64 before = 0;
    { std::lock_guard<std::mutex> lk(driver.mtx); before = driver.deliveredFrames; }
    root->run();
    double emuSec = (double)ares::Nintendo64::cpu.profile.cpuCycles / 93750000.0;
    if(ares::Nintendo64::vi.active()) {
      std::unique_lock<std::mutex> lk(driver.mtx);
      driver.cv.wait_for(lk, std::chrono::milliseconds(2000), [&] {
        return driver.deliveredFrames > before;
      });
    }
    if(emuSec >= maxEmuSec) {
      double wallSec = std::chrono::duration<double>(std::chrono::steady_clock::now() - driver.wallT0).count();
      std::fprintf(stderr, "[ares-oracle] DONE emu=%.3fs wall=%.2fs vi=%llu\n",
                   emuSec, wallSec, (unsigned long long)driver.deliveredFrames);
      break;
    }
  }
  root->unload();
}

} // namespace nall
