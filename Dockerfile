# syntax=docker/dockerfile:1
FROM ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive
ARG ASM_DIFFER_REV=c80ea4e3d16ecc8f4c21923633f3f9b1fb534c53
ARG ASM_PROCESSOR_REV=f3b2f85a5bc7e8ae2030ea5a83ea8aa0bcbede03
ARG MIPS_TO_C_REV=a03c6f296e4673728b9b2da67fd3f00949688bdc
ARG N64SPLAT_REV=3376e8c1b542d68016d74c685a9b3c64d4e488a1
ARG DECOMP_PERMUTER_REV=8556c81d80d1c1af98a858c8f4dc951357f29139
ARG MUPEN64PLUS_CORE_REV=b0d68c20f49b8f833afa21450e0e8874c87c13c4
ARG MUPEN64PLUS_UI_CONSOLE_REV=1a68327fddda71f1acbad8a63ef04288b1887d19
ARG MUPEN64PLUS_RSP_HLE_REV=2798e65d6fc89d89aace0b0d779af6406809b940
ARG IDO_RECOMP_VERSION=v1.2
ARG IDO_RECOMP_SHA256_AMD64=ab5c741561f80913d58c8b074771f23941a3edd312505a8ebed6d1dfeb65e506
ARG IDO_RECOMP_SHA256_ARM64=b6844c986fa65d7de4ce10b27583769a5ec7a88ae37a151f6dc66c929d3e1c92
ARG TARGETARCH

COPY toolchain/python-constraints.txt /tmp/python-constraints.txt
COPY toolchain/python-requirements.txt /tmp/python-requirements.txt

RUN apt-get update \
    && apt-get install --yes --no-install-recommends \
        bash \
        binutils-dev \
        binutils-mips-linux-gnu \
        build-essential \
        cmake \
        cpp-mips-linux-gnu \
        g++ \
        ca-certificates \
        curl \
        file \
        git \
        less \
        libpng-dev \
        libsdl2-dev \
        make \
        pkg-config \
        python3 \
        python3-pip \
        wget \
        zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*

# Pin this dependency: newer releases have emitted pseudo-instructions that
# GNU MIPS as does not accept for this project class of build.
RUN python3 -m pip install --break-system-packages spimdisasm==1.33.0

# The original compiler was statically recompiled for modern Linux by the
# decompals project. Pin both release and digest so a rebuild cannot silently
# change the C code generator. The arm64 build of the same release produces
# identical objects outside .mdebug debug metadata.
RUN case "${TARGETARCH:-amd64}" in \
        amd64) ido_asset=ido-5.3-recomp-linux.tar.gz; ido_sha256="$IDO_RECOMP_SHA256_AMD64" ;; \
        arm64) ido_asset=ido-5.3-recomp-linux-arm.tar.gz; ido_sha256="$IDO_RECOMP_SHA256_ARM64" ;; \
        *) echo "unsupported architecture: $TARGETARCH" >&2; exit 1 ;; \
    esac \
    && curl --fail --location --output /tmp/ido.tar.gz \
        "https://github.com/decompals/ido-static-recomp/releases/download/${IDO_RECOMP_VERSION}/${ido_asset}" \
    && echo "${ido_sha256}  /tmp/ido.tar.gz" | sha256sum --check \
    && mkdir -p /opt/ido \
    && tar --extract --gzip --file /tmp/ido.tar.gz --directory /opt/ido \
    && rm /tmp/ido.tar.gz \
    && chmod --recursive a+rx /opt/ido

# These tools are fetched from their repositories at immutable revisions
# recorded in toolchain/tools.lock.json. They are not project source. m2c is
# cloned from a project mirror of upstream that carries IDO starter patches.
RUN git clone https://github.com/simonlindholm/asm-differ.git /opt/tools/asm-differ \
    && git -C /opt/tools/asm-differ checkout --detach "$ASM_DIFFER_REV" \
    && git clone https://github.com/simonlindholm/asm-processor.git /opt/tools/asm-processor \
    && git -C /opt/tools/asm-processor checkout --detach "$ASM_PROCESSOR_REV" \
    && git clone https://github.com/DevOldSchool/m2c.git /opt/tools/mips_to_c \
    && git -C /opt/tools/mips_to_c checkout --detach "$MIPS_TO_C_REV" \
    && git clone https://github.com/ethteck/n64splat.git /opt/tools/n64splat \
    && git -C /opt/tools/n64splat checkout --detach "$N64SPLAT_REV" \
    && git clone https://github.com/simonlindholm/decomp-permuter.git /opt/tools/decomp-permuter \
    && git -C /opt/tools/decomp-permuter checkout --detach "$DECOMP_PERMUTER_REV" \
    && python3 -m pip install --break-system-packages \
        /opt/tools/asm-differ \
        /opt/tools/mips_to_c \
        /opt/tools/n64splat \
    && python3 -m pip install --break-system-packages \
        --constraint /tmp/python-constraints.txt \
        --requirement /opt/tools/n64splat/requirements.txt \
        --requirement /tmp/python-requirements.txt \
    && python3 -m pip install --break-system-packages \
        --constraint /tmp/python-constraints.txt \
        toml

