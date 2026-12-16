/**
 * @file redirection.c
 * @brief Redirections < > >> (open + dup2).
 * @author Personne B
 */
#include "redirection.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

static int brancherFichier(const char *unNom, int lesOptions, int unDescripteur)
{
    int unFichier = open(unNom, lesOptions, 0644);

    if (unFichier == -1) {
        perror(unNom);
        return -1;
    }
    dup2(unFichier, unDescripteur);
    close(unFichier);
    return 0;
}

int appliquerRedirections(const Commande *uneCommande)
{
    int lesOptions;

    if (uneCommande->fichierEntree != NULL) {
        if (brancherFichier(uneCommande->fichierEntree, O_RDONLY, 0) == -1) return -1;
    }

    if (uneCommande->fichierSortie != NULL) {
        if (uneCommande->modeSortie == SortieAjoute) {
            lesOptions = O_WRONLY | O_CREAT | O_APPEND;
        }
        else {
            lesOptions = O_WRONLY | O_CREAT | O_TRUNC;
        }
        if (brancherFichier(uneCommande->fichierSortie, lesOptions, 1) == -1) return -1;
    }

    return 0;
}