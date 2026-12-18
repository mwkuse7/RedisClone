#!/usr/bin/env bash

# This script runs the same commands on a real redis server (port 6380) and the redis clone (port 6381), then compares the outputs.

set -euo pipefail

cmds="$1:-/scripts/compat/basic.txt"

diff -u <(redis-cli -p 6380 < "$cmds") <(redis-cli -p 6381 < "$cmds") && echo "Identical"
