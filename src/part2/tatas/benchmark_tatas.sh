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

    for _ in 1 2 3 4 5; do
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
    printf '%s\n' "$line" >> "$csv"
}

for implementation in tas tatas; do
    case "$implementation" in
        tas)
            program_dir="$ROOT/src/part2/tas"
            suffix="_tas"
            ;;
        tatas)
            program_dir="$ROOT/src/part2/tatas"
            suffix="_tatas"
            ;;
    esac

    for program in philosophes producer_consumer reader_writer; do
        csv="$RESULTS_DIR/${program}${suffix}.csv"
        printf 'threads,run1,run2,run3,run4,run5\n' > "$csv"
    done

    for total in 2 4 8 16 32; do
        measure_program "$RESULTS_DIR/philosophes${suffix}.csv" \
            "$program_dir/philosophes${suffix}" "$total" single
        measure_program "$RESULTS_DIR/producer_consumer${suffix}.csv" \
            "$program_dir/producer_consumer${suffix}" "$total" pair
        measure_program "$RESULTS_DIR/reader_writer${suffix}.csv" \
            "$program_dir/reader_writer${suffix}" "$total" pair
    done
done
