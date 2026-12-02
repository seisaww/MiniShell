# MiniShell « my_sh »

Projet du module Système d'exploitation avancé (INGE 2A) : un mini interpréteur
de commandes en C, en binôme.

## Compiler et lancer

Sous Linux ou WSL :

```
make              # compile et crée ./my_sh
./my_sh           # mode interactif
./my_sh -c "ls"   # mode batch : exécute la ligne puis quitte
```

Autres cibles : `make coverage` (rapport gcov), `make doc` (doxygen), `make clean`.
Page de manuel : `man ./man/my_sh.1`.

## Organisation

| Dossier | Contenu |
| --- | --- |
| `include/` | `typedef.h` (structures partagées) et tous les `.h` |
| `src/` | `main.c` et tous les `.c` |
| `man/` | page de manuel `my_sh.1` |
| `tests/` | `lancerTests.sh`, qui compare `my_sh -c` et `sh -c` |

## Conventions

- Types et constantes en PascalCase (`Commande`, `NbMaxCommandes`), fonctions et
  champs en camelCase (`analyserLigne`, `nbArguments`), paramètres avec un article
  (`uneLigne`, `leShell`). Pas de tiret du bas ni d'accent dans le code.
- Chaque fonction est documentée au format doxygen.
- Chaque appel système est testé, les erreurs sont affichées avec `perror`.
- Une branche par personne et par fonctionnalité ; `main` compile toujours.
