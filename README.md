# Systemes-Infos-S7-P1

Le virtualenv local n'est pas nécessaire pour compiler ou lancer les expériences
et ne doit pas être inclus dans la soumission. Le Python système doit disposer
de Pandas et Matplotlib pour le script de graphiques. Sous Debian/Ubuntu :

```sh
sudo apt install python3-pandas python3-matplotlib
```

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
