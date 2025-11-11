FROM ubuntu:24.04

# Avoid prompts from apt
ENV DEBIAN_FRONTEND=noninteractive

# Install everything in one layer to minimize image size
RUN apt-get update && apt-get install -y \
    # Basic dependencies
    build-essential \
    wget \
    curl \
    git \
    sudo \
    # LLVM/Clang tools
    clang-18 \
    clang++-18 \
    clangd-18 \
    clang-format-18 \
    clang-tidy-18 \
    llvm-18-tools \
    libc++-18-dev \
    libc++abi-18-dev \
    libclang-rt-18-dev \
    llvm-18-dev \
    # Build tools
    cmake \
    ninja-build \
    # Debugging tools
    gdb \
    --no-install-recommends \
    && rm -rf /var/lib/apt/lists/*

# Set up alternatives for clang tools
RUN update-alternatives --install /usr/bin/clang clang /usr/bin/clang-18 100 \
    && update-alternatives --install /usr/bin/clang++ clang++ /usr/bin/clang++-18 100 \
    && update-alternatives --install /usr/bin/clangd clangd /usr/bin/clangd-18 100 \
    && update-alternatives --install /usr/bin/clang-format clang-format /usr/bin/clang-format-18 100

# Install CA certificates and update them
RUN apt-get update && apt-get install -y ca-certificates \
    && update-ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Install Mull from GitHub releases
RUN wget --no-check-certificate https://github.com/mull-project/mull/releases/download/0.27.0/Mull-18-0.27.0-LLVM-18.1.3-ubuntu-amd64-24.04.deb \
    && dpkg -i Mull-18-0.27.0-LLVM-18.1.3-ubuntu-amd64-24.04.deb \
    && rm Mull-18-0.27.0-LLVM-18.1.3-ubuntu-amd64-24.04.deb

# Create non-root user
RUN useradd -m -s /bin/bash vscode \
    && usermod -aG sudo vscode \
    && echo "vscode ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers

# Set environment variables
ENV CC=clang
ENV CXX=clang++

USER vscode
WORKDIR /workspace
