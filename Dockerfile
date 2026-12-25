# Reproducible build container for n64-rs-decomp:
#   - 100% matching N64 ROM build (GCC 2.8.1 + KMC 2.7.2 + IDO 5.3 + binutils-mips-linux-gnu)
#   - Source-level native PC port (pc_port: CMake, GCC, SDL3/Vulkan/RT64 deps)
#
# Build image:
#   docker build -t n64-rs-decomp .
#
# Extract & verify 100% byte-exact retail ROM from your own legally obtained .z64:
#   docker run --rm --user "$(id -u):$(id -g)" -v "$PWD":/work -v /path/to/roms:/roms:ro n64-rs-decomp \
#     bash -lc 'make -C /work/decomp extract ROM="/roms/rs_usa_reva.z64" && make -C /work/decomp -j3 verify ROM="/roms/rs_usa_reva.z64"'

FROM debian:trixie-slim

ENV DEBIAN_FRONTEND=noninteractive \
    RS_TOOLCHAIN_DIR=/opt/n64-rs-toolchain \
    VIRTUAL_ENV=/opt/venv \
    PATH="/opt/venv/bin:${PATH}"

RUN apt-get update && apt-get install -y --no-install-recommends \
    bash \
    binutils-mips-linux-gnu \
    bison \
    build-essential \
    ca-certificates \
    cmake \
    curl \
    flex \
    git \
    libasound2-dev \
    libdbus-1-dev \
    libgtk-3-dev \
    libvulkan-dev \
    libx11-dev \
    libxext-dev \
    libxrandr-dev \
    ninja-build \
    patch \
    pkg-config \
    python3 \
    python3-pip \
    python3-venv \
    texinfo \
    && rm -rf /var/lib/apt/lists/*

# Python environment (rabbitizer, pyelftools)
COPY tools/requirements.txt /tmp/requirements.txt
RUN python3 -m venv /opt/venv \
    && pip install --no-cache-dir -r /tmp/requirements.txt \
    && rm -f /tmp/requirements.txt \
    && printf 'export PATH="/opt/venv/bin:$PATH"\n' > /etc/profile.d/rs-venv.sh

# Build and install authentic N64 compilers (GCC 2.8.1, KMC 2.7.2, IDO 5.3)
COPY tools/compiler_patches /tmp/tools/compiler_patches
COPY tools/setup_toolchain.sh /tmp/tools/setup_toolchain.sh
RUN bash /tmp/tools/setup_toolchain.sh /opt/n64-rs-toolchain 3 \
    && rm -rf /tmp/tools

WORKDIR /work
CMD ["bash"]
