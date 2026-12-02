/**
 * @file main.c
 * @brief Point d'entrée de my_sh : boucle du prompt et mode batch (-c).
 * @author Personne A et Personne B
 *
 * Pour chaque ligne, le shell enchaîne :
 *   1. remplacerAlias     (alias.c)
 *   2. remplacerVariables (variables.c)
 *   3. analyserLigne      (analyse.c)    -> phase 1 : évaluation
 *   4. executerLigne      (execution.c)  -> phases 2 et 3 : exécution, résultat
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "typedef.h"
#include "alias.h"
#include "variables.h"
#include "analyse.h"
#include "execution.h"
#include "historique.h"
#include "signaux.h"

#define Invite "my_sh> "  /**< Texte du prompt. */

/**
 * @brief Indique si une ligne ne contient que des espaces ou tabulations.
 * @param unTexte  Ligne à tester.
 * @return 1 si la ligne est vide, 0 sinon.
 */
static int estVide(const char *unTexte)
{
    for (; *unTexte != '\0'; unTexte++) {
        if (*unTexte != ' ' && *unTexte != '\t')
            return 0;
    }
    return 1;
}

/**
 * @brief Fait passer une ligne par les 4 étapes, de l'alias à l'exécution.
 * @param leShell  État du shell.
 * @param unTexte  Ligne tapée (ou reçue avec -c).
 */
static void traiterTexte(Shell *leShell, const char *unTexte)
{
    char *texteSansAlias;
    char *texteSansVariables;
    Ligne uneLigne;

    if (estVide(unTexte))
        return;

    texteSansAlias = remplacerAlias(leShell, unTexte);
    if (texteSansAlias == NULL) {
        perror("my_sh: alias");
        return;
    }
    texteSansVariables = remplacerVariables(leShell, texteSansAlias);
    free(texteSansAlias);
    if (texteSansVariables == NULL) {
        perror("my_sh: variables");
        return;
    }

    if (analyserLigne(texteSansVariables, &uneLigne) == 0) {
        leShell->dernierCode = executerLigne(leShell, &uneLigne);
        libererLigne(&uneLigne);
    } else {
        leShell->dernierCode = 2;  /* comme bash pour une erreur de syntaxe */
    }
    free(texteSansVariables);
}

/**
 * @brief Boucle interactive : affiche le prompt, lit, traite, recommence.
 * @param leShell  État du shell.
 */
static void boucleInteractive(Shell *leShell)
{
    char   *uneLigneEnEntree = NULL;  /* tampon alloué par getline */
    size_t  tailleTampon     = 0;
    ssize_t nombreLus;

    while (!leShell->quitter) {
        printf(Invite);
        fflush(stdout);

        nombreLus = getline(&uneLigneEnEntree, &tailleTampon, stdin);
        if (nombreLus == -1) {        /* Ctrl+D ou fin de l'entrée */
            printf("\n");
            break;
        }
        if (nombreLus > 0 && uneLigneEnEntree[nombreLus - 1] == '\n')
            uneLigneEnEntree[nombreLus - 1] = '\0';

        if (!estVide(uneLigneEnEntree) && historiqueAjouter(uneLigneEnEntree) == -1)
            perror("my_sh: historique");

        traiterTexte(leShell, uneLigneEnEntree);
    }
    free(uneLigneEnEntree);
}

/**
 * @brief Point d'entrée.
 *
 * Usage : ./my_sh              mode interactif
 *         ./my_sh -c "ligne"   mode batch (FM05) : exécute la ligne puis quitte
 *
 * @return Le code retour de la dernière commande exécutée.
 */
int main(int argc, char *argv[])
{
    Shell leShell;

    memset(&leShell, 0, sizeof(leShell));
    signauxInstallerShell();

    if (argc == 3 && strcmp(argv[1], "-c") == 0) {
        leShell.modeBatch = 1;
        traiterTexte(&leShell, argv[2]);
    } else if (argc == 1) {
        if (historiqueOuvrir() == -1)
            perror("my_sh: historique indisponible");
        boucleInteractive(&leShell);
        historiqueFermer();
    } else {
        fprintf(stderr, "usage : %s [-c \"commande\"]\n", argv[0]);
        return 2;
    }

    libererAlias(&leShell);
    return leShell.dernierCode;
}
