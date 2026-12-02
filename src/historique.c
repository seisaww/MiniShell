/**
 * @file historique.c
 * @brief Historique dans ~/.myShHistorique (FM04).
 * @author Personne A
 */
#include "historique.h"

int historiqueOuvrir(void)
{
    /* TODO (A) : construire le chemin avec getenv("HOME"),
     * puis open(chemin, O_WRONLY | O_CREAT | O_APPEND, 0600). */
    return 0;
}

int historiqueAjouter(const char *unTexte)
{
    /* TODO (A) : write du texte puis d'un \n. */
    (void)unTexte;
    return 0;
}

int interneHistory(void)
{
    /* TODO (A) : relire le fichier et afficher les lignes numérotées. */
    return 1;
}

void historiqueFermer(void)
{
    /* TODO (A) : close. */
}