# Runtime tracing uses a debugger-enabled interpreter build. The console and
# HLE RSP are pinned independently because Mupen64Plus ships them as separate
# modules. OSD, Vulkan, dynarec assembly and the other plugins are unnecessary
# for the headless debugger contract used by scripts/mupen_trace.py.
RUN git clone https://github.com/mupen64plus/mupen64plus-core.git /tmp/mupen64plus-core \
    && git -C /tmp/mupen64plus-core checkout --detach "$MUPEN64PLUS_CORE_REV" \
    && git clone https://github.com/mupen64plus/mupen64plus-ui-console.git /tmp/mupen64plus-ui-console \
    && git -C /tmp/mupen64plus-ui-console checkout --detach "$MUPEN64PLUS_UI_CONSOLE_REV" \
    && git clone https://github.com/mupen64plus/mupen64plus-rsp-hle.git /tmp/mupen64plus-rsp-hle \
    && git -C /tmp/mupen64plus-rsp-hle checkout --detach "$MUPEN64PLUS_RSP_HLE_REV" \
    && make --directory /tmp/mupen64plus-core/projects/unix --jobs "$(nproc)" \
        PREFIX=/opt/mupen64plus DEBUG=1 DEBUGGER=1 NO_ASM=1 OSD=0 VULKAN=0 all \
    && make --directory /tmp/mupen64plus-core/projects/unix \
        PREFIX=/opt/mupen64plus DEBUG=1 DEBUGGER=1 NO_ASM=1 OSD=0 VULKAN=0 install \
    && make --directory /tmp/mupen64plus-ui-console/projects/unix --jobs "$(nproc)" \
        PREFIX=/opt/mupen64plus COREDIR=/opt/mupen64plus/lib/ \
        PLUGINDIR=/opt/mupen64plus/lib/mupen64plus DEBUG=1 all \
    && make --directory /tmp/mupen64plus-ui-console/projects/unix \
        PREFIX=/opt/mupen64plus COREDIR=/opt/mupen64plus/lib/ \
        PLUGINDIR=/opt/mupen64plus/lib/mupen64plus DEBUG=1 install \
    && make --directory /tmp/mupen64plus-rsp-hle/projects/unix --jobs "$(nproc)" \
        PREFIX=/opt/mupen64plus APIDIR=/opt/mupen64plus/include/mupen64plus \
        PLUGINDIR=/opt/mupen64plus/lib/mupen64plus DEBUG=1 all \
    && make --directory /tmp/mupen64plus-rsp-hle/projects/unix \
        PREFIX=/opt/mupen64plus APIDIR=/opt/mupen64plus/include/mupen64plus \
        PLUGINDIR=/opt/mupen64plus/lib/mupen64plus DEBUG=1 install \
    && rm -rf /tmp/mupen64plus-core /tmp/mupen64plus-ui-console \
        /tmp/mupen64plus-rsp-hle

COPY --chmod=0755 toolchain/mupen64plus-debug.sh /usr/local/bin/conker-mupen64plus

# RSP microcode assembler (scripts/build_rsp.py). v0.11.0 relied on a transitive
# <limits> include removed in recent libstdc++; supply the standard header
# explicitly without modifying assembler code.
ARG ARMIPS_REV=156f78f6bccfc07498578ac491ce7fe2a1e807a6
RUN git clone https://github.com/Kingcom/armips.git /opt/armips-src \
    && git -C /opt/armips-src checkout --detach "$ARMIPS_REV" \
    && git -C /opt/armips-src submodule update --init --recursive \
    && cmake -S /opt/armips-src -B /opt/armips-build -DCMAKE_BUILD_TYPE=Release "-DCMAKE_CXX_FLAGS=-include limits" \
    && cmake --build /opt/armips-build --parallel 4 \
    && mkdir -p /opt/armips \
    && cp /opt/armips-build/armips /opt/armips/armips \
    && cp /opt/armips-src/LICENSE.txt /opt/armips/LICENSE.txt \
    && printf '%s\n' "$ARMIPS_REV" > /opt/armips/revision \
    && rm -rf /opt/armips-src /opt/armips-build

# Optional software graphics tracing executes the ROM's RSP microcode and RDP
# commands. Xvfb provides only the presentation surface; Angrylion rasterizes
# on the CPU. Keep these independently pinned and out of the default trace mode.
ARG MUPEN64PLUS_RSP_CXD4_REV=00906a92641c540a64e4e7505012157315314810
ARG ANGRYLION_RDP_PLUS_REV=9c8b9ed3e7d7f00dff8bc872ccdd3fba1a3673fc
RUN apt-get update \
    && apt-get install --yes --no-install-recommends \
        freeglut3-dev libgl1-mesa-dri libglx-mesa0 xvfb xauth \
    && rm -rf /var/lib/apt/lists/* \
    && git clone https://github.com/mupen64plus/mupen64plus-rsp-cxd4.git /tmp/mupen64plus-rsp-cxd4 \
    && git -C /tmp/mupen64plus-rsp-cxd4 checkout --detach "$MUPEN64PLUS_RSP_CXD4_REV" \
    && make --directory /tmp/mupen64plus-rsp-cxd4/projects/unix --jobs "$(nproc)" \
        PREFIX=/opt/mupen64plus APIDIR=/opt/mupen64plus/include/mupen64plus all \
    && make --directory /tmp/mupen64plus-rsp-cxd4/projects/unix \
        PREFIX=/opt/mupen64plus APIDIR=/opt/mupen64plus/include/mupen64plus \
        PLUGINDIR=/opt/mupen64plus/lib/mupen64plus install \
    && plugins=/opt/mupen64plus/lib/mupen64plus \
    && { test -e "$plugins/mupen64plus-rsp-cxd4-sse2.so" \
        || ln -s mupen64plus-rsp-cxd4.so "$plugins/mupen64plus-rsp-cxd4-sse2.so"; } \
    && git clone https://github.com/ata4/angrylion-rdp-plus.git /tmp/angrylion-rdp-plus \
    && git -C /tmp/angrylion-rdp-plus checkout --detach "$ANGRYLION_RDP_PLUS_REV" \
    && cmake -S /tmp/angrylion-rdp-plus -B /tmp/angrylion-rdp-plus/build \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/opt/mupen64plus \
        -DCMAKE_INSTALL_LIBDIR=lib -DBUILD_PROJECT64=OFF \
    && cmake --build /tmp/angrylion-rdp-plus/build --parallel "$(nproc)" \
    && cmake --install /tmp/angrylion-rdp-plus/build \
    && rm -rf /tmp/mupen64plus-rsp-cxd4 /tmp/angrylion-rdp-plus

# IDO 5.3 trace compiler for tools/uopt_trace.sh: uopt rebuilt from ido-static-recomp v1.2 with
# tools/ido/ecvt_fcvt.patch (upstream stubs ecvt/fcvt with assert(0), which aborts -Wo,-zdbug traces).
# Installed as /opt/ido5.3-trace; the production compiler /opt/ido stays the release binaries.
COPY tools/ido/ecvt_fcvt.patch /tmp/ecvt_fcvt.patch
RUN <<'EOF'
set -e
git clone --depth 1 --branch v1.2 https://github.com/decompals/ido-static-recomp /tmp/ido-recomp
cd /tmp/ido-recomp
patch -p1 < /tmp/ecvt_fcvt.patch
make VERSION=5.3 RELEASE=1 IDO_TC=uopt setup
make -j$(nproc) VERSION=5.3 RELEASE=1 IDO_TC=uopt build/5.3/out/uopt
cp -r /opt/ido /opt/ido5.3-trace
cp build/5.3/out/uopt /opt/ido5.3-trace/uopt
rm -rf /tmp/ido-recomp /tmp/ecvt_fcvt.patch
EOF

# udis (Synray/ido-ucode-utils): disassembles cfe/uopt ucode, the t.B/t.O files `tools/as1probe.py keep`
# keeps (`as1probe.py ucode`), pinned to commit 1fa98311e78061e6a8a2733a6ccb536b78f1ef1b.
RUN git clone https://github.com/Synray/ido-ucode-utils /tmp/ido-ucode-utils \
    && cd /tmp/ido-ucode-utils \
    && git checkout 1fa98311e78061e6a8a2733a6ccb536b78f1ef1b \
    && make OPTIMIZATION=-O2 \
    && cp build/udis /usr/local/bin/udis \
    && rm -rf /tmp/ido-ucode-utils

# Tool paths the DK64-derived tools/ scripts expect.
RUN ln -s /opt/ido /opt/ido5.3 \
    && ln -s /opt/tools/asm-processor /opt/asm-processor \
    && ln -s /opt/tools/asm-differ /opt/asm-differ \
    && ln -s /opt/tools/mips_to_c /opt/m2c \
    && ln -s /opt/tools/decomp-permuter /opt/decomp-permuter

WORKDIR /conker
CMD ["/bin/bash"]
