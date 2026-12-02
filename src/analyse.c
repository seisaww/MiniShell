/**
 * @file analyse.c
 * @brief Jetons -> Ligne.
 * @author Personne A
 */
#include <stdio.h>
#include <string.h>
#include "analyse.h"
#include "decoupage.h"

int analyserLigne(const char *unTexte, Ligne *uneLigne)
{
    memset(uneLigne, 0, sizeof(*uneLigne));
    /* TODO (A) : appeler decouperEnJetons, puis parcourir les jetons :
     *   - JetonMot       -> argument de la commande en cours,
     *                       ou nom de fichier juste après < > >> <<
     *   - ; && || |      -> fermer la commande en cours, remplir liens[]
     *   - & en fin       -> arrierePlan = 1
     * Ne pas oublier arguments[nbArguments] = NULL pour execvp. */
    (void)unTexte;
    fprintf(stderr, "my_sh: analyse pas encore écrite\n");
    return -1;
}

void libererLigne(Ligne *uneLigne)
{
    /* TODO (A) : free de chaque argument et des noms de fichiers. */
    (void)uneLigne;
}

void afficherLigne(const Ligne *uneLigne)
{
    /* TODO (A) : afficher chaque commande, ses arguments,
     * ses redirections et le lien qui la suit. */
    (void)uneLigne;
}
