#!/bin/sh
# Lance quelques lignes dans my_sh en mode batch et compare avec sh.
# Usage : ./tests/lancerTests.sh ./my_sh
# Utilisé aussi par « make coverage » pour remplir le rapport gcov.

shellTeste="${1:-./my_sh}"
reussis=0
rates=0

tester() {
    attendu=$(sh -c "$1" 2>&1)
    obtenu=$("$shellTeste" -c "$1" 2>&1)
    if [ "$attendu" = "$obtenu" ]; then
        reussis=$((reussis + 1))
        echo "OK      $1"
    else
        rates=$((rates + 1))
        echo "ÉCHEC   $1"
    fi
}

# TODO : ajouter une ligne par cas du plan de tests.
tester "echo bonjour"
tester "ls"
tester "ls ; echo fin"
tester "ls fichierAbsent || echo secours"
tester "ls | wc -l"

echo "$reussis réussis, $rates ratés"
