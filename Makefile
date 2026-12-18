DC := docker compose
RUN := $(DC) exec dev

.PHONY: up down shell build test run release compat clean

up: ; $(DC) up -d --build
down: ; $(DC) down
shell: ; $(RUN) bash
build: ; $(DC) bash -c 'cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DREDISCLONE_SANITIZE=ON > dev/null && cmake --build build/debug'
test: build ; $(RUN) ctest --test-dir build/debug --output-on-failure
run: build ; $(RUN) ./build/debug/redisclone --port 6381 --aof /tmp/dev.aof
release: ; $(RUN) bash -c 'cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release > dev/null && cmake --build build/release'
compat: ; $(RUN) bash scripts/compat.sh
clean: ; $(RUN) rm -rf build/debug build/release 