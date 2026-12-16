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

static int executerCommande(Shell *leShell, Commande *uneCommande)
{
    pid_t leRetourFork;
    int unStatut;

    if (estInterne(uneCommande->arguments[0])){
        return executerInterne(leShell, uneCommande);
    }

    leRetourFork = fork();

    if (leRetourFork == -1){
        perror("fork");
        return 1;
    }
    
    if (leRetourFork == 0){
         if (appliquerRedirections(uneCommande) == -1) 
         {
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


int executerLigne(Shell *leShell, Ligne *uneLigne)
{
    int unCode = 0;

    for (int i = 0; i < uneLigne->nbCommandes; i++) 
    {

        if (i > 0) 
        {
            if (uneLigne->liens[i - 1] == LienEt && unCode != 0) // lancer la 2e commande seulement si la 1ere a réussi
            {
                continue;
            } 

            if (uneLigne->liens[i - 1] == LienOu && unCode == 0) // lancer la 2e commande seulement si la 1ere a échoué
            {
                continue;
            }
        }

        unCode = executerCommande(leShell, &uneLigne->commandes[i]);
    }

    return unCode;
    
}
    
   

