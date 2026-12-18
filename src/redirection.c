/**
 * @file redirection.c
 * @brief Redirections < > >> (open + dup2).
 * @author Personne B
 */
#include "redirection.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>         
#include <string.h> 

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

static int brancherHeredoc(const char *unDelimiteur)
{
    int unTube[2];
    char *uneLigne = NULL;
    size_t uneTaille = 0;
    ssize_t unNombreLus;



    if (pipe(unTube) == -1)
    {
        perror("pipe");
        return -1;
    }

    while ((unNombreLus = getline(&uneLigne, &uneTaille, stdin)) != -1)
    {
        if (unNombreLus > 0 && uneLigne[unNombreLus - 1] == '\n') {
            uneLigne[unNombreLus - 1] = '\0';
        }

        if (strcmp(uneLigne, unDelimiteur) == 0) {
            break;
        }

        write(unTube[1], uneLigne, strlen(uneLigne));
        write(unTube[1], "\n", 1);
    }

    free(uneLigne);
    close(unTube[1]);
    dup2(unTube[0], 0);
    close(unTube[0]);

    return 0;
}

int appliquerRedirections(const Commande *uneCommande)
{
    int lesOptions;

    if (uneCommande->fichierEntree != NULL) {
        if (brancherFichier(uneCommande->fichierEntree, O_RDONLY, 0) == -1) return -1;
    }

    
    if (uneCommande->delimiteur != NULL) 
    {
        if (brancherHeredoc(uneCommande->delimiteur) == -1)
        {
            return -1;
        } 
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