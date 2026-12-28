#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

CC="${CC:-cc}"
CFLAGS="-std=c99 -Wall -Wextra -Werror -pedantic"

echo "[1/2] Compiling and running ilp1_test.c ($CC $CFLAGS)..."
"$CC" $CFLAGS "$SCRIPT_DIR/ilp1_test.c" -lm -o "$TMP_DIR/ilp1_test"
"$TMP_DIR/ilp1_test"

echo "[2/2] Compiling and running snb_test.c ($CC $CFLAGS)..."
"$CC" $CFLAGS "$SCRIPT_DIR/snb_test.c" -o "$TMP_DIR/snb_test"
"$TMP_DIR/snb_test"

echo "[OK] All Silex C99 spec reference tests passed with zero warnings."
