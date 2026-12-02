#!/usr/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
RESULTS_DIR="$ROOT/results"
TEMP="$(mktemp)"
trap 'rm -f "$TEMP"' EXIT

mkdir -p "$RESULTS_DIR"
make -C "$ROOT" all -s

# Fichiers de sortie
CSV="$RESULTS_DIR/compare_lock.csv"
header="threads"
for algorithm in tas tatas; do
    for i in {1..5}; do
        header="${header},${algorithm}_run${i}"
    done
done
printf '%s\n' "$header" > "$CSV"

for threads in 1 2 4 8 16 32; do
    line="$threads"
    printf 'Comparaison des verrous, %2d threads:' "$threads"
    for algorithm in tas tatas; do
        binary="$ROOT/src/part2/compare_lock"
        if [[ "$algorithm" == tatas ]]; then
            binary="${binary}_tatas"
        fi
        for i in {1..5}; do
            printf ' %s%d/5' "$algorithm" "$i"
            /usr/bin/time -f %e -o "$TEMP" "$binary" "$threads" >/dev/null
            line="${line},$(tr -d '\n' < "$TEMP")"
        done
    done
    printf '\n'
    printf '%s\n' "$line" >> "$CSV"
done
