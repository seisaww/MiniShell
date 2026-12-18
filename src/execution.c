/**
 * @file execution.c
 * @brief Exécution d'une Ligne : fork, exec, wait, tubes, liens.
 * @author Personne B
 */
#include "execution.h"
#include "internes.h"
#include "redirection.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h> 
#include <sys/wait.h>

static int executerExterne(Commande *uneCommande)
{
    pid_t leRetourFork;
    int unStatut;

    leRetourFork = fork();

    if (leRetourFork == -1) {
        perror("fork");
        return 1;
    }

    if (leRetourFork == 0) {
        if (appliquerRedirections(uneCommande) == -1) {
            exit(1);
        }
        execvp(uneCommande->arguments[0], uneCommande->arguments);
        perror(uneCommande->arguments[0]);
        exit(127);
    }

    if (waitpid(leRetourFork, &unStatut, 0) == -1) {
        perror("waitpid");
        return 1;
    }
    return WEXITSTATUS(unStatut);
}

static int executerInterneRedirigee(Shell *leShell, Commande *uneCommande)
{
    int unCode = 1;
    int uneSauvegardeEntree = dup(0);
    int uneSauvegardeSortie = dup(1);

    if (appliquerRedirections(uneCommande) == 0) 
    {
        unCode = executerInterne(leShell, uneCommande);
    }

    fflush(stdout);
    dup2(uneSauvegardeEntree, 0);
    dup2(uneSauvegardeSortie, 1);
    close(uneSauvegardeEntree);
    close(uneSauvegardeSortie);

    return unCode;
}

static int executerCommande(Shell *leShell, Commande *uneCommande)
{
    if (estInterne(uneCommande->arguments[0])) {
        return executerInterneRedirigee(leShell, uneCommande);
    }
    return executerExterne(uneCommande);
}

static void executerDansFils(Shell *leShell, Commande *uneCommande)
{
    if (appliquerRedirections(uneCommande) == -1) {
        exit(1);
    }
    if (estInterne(uneCommande->arguments[0])) {
        exit(executerInterne(leShell, uneCommande));
    }
    execvp(uneCommande->arguments[0], uneCommande->arguments);
    perror(uneCommande->arguments[0]);
    exit(127);
}

static void brancherTubes(int lEntreePrecedente, int unTube[2], int unTubeApres)
{
    if (lEntreePrecedente != -1) {
        dup2(lEntreePrecedente, 0);
        close(lEntreePrecedente);
    }
    if (unTubeApres) {
        dup2(unTube[1], 1);
        close(unTube[0]);
        close(unTube[1]);
    }
}

static int attendreFils(pid_t lesPid[], int unNombre)
{
    int unStatut;
    int unCode = 0;

    for (int k = 0; k < unNombre; k++) {
        if (waitpid(lesPid[k], &unStatut, 0) == -1) {
            perror("waitpid");
            unCode = 1;
        }
        else {
            unCode = WEXITSTATUS(unStatut);
        }
    }
    return unCode;
}

static int executerTubes(Shell *leShell, Ligne *uneLigne, int leDebut, int laFin)
{
    int unTube[2];
    int lEntreePrecedente = -1;
    pid_t lesPid[NbMaxCommandes];

    for (int k = leDebut; k <= laFin; k++) {
        int unTubeApres = (k < laFin);

        if (unTubeApres && pipe(unTube) == -1) {
            perror("pipe");
            return 1;
        }

        lesPid[k - leDebut] = fork();
        if (lesPid[k - leDebut] == -1) {
            perror("fork");
            return 1;
        }

        if (lesPid[k - leDebut] == 0) {
            brancherTubes(lEntreePrecedente, unTube, unTubeApres);
            executerDansFils(leShell, &uneLigne->commandes[k]);
        }

        if (lEntreePrecedente != -1) {
            close(lEntreePrecedente);
        }
        if (unTubeApres) {
            close(unTube[1]);
            lEntreePrecedente = unTube[0];
        }
    }

    return attendreFils(lesPid, laFin - leDebut + 1);
}

int executerLigneAuPremierPlan(Shell *leShell, Ligne *uneLigne)
{
    int unCode = 0;

    for (int i = 0; i < uneLigne->nbCommandes; i++)
    {
        if (i > 0)
        {
            if (uneLigne->liens[i - 1] == LienEt && unCode != 0) continue;
            if (uneLigne->liens[i - 1] == LienOu && unCode == 0) continue;
        }

        int laFin = i;
        while (laFin < uneLigne->nbCommandes - 1 && uneLigne->liens[laFin] == LienTube) {
            laFin++;
        }

        if (laFin > i) {
            unCode = executerTubes(leShell, uneLigne, i, laFin);
            i = laFin;
        }
        else {
            unCode = executerCommande(leShell, &uneLigne->commandes[i]);
        }
    }

    return unCode;
}

int executerLigne(Shell *leShell, Ligne *uneLigne)
{
    pid_t lePid;

    while (waitpid(-1, NULL, WNOHANG) > 0) { }

    if (uneLigne->arrierePlan != 1) {
        return executerLigneAuPremierPlan(leShell, uneLigne);
    }

    lePid = fork();

    if (lePid == -1)
    {
        perror("fork");
        return 1;
    }

    if (lePid == 0)
    {
        exit(executerLigneAuPremierPlan(leShell, uneLigne));
    }

    printf("[%d]\n", lePid);
    return 0;
}
   

