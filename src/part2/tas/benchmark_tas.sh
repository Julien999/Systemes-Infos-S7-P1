#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
RESULTS_DIR="$ROOT/results"
TEMP="$(mktemp)"
trap 'rm -f "$TEMP"' EXIT

mkdir -p "$RESULTS_DIR"
make -C "$ROOT" all -s

measure_program() {
    local csv="$1"
    local binary="$2"
    local total="$3"
    local mode="$4"
    local half=$((total / 2))
    local line="$total"

    printf 'TAS %-24s %2d threads:' "$(basename "$binary")" "$total"
    local run
    for run in 1 2 3 4 5; do
        printf ' %d/5' "$run"
        case "$mode" in
            single)
                /usr/bin/time -f %e -o "$TEMP" "$binary" "$total" >/dev/null
                ;;
            pair)
                /usr/bin/time -f %e -o "$TEMP" "$binary" "$half" "$half" >/dev/null
                ;;
            *)
                printf 'Mode de mesure inconnu : %s\n' "$mode" >&2
                return 1
                ;;
        esac
        line="${line},$(tr -d '\n' < "$TEMP")"
    done
    printf '\n'
    printf '%s\n' "$line" >> "$csv"
}

for program in philosophes producer_consumer reader_writer; do
    printf 'threads,run1,run2,run3,run4,run5\n' \
        > "$RESULTS_DIR/${program}_tas.csv"
done

for total in 2 4 8 16 32; do
    measure_program "$RESULTS_DIR/philosophes_tas.csv" \
        "$ROOT/src/part2/tas/philosophes_tas" "$total" single
    measure_program "$RESULTS_DIR/producer_consumer_tas.csv" \
        "$ROOT/src/part2/tas/producer_consumer_tas" "$total" pair
    measure_program "$RESULTS_DIR/reader_writer_tas.csv" \
        "$ROOT/src/part2/tas/reader_writer_tas" "$total" pair
done
