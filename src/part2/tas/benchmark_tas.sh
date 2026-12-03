#!/usr/bin/bash
cd "$(dirname "$0")" || exit 1

MAKEFILE_DIR="../../.."
TEMP="current_mesure.txt"

RESULTS_DIR="../../../results"
mkdir -p "$RESULTS_DIR"

PHILOSOPHES_CSV="$RESULTS_DIR/philosophes_tas.csv"
PRODCONS_CSV="$RESULTS_DIR/producer_consumer_tas.csv"
READWRITE_CSV="$RESULTS_DIR/reader_writer_tas.csv"

# Compilation via le Makefile
if [ ! -x ./philosophes_tas ] || [ ! -x ./producer_consumer_tas ] || [ ! -x ./reader_writer_tas ]; then
    make -C "$MAKEFILE_DIR" all -s
fi

# Fichiers de sortie
header="threads"
for i in {1..5}; do
    header="$header,run$i"
done
for csv in "$PHILOSOPHES_CSV" "$PRODCONS_CSV" "$READWRITE_CSV"; do
    echo "$header" > "$csv"
done

measure() {
    local csv=$1
    local total=$2
    shift 2 # Ignore les deux premiers paramètres donnés à la fonction (le csv et le total de threads)

    local line="$total"
    for i in {1..5}; do
        { /usr/bin/time -f %e -o "$TEMP" "$@"; } > /dev/null
        line="$line,$(tr -d '\n' < "$TEMP")"
    done
    echo "$line" >> "$csv"
}

for total in 2 4 8 16 32; do
    half=$((total / 2))
    echo "Threads totaux : $total"

    # Philosophes
    measure "$PHILOSOPHES_CSV" "$total" ./philosophes_tas "$total"
    # Producteurs/consommateurs
    measure "$PRODCONS_CSV" "$total" ./producer_consumer_tas "$half" "$half"
    # Lecteurs/écrivains
    measure "$READWRITE_CSV" "$total" ./reader_writer_tas "$half" "$half"
done

rm -f $TEMP