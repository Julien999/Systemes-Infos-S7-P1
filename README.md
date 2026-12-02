# Systemes-Infos-S7-P1

`make` compile les programmes POSIX, TAS et TATAS. `make test` exécute cinq
mesures pour chaque configuration et produit les CSV dans `results/`.
`./experiments.sh` enchaîne la compilation, les mesures et la génération des
quatre graphiques PDF dans `results/` :

- `philosophes.pdf`, `producer_consumer.pdf` et `reader_writer.pdf` comparent
  les variantes POSIX, TAS et TATAS ;
- `compare_lock.pdf` compare les verrous TAS et TATAS sur 1, 2, 4, 8, 16 et
  32 threads.

Les variantes TATAS réutilisent l'opération atomique `xchg` de TAS, mais
n'effectuent cette opération qu'après avoir observé un verrou libre. Leur
sémaphore à attente active protège son compteur avec un verrou TATAS et
n'appelle aucune primitive POSIX de sémaphore.
