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


int executerLigne(Shell *leShell, Ligne *uneLigne)
{
    Commande *uneCommande = &uneLigne->commandes[0];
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
    
   

