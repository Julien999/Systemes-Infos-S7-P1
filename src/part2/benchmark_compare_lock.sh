#!/usr/bin/bash
cd "$(dirname "$0")" || exit 1

MAKEFILE_DIR="../.."
TEMP="current_mesure.txt"

RESULTS_DIR="../../results"
mkdir -p "$RESULTS_DIR"

COMPLOCK_CSV="$RESULTS_DIR/compare_lock.csv"

# Compilation via le Makefile
if [ ! -x ./compare_lock ] || [ ! -x ./compare_lock_tatas ]; then
    make -C "$MAKEFILE_DIR" all -s
fi

# Fichiers de sortie
header="threads"
for algorithm in tas tatas; do
    for i in {1..5}; do
        header="$header,${algorithm}_run$i"
    done
done
echo "$header" > "$COMPLOCK_CSV"

measure() {
    local total=$1
    local algorithm=$2
    local binary=$3

    for i in {1..5}; do
        echo "$algorithm $i/5"
        { /usr/bin/time -f %e -o "$TEMP" "$binary" "$total"; } > /dev/null
        line="$line,$(tr -d '\n' < "$TEMP")"
    done
}

for total in 1 2 4 8 16 32; do
    line="$total"
    echo "Threads totaux : $total"

    #Tas
    measure "$total" tas ./compare_lock
    #Tatas
    measure "$total" tatas ./compare_lock_tatas
    printf '\n'
    echo "$line" >> "$COMPLOCK_CSV"
done

rm -f "$TEMP"