/**
 * @file redirection.c
 * @brief Redirections < > >> << (open + dup2).
 * @author Personne B
 */
#include "redirection.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>


int appliquerRedirections(const Commande *uneCommande)
{
    int unFichier;

    if (uneCommande->fichierEntree != NULL) 
    {
        unFichier = open(uneCommande->fichierEntree, O_RDONLY);
        if (unFichier == -1) {
            perror(uneCommande->fichierEntree);
            return -1;
        }
        dup2(unFichier, 0);
        close(unFichier);
    }

    if (uneCommande->fichierSortie != NULL) 
    {
        if (uneCommande->modeSortie == SortieAjoute){
            unFichier = open(uneCommande->fichierSortie, O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (unFichier == -1) 
            {
                perror(uneCommande->fichierSortie);
                return -1;
            }
            dup2(unFichier, 1);
            close(unFichier);
        }

        if (uneCommande->modeSortie == SortieEcrase){
            unFichier = open(uneCommande->fichierSortie, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (unFichier == -1) 
            {
                perror(uneCommande->fichierSortie);
                return -1;
            }
            dup2(unFichier, 1);
            close(unFichier);
        }
       
    }


    return 0;
}
