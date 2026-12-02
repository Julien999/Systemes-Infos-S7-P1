#!/usr/bin/bash
set -e
cd "$(dirname "$0")"
 
for venv in venv ../venv; do
	if [ -f "$venv/bin/activate" ]; then
		source "$venv/bin/activate"
		break
	fi
done
 
echo "=== Compilation ==="
make clean
make all
 
echo "=== Benchmarks (POSIX, TAS et TATAS) ==="
make test
 
echo "=== Graphiques (parties 1 et 2) ==="
python3 graphes/generate_plot.py

echo "Terminé."
