/**
 * @file variables.c
 * @brief Remplacement de $NOM et $? (FM06).
 * @author Personne A
 */
#include <stdlib.h>
#include <string.h>
#include "variables.h"

char *remplacerVariables(const Shell *leShell, const char *unTexte)
{
    /* TODO (A) : chercher les $, lire le nom, getenv(nom),
     * et construire une nouvelle chaîne. $? -> leShell->dernierCode.
     * Attention : pas de remplacement entre guillemets simples. */
    (void)leShell;
    return strdup(unTexte);
}
