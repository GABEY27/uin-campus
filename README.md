# UIN-Campus

Systeme de gestion academique et bibliotheque universitaire de UIN.

## Versions des outils
- **g++** : 15.2.0
- **CMake** : 4.2.3
- **Ninja** : 1.13.2
- **GDB** : 17.1
- **Git** : 2.53.0

## Commandes de construction
```bash
cmake --preset debug
cmake --build build/debug
./build/debug/uin-campus
```

## Demonstration complete
```bash
cmake -B build && cmake --build build
./scripts/demo.sh
```
Le script enchaine la gestion academique (saisie, releves, classement,
export CSV, rechargement JSON) puis la bibliotheque (emprunt, retard,
prolongation, retour, export CSV) en reutilisant les usagers crees.
Avec le preset debug : BUILD_DIR=build/debug ./scripts/demo.sh

## Modules
- Gestion academique : ./build/uin-campus (options --donnees, --export-csv)
- Bibliotheque : ./build/modules/bibliotheque/uin-bibliotheque
  (options --campus, --donnees) ; les usagers viennent du JSON campus.

## Tests
```bash
ctest --test-dir build --output-on-failure
```
3 suites : emprunts, catalogue, fusion bibliotheque.
