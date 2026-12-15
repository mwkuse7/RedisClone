# syntax=docker/dockerfile:1

# BUILD STAGE
FROM ubuntu:20.04 AS build
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake ninja-build \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt ./
COPY src ./src
RUN cmake -S . -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DMINIREDIS_BUILD_TESTS=OFF \
    && cmake --build build --target miniredis

# RUN STAGE
FROM ubuntu:20.04 AS runtime
RUN useradd --system --uid 10001 miniredis \
    && mkdir /data && chown miniredis /data

COPY --from=build /src/build/miniredis /usr/local/bin/miniredis

USER miniredis
WORKDIR /data
VOLUME /data
EXPOSE 6379

ENTRYPOINT ["miniredis"]
CMD ["--port", "6379", "--aof", "/data/appendonly.aof", "--fsync", "everysec"]