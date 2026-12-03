#!/usr/bin/bash
set -euo pipefail
cd "$(dirname "$0")"

if ! python3 -c 'import pandas; import matplotlib.pyplot' >/dev/null 2>&1; then
	echo "Pandas et Matplotlib sont requis pour générer les graphiques." >&2
	echo "Debian/Ubuntu : sudo apt install python3-pandas python3-matplotlib" >&2
	echo "Ou avec pip : python3 -m pip install --user pandas matplotlib" >&2
	exit 1
fi

echo "=== Compilation ==="
make clean
# make all

echo "=== Benchmarks (POSIX, TAS et TATAS) ==="
make test

echo "=== Affichage des résultats CSV ==="
for file in results/*.csv; do
    if [ -f "$file" ]; then
        echo "===== $file ====="
        cat "$file"
        echo ""
    fi
done

echo "=== Graphiques (parties 1 et 2) ==="
python3 graphes/generate_plot.py

echo "Terminé."