# UIN-Campus

Système de gestion académique de l'UIN[span_7](start_span)[span_7](end_span).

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
