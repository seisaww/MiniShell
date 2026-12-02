/**
 * @file alias.c
 * @brief Alias (FM07).
 * @author Personne A
 */
#include <stdlib.h>
#include <string.h>
#include "alias.h"

char *remplacerAlias(const Shell *leShell, const char *unTexte)
{
    /* TODO (A) : si le premier mot est un alias, le remplacer. */
    (void)leShell;
    return strdup(unTexte);
}

int interneAlias(Shell *leShell, const Commande *uneCommande)
{
    /* TODO (A) */
    (void)leShell;
    (void)uneCommande;
    return 1;
}

int interneUnalias(Shell *leShell, const Commande *uneCommande)
{
    /* TODO (A) */
    (void)leShell;
    (void)uneCommande;
    return 1;
}

void libererAlias(Shell *leShell)
{
    for (int i = 0; i < leShell->nbAlias; i++) {
        free(leShell->lesAlias[i].nom);
        free(leShell->lesAlias[i].valeur);
    }
    leShell->nbAlias = 0;
}
