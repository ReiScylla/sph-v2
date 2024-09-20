FROM gcc:14.2.0


ARG USERNAME

RUN useradd -m $USERNAME

RUN apt update && \
    apt install -y \
    clang-format \
    cmake \
    curl \
    gdb \
    libgl1-mesa-dev \
    libudev-dev \
    libx11-dev \
    libxcursor-dev \
    libxi-dev \
    libxrandr-dev \
    ninja-build \
    tar \
    unzip \
    zip

# vcpkg
USER $USERNAME
WORKDIR /home/$USERNAME
RUN git clone https://github.com/microsoft/vcpkg.git && \
    cd vcpkg && \
    ./bootstrap-vcpkg.sh
