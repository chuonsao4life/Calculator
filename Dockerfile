# syntax=docker/dockerfile:1

# ==============================================================================
# Stage 1: Builder (Compiles Qt6 C++17 app and test suite inside Docker)
# ==============================================================================
FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    ninja-build \
    qt6-base-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON \
    && cmake --build build --parallel

# ==============================================================================
# Stage 2: Test (Runs automated Qt Test suite headlessly with offscreen QPA)
# ==============================================================================
FROM builder AS test

ENV QT_QPA_PLATFORM=offscreen

CMD ["ctest", "--test-dir", "build", "--output-on-failure"]

# ==============================================================================
# Stage 3: Runtime (Lean image with Qt6 Widgets + X11/XCB runtime libraries)
# ==============================================================================
FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive \
    QT_QPA_PLATFORM=xcb \
    QT_X11_NO_MITSHM=1

RUN apt-get update && apt-get install -y --no-install-recommends \
    libqt6widgets6t64 \
    qt6-qpa-plugins \
    libxkbcommon-x11-0 \
    libxcb-cursor0 \
    libxcb-icccm4 \
    libxcb-image0 \
    libxcb-keysyms1 \
    libxcb-randr0 \
    libxcb-render-util0 \
    libxcb-shape0 \
    libxcb-xinerama0 \
    libgl1 \
    libegl1 \
    fontconfig \
    fonts-dejavu-core \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --create-home --shell /bin/bash appuser
USER appuser
WORKDIR /home/appuser

COPY --from=builder /app/build/calculator /usr/local/bin/calculator

ENTRYPOINT ["/usr/local/bin/calculator"]
