#!/usr/bin/env bash
# Demonstration complete UIN-Campus : gestion academique puis bibliotheque.
# Prerequis : projet compile dans build/ (cmake -B build && cmake --build build).
set -euo pipefail
cd "$(dirname "$0")/.."
BUILD_DIR="${BUILD_DIR:-build}"

echo "===== 1. GESTION ACADEMIQUE ====="
rm -f /tmp/campus-demo.json /tmp/classement.csv
printf 'Licence Informatique\n2026\nSemestre 1\n1\nGabey\nAminata\n3\nInformatique\nDiallo\nFatou\nScolarite\nAgent\n2\nINF101\nAlgorithmique\n6\n0\n2\n0.4\nINF102\nProgrammation C++\n6\n0\n3\n2\n2\n\nHamou\nMoussa\n14\n16\n12\n15\n\nDiallo\nAwa\n9\n11\n10\n13\n' \
  | ./$BUILD_DIR/uin-campus --donnees /tmp/campus-demo.json --export-csv /tmp/classement.csv
echo "--- CSV classement ---"
cat /tmp/classement.csv
echo "--- Relance depuis le JSON sauvegarde ---"
./$BUILD_DIR/uin-campus --donnees /tmp/campus-demo.json | head -8

echo
echo "===== 2. BIBLIOTHEQUE ====="
rm -f /tmp/biblio-demo.json /tmp/emprunts.csv
printf '2\nUIN-2026-001\nEX-001\n2026-09-01\n5\n6\n2026-10-01\n4\nEX-001\n3\nEX-001\n2026-10-02\n7\n/tmp/emprunts.csv\n0\n' \
  | ./$BUILD_DIR/modules/bibliotheque/uin-bibliotheque --campus /tmp/campus-demo.json --donnees /tmp/biblio-demo.json
echo "--- CSV emprunts ---"
cat /tmp/emprunts.csv
