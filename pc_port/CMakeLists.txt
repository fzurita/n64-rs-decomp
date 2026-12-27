cmake_minimum_required(VERSION 3.20)
project(rs_pc_port LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(PC_PORT_RT64 "Build vendored RT64 and wire pc_gfx to it" OFF)
option(PC_PORT_RT64_OFFLINE "RT64 offline/headless rendering (implies RT64)" OFF)
if(PC_PORT_RT64_OFFLINE)
  set(PC_PORT_RT64 ON CACHE BOOL "Build vendored RT64 and wire pc_gfx to it" FORCE)
endif()
option(PC_PORT_INTERACTIVE "Interactive SDL3/ImGui window + live input + AI audio (implies RT64 windowed)" OFF)
if(PC_PORT_INTERACTIVE)
  if(PC_PORT_RT64_OFFLINE)
    message(FATAL_ERROR "PC_PORT_INTERACTIVE=ON conflicts with PC_PORT_RT64_OFFLINE=ON")
  endif()
  set(PC_PORT_RT64 ON CACHE BOOL "Build vendored RT64 and wire pc_gfx to it" FORCE)
endif()
option(PC_PORT_MATCHED_SOURCES "Compile unified retail matched TUs" ON)
option(PC_PORT_EMBED_ELF "Embed rs_game.elf metadata at build time (ROM-only runtime)" ON)
set(PC_PORT_ELF_PATH "" CACHE FILEPATH "rs_game.elf to embed (empty = auto-search ../decomp/build)")
option(PC_PORT_HLE_THREADS "Host-thread HLE for guest OS threads (boot)" ON)
option(PC_PORT_HLE_ZLIB "HLE zlib shim replaces guest zlib TUs" OFF)

if(PC_PORT_RT64)
  if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/CMakeLists.txt)
    message(FATAL_ERROR "PC_PORT_RT64=ON but third_party/rt64 is absent (run tools/vendor_rt64.sh)")
  endif()
  find_package(SDL3 QUIET)
  if(SDL3_FOUND AND TARGET SDL3::SDL3)
    get_target_property(_pc_sdl_inc SDL3::SDL3 INTERFACE_INCLUDE_DIRECTORIES)
    if(NOT _pc_sdl_inc AND SDL3_DIR)
      get_filename_component(_pc_sdl_prefix "${SDL3_DIR}/../../.." ABSOLUTE)
      if(EXISTS "${_pc_sdl_prefix}/include/SDL3/SDL.h")
        get_target_property(_pc_sdl_real SDL3::SDL3 ALIASED_TARGET)
        if(NOT _pc_sdl_real)
          set(_pc_sdl_real SDL3::SDL3)
        endif()
        set_target_properties(${_pc_sdl_real} PROPERTIES
          INTERFACE_INCLUDE_DIRECTORIES "${_pc_sdl_prefix}/include")
      endif()
    endif()
  endif()
  if(NOT SDL3_FOUND)
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    if(NOT WIN32)
      set(SDL_VIDEO_DRIVER_X11 ON CACHE BOOL "" FORCE)
    endif()
    set(SDL_VIDEO_DRIVER_OFFSCREEN ON CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.10)
    FetchContent_MakeAvailable(SDL3)
  endif()
  set(RT64_STATIC ON CACHE BOOL "" FORCE)
  set(RT64_SDL_WINDOW_VULKAN ON CACHE BOOL "" FORCE)
  set(NFD_PORTAL ON CACHE BOOL "nativefiledialog: xdg portal instead of GTK3")
  set(ZSTD_BUILD_PROGRAMS OFF CACHE BOOL "" FORCE)
  set(ZSTD_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  add_subdirectory(third_party/rt64 EXCLUDE_FROM_ALL)
endif()

find_package(Python3 COMPONENTS Interpreter REQUIRED)

# --- Build-time metadata table (ZERO retail ROM bytes embedded) ------------
set(_PC_EMBED_SRC "")
if(PC_PORT_EMBED_ELF AND PC_PORT_MATCHED_SOURCES)
  set(_PC_ELF_FOUND "")
  if(PC_PORT_ELF_PATH AND EXISTS "${PC_PORT_ELF_PATH}")
    set(_PC_ELF_FOUND "${PC_PORT_ELF_PATH}")
  elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../decomp/build/rs_game.elf")
    set(_PC_ELF_FOUND "${CMAKE_CURRENT_SOURCE_DIR}/../decomp/build/rs_game.elf")
  endif()
  if(_PC_ELF_FOUND)
    file(SHA256 "${_PC_ELF_FOUND}" _PC_ELF_SHA)
    message(STATUS "PC_PORT_EMBED_ELF: extracting metadata-only table from ${_PC_ELF_FOUND} sha256=${_PC_ELF_SHA}")
    set(_PC_EMBED_SRC "${CMAKE_BINARY_DIR}/pc_embedded_elf.c")
    add_custom_command(
      OUTPUT "${_PC_EMBED_SRC}"
      COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_embedded_elf.py
              "${_PC_ELF_FOUND}"
              "${CMAKE_CURRENT_SOURCE_DIR}/../decomp/config/segments.json"
              "${_PC_EMBED_SRC}"
      DEPENDS "${_PC_ELF_FOUND}"
              "${CMAKE_CURRENT_SOURCE_DIR}/../decomp/config/segments.json"
              "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_embedded_elf.py"
      COMMENT "Generating RS64 metadata-only section/fnptr table (sha256=${_PC_ELF_SHA})"
      VERBATIM)
  elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/loader/pc_embedded_meta.c")
    set(_PC_EMBED_SRC "${CMAKE_CURRENT_SOURCE_DIR}/src/loader/pc_embedded_meta.c")
    message(STATUS "PC_PORT_EMBED_ELF: using committed ROM-free metadata table src/loader/pc_embedded_meta.c")
  endif()
endif()

# --- Substrate: guest memory mirror + HLE ----------------------------------
add_library(pc_substrate STATIC
  src/pc_config.c
  src/pc_guestmem.c
  src/loader/pc_loader.c
  src/loader/pc_data_layout_table.c
  src/hle/pc_cop0.c
  src/hle/pc_libm_alias.c
  src/hle/pc_hle_rs_asm.c
  src/hle/pc_hle_rs_state.c
  src/hle/pc_hle_libultra.c
  src/hle/pc_hle_os.c
  src/hle/pc_cache_range.c
  src/hle/pc_hle_spdma.c
  src/hle/pc_persistence.c
  src/hle/pc_savestate.c
)
target_include_directories(pc_substrate PUBLIC include)
target_link_libraries(pc_substrate PUBLIC m)
if(_PC_EMBED_SRC)
  target_sources(pc_substrate PRIVATE "${_PC_EMBED_SRC}")
  target_compile_definitions(pc_substrate PRIVATE PC_EMBEDDED_ELF=1)
endif()
if(PC_PORT_HLE_THREADS)
  target_sources(pc_substrate PRIVATE
    src/hle/pc_hle_thread.c
    src/hle/pc_fiber_switch.S)
  target_link_libraries(pc_substrate PUBLIC pthread)
endif()
target_compile_options(pc_substrate PRIVATE -Wall -Wextra -Wno-unused-function)

# --- Graphics HLE surface --------------------------------------------------
if(PC_PORT_RT64)
  add_library(pc_gfx STATIC src/gfx/pc_gfx_rt64.cpp)
  target_include_directories(pc_gfx PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/plume
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/hlslpp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/mupen64plus-core/src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/nativefiledialog-extended/src/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/stb
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/xxHash)
  target_compile_definitions(pc_gfx PRIVATE
    HLSL_CPU FFX_GCC IMGUI_IMPL_VULKAN_NO_PROTOTYPES)
  if(PC_PORT_RT64_OFFLINE)
    target_compile_definitions(pc_gfx PRIVATE PC_PORT_RT64_OFFLINE=1)
    target_link_libraries(pc_gfx PRIVATE SDL3::SDL3)
  endif()
  target_link_libraries(pc_gfx PUBLIC pc_substrate rt64)
else()
  add_library(pc_gfx STATIC src/gfx/pc_gfx_stub.c)
  target_link_libraries(pc_gfx PUBLIC pc_substrate)
endif()
target_include_directories(pc_gfx PUBLIC include)
if(PC_PORT_INTERACTIVE)
  target_compile_definitions(pc_gfx PRIVATE PC_PORT_INTERACTIVE=1)
endif()

# --- Interactive host layer (SDL3 window/ImGui/live pad/AI audio) ----------
if(PC_PORT_INTERACTIVE)
  add_library(pc_interactive STATIC
    src/interactive/pc_interactive.cpp)
  target_include_directories(pc_interactive PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui/backends)
  target_include_directories(pc_interactive PUBLIC include)
  target_compile_definitions(pc_interactive PRIVATE PC_PORT_INTERACTIVE=1)
  target_link_libraries(pc_interactive PUBLIC pc_substrate pc_gfx SDL3::SDL3)
endif()

# --- Matched game sources (293 unified retail TUs directly from ../decomp) -
if(PC_PORT_MATCHED_SOURCES)
  set(_ROM_MATCH_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../decomp/src/matching")
  set(_COMPAT_DIR    "${CMAKE_CURRENT_SOURCE_DIR}/src/matched_compat")
  set(_DECOMP_PATCH_DIR   "${CMAKE_CURRENT_SOURCE_DIR}/patches/decomp")
  set(_PATCHED_DECOMP_DIR "${CMAKE_CURRENT_BINARY_DIR}/patched_decomp")
  set(_PATCHED_MANIFEST   "${_PATCHED_DECOMP_DIR}/.manifest.txt")

  execute_process(
    COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tools/make_compat_copies.py"
      --src-dir "${_ROM_MATCH_SRC}"
      --out-dir "${_COMPAT_DIR}"
    RESULT_VARIABLE _COMPAT_RC)
  if(NOT _COMPAT_RC EQUAL 0)
    message(FATAL_ERROR "make_compat_copies.py failed (rc=${_COMPAT_RC})")
  endif()

  execute_process(
    COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tools/apply_decomp_patches.py"
      --src-dir "${_ROM_MATCH_SRC}"
      --patch-dir "${_DECOMP_PATCH_DIR}"
      --out-dir "${_PATCHED_DECOMP_DIR}"
      --manifest "${_PATCHED_MANIFEST}"
    RESULT_VARIABLE _DECOMP_PATCH_RC)
  if(NOT _DECOMP_PATCH_RC EQUAL 0)
    message(FATAL_ERROR "apply_decomp_patches.py failed (rc=${_DECOMP_PATCH_RC})")
  endif()
  set(_PATCHED_RELS "")
  if(EXISTS "${_PATCHED_MANIFEST}")
    file(STRINGS "${_PATCHED_MANIFEST}" _PATCHED_RELS)
  endif()

  file(GLOB_RECURSE _RAW_MATCHED_C RELATIVE "${_ROM_MATCH_SRC}" "${_ROM_MATCH_SRC}/*.c")
  list(SORT _RAW_MATCHED_C)

  # Exclude guest libc/libm, msgq, thread, and raw-pointer ul20i TUs replaced
  # by host libc/libm + pc_hle_os / pc_hle_thread / pc_hle_libultra.
  set(_EXCLUDED_RELS
    main/libultra/gu/cosf.c
    main/libultra/gu/sinf.c
    main/libultra/libc/sprintf.c
    main/libultra/libc/strlen.c
    main/libultra/libc/xlitob.c
    main/libultra/memcpy.c
    main/libultra/ul20i/ldiv.c
    main/libultra/ul20i/strchr.c
    main/libultra/ul20i/xldtob.c
    main/libultra/ul20i/xprintf.c
    main/libultra/os/createmesgqueue.c
    main/libultra/os/gettime.c
    main/libultra/ul20i/jammesg.c
    main/libultra/osRecvMesg.c
    main/libultra/osSendMesg.c
    main/libultra/os/virtualtophysical.c
    main/libultra/io/pigetcmdq.c
    main/libultra/io/vimgr.c
    main/libultra/io/conteepread.c
    main/libultra/io/conteepwrite.c
    main/libultra/io/contramread.c
    main/libultra/io/contramwrite.c
    main/libultra/io/motor.c
    main/libultra/io/pfsallocatefile.c
    main/libultra/io/pfsdeletefile.c
    main/libultra/io/pfsfreeblocks.c
    main/libultra/io/pfsgetstatus.c
    main/libultra/io/pfsrepairid.c
    main/libultra/io/pfsselectbank.c
    main/libultra/ul20i/contpfs.c
    main/libultra/ul20i/controller.c
    main/libultra/ul20i/initialize.c
    main/libultra/ul20i/pfschecker.c
    main/libultra/ul20i/pfsinitpak.c
    main/libultra/ul20i/pfsreadwritefile.c
    main/libultra/ul20i/pfssearchfile.c
    main/libultra/ul20i/pimgr.c
    main/libultra/ul20i/sptask.c
    main/libultra/ul20i/timerintr.c
    main/libultra/ul20i/viswapcontext.c
  )
  if(PC_PORT_HLE_THREADS)
    list(APPEND _EXCLUDED_RELS
      main/libultra/os/createthread.c
      main/libultra/os/destroythread.c
      main/libultra/os/getthreadpri.c
      main/libultra/os/setthreadpri.c
      main/libultra/os/startthread.c
      main/libultra/os/stopthread.c
      main/libultra/os/thread.c
      main/libultra/os/yieldthread.c
    )
  endif()

  set(MATCHED_C "")
  set(_COMPAT_COUNT 0)
  set(_PATCHED_COUNT 0)
  foreach(_rel IN LISTS _RAW_MATCHED_C)
    if(_rel IN_LIST _EXCLUDED_RELS)
      continue()
    endif()
    if(EXISTS "${_COMPAT_DIR}/${_rel}")
      list(APPEND MATCHED_C "${_COMPAT_DIR}/${_rel}")
      math(EXPR _COMPAT_COUNT "${_COMPAT_COUNT} + 1")
    elseif(_rel IN_LIST _PATCHED_RELS)
      list(APPEND MATCHED_C "${_PATCHED_DECOMP_DIR}/${_rel}")
      math(EXPR _PATCHED_COUNT "${_PATCHED_COUNT} + 1")
    else()
      list(APPEND MATCHED_C "${_ROM_MATCH_SRC}/${_rel}")
    endif()
  endforeach()
  list(LENGTH MATCHED_C _TU_COUNT)
  message(STATUS "RS64 PC_PORT: compiling ${_TU_COUNT} unified retail TUs (${_COMPAT_COUNT} compat overlays, ${_PATCHED_COUNT} feature-patched)")

  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/data_symbols.S)
    list(APPEND MATCHED_C ${CMAKE_CURRENT_SOURCE_DIR}/src/data_symbols.S)
  endif()

  add_library(matched_game STATIC ${MATCHED_C})
  target_compile_definitions(matched_game PRIVATE PC_PORT=1 F5_HOST_PORT=1 F5_HOST_LP64=1 _LANGUAGE_C)
  target_include_directories(matched_game PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib/PR
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib/PRinternal
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp/include/ultralib/internal
    ${CMAKE_CURRENT_SOURCE_DIR}/../decomp
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_options(matched_game PRIVATE
    -std=gnu99 -O2 -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks
    -fno-aggressive-loop-optimizations
    -fno-inline -fno-ipa-cp -fno-ipa-sra -fno-peephole2
    -w -Wno-implicit-function-declaration -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-return-type -Wno-implicit-int
    -fno-pie -mcmodel=large
    -include ${CMAKE_CURRENT_SOURCE_DIR}/include/pc_compat_prefix.h)
  target_link_options(matched_game INTERFACE -no-pie)
  target_link_libraries(matched_game PUBLIC pc_substrate)
endif()

# --- Bring-up smoke binary -------------------------------------------------
add_executable(pc_port_smoke src/main.c)
target_link_libraries(pc_port_smoke PRIVATE pc_substrate pc_gfx)
if(PC_PORT_MATCHED_SOURCES)
  target_link_libraries(pc_port_smoke PRIVATE -Wl,--start-group pc_substrate matched_game -Wl,--end-group)
  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/data_symbols.S)
    target_sources(pc_port_smoke PRIVATE src/data_symbols.S)
  endif()
endif()

# --- Boot harness (ALL matched functions linked via --whole-archive) -------
if(PC_PORT_MATCHED_SOURCES)
  set(_FN_ALIASES_LD "${CMAKE_CURRENT_SOURCE_DIR}/src/fn_aliases.ld")
  add_executable(pc_port_boot
    src/boot_main.c
    src/ovl_fn_aliases.S
    src/loader/pc_asset_endian.c
  )
  target_link_libraries(pc_port_boot PRIVATE
    pc_substrate pc_gfx
    -Wl,--whole-archive matched_game -Wl,--no-whole-archive
    pc_substrate m pthread)
  if(PC_PORT_INTERACTIVE)
    target_compile_definitions(pc_port_boot PRIVATE PC_PORT_INTERACTIVE=1)
    target_link_libraries(pc_port_boot PRIVATE pc_interactive)
  endif()
  target_link_options(pc_port_boot PRIVATE
    -Wl,--wrap=overlay_load_by_id
    -Wl,-u,__wrap_overlay_load_by_id
    -Wl,--wrap=__osSpRawStartDma
    -Wl,-u,__wrap___osSpRawStartDma
    -Wl,--wrap=__osSpSetStatus
    -Wl,-u,__wrap___osSpSetStatus
    -Wl,--wrap=osAiSetNextBuffer
    -Wl,-u,__wrap_osAiSetNextBuffer
    -Wl,--wrap=__osPiRawStartDma
    -Wl,-u,__wrap___osPiRawStartDma
    -Wl,--wrap=osEPiRawStartDma
    -Wl,-u,__wrap_osEPiRawStartDma
    -Wl,--wrap=__osSiRawStartDma
    -Wl,-u,__wrap___osSiRawStartDma
    -Wl,--wrap=Data_LoadResourceEx
    -Wl,-u,__wrap_Data_LoadResourceEx
    -Wl,--wrap=asset_load_file
    -Wl,-u,__wrap_asset_load_file
    -Wl,--wrap=drive_ring_post_read
    -Wl,-u,__wrap_drive_ring_post_read
    -Wl,--wrap=Frontend_Run
    -Wl,-u,__wrap_Frontend_Run
    -Wl,--wrap=FettMain_FruteLoop
    -Wl,-u,__wrap_FettMain_FruteLoop
    -Wl,--wrap=Obj_Get
    -Wl,-u,__wrap_Obj_Get
    -Wl,--wrap=hob_inst_create
    -Wl,-u,__wrap_hob_inst_create
  )
  if(EXISTS "${_FN_ALIASES_LD}")
    target_link_options(pc_port_boot PRIVATE "${_FN_ALIASES_LD}")
  endif()
  if(WIN32)
    target_link_options(pc_port_boot PRIVATE
      -Wl,--image-base,0x00400000
      -Wl,--disable-dynamicbase
      -Wl,--disable-high-entropy-va)
  endif()
  if(PC_PORT_RT64 AND NOT WIN32)
    find_package(X11 REQUIRED)
    target_link_libraries(pc_gfx PRIVATE X11 z)
  endif()
endif()

# --- Unified GUI launcher --------------------------------------------------
if(PC_PORT_INTERACTIVE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/launcher/rs_launcher.cpp")
  set(_LAUNCHER_IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rt64/src/contrib/imgui")
  add_executable(rs_launcher
    "${CMAKE_CURRENT_SOURCE_DIR}/launcher/rs_launcher.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui_draw.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui_tables.cpp"
    "${_LAUNCHER_IMGUI_DIR}/imgui_widgets.cpp"
    "${_LAUNCHER_IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${_LAUNCHER_IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp"
  )
  target_include_directories(rs_launcher PRIVATE
    "${_LAUNCHER_IMGUI_DIR}"
    "${_LAUNCHER_IMGUI_DIR}/backends")
  target_compile_features(rs_launcher PRIVATE cxx_std_17)
  target_link_libraries(rs_launcher PRIVATE SDL3::SDL3)
  if(WIN32)
    set_target_properties(rs_launcher PROPERTIES WIN32_EXECUTABLE TRUE)
  else()
    target_link_libraries(rs_launcher PRIVATE pthread)
  endif()
endif()
