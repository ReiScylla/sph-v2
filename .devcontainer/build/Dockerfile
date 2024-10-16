FROM gcc:14.2.0

ARG USERNAME
ARG GITLAB_API_TOKEN

RUN useradd -m $USERNAME

RUN apt update && \
    apt install -y \
    clang-format \
    cmake \
    curl \
    gdb \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libudev-dev \
    libx11-dev \
    libxcursor-dev \
    libxi-dev \
    libxrandr-dev \
    mesa-utils \
    mono-complete \
    ninja-build \
    pkg-config \
    python3-jinja2 \
    tar \
    unzip \
    x11proto-core-dev \
    xorg-dev \
    zip

# vcpkg
USER $USERNAME
WORKDIR /home/$USERNAME
RUN git clone https://github.com/microsoft/vcpkg.git && \
    cd vcpkg && \
    ./bootstrap-vcpkg.sh && \
    ./vcpkg fetch nuget

WORKDIR /home/$USERNAME/vcpkg/downloads/tools/nuget-6.10.0-linux
RUN mono nuget.exe source Add -Name gitlab-nuget -Source "https://gitlab.com/api/v4/projects/61734752/packages/nuget/index.json" && \
    mono nuget.exe setapikey ${GITLAB_API_TOKEN} -Source gitlab-nuget
