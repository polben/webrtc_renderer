#!/usr/bin/env bash

# USAGE: source ~/vbd-physics/install/linux/aliases.sh

# Resolve project root based on this file's location:
# install/linux/aliases.sh -> project root is ../..
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
export PROJECT_ROOT="$(cd -- "${SCRIPT_DIR}/../.." && pwd)"

alias build='bash "$PROJECT_ROOT/install/linux/build.sh"'
alias run='bash "$PROJECT_ROOT/install/linux/run.sh"'

echo "build and run aliases loaded"