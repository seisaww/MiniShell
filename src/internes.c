/**
 * @file internes.c
 * @brief Commandes internes (FM03, FM06, FM07).
 * @author Personne B
 */
#include "internes.h"
#include "alias.h"
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int estInterne(const char *unNom)
{
    if (unNom == NULL) return 0;
    if (strcmp(unNom, "cd") == 0) return 1;
    if (strcmp(unNom, "pwd") == 0) return 1;
    if (strcmp(unNom, "exit") == 0) return 1;
    if (strcmp(unNom, "echo") == 0) return 1;
    if (strcmp(unNom, "export") == 0) return 1;
    if (strcmp(unNom, "alias") == 0) return 1;
    return 0;
}

static int interneCd(Commande *uneCommande) {
    char *unDossier = uneCommande->arguments[1];
    if (unDossier == NULL) {
        unDossier = getenv("HOME");
    }
    if (chdir(unDossier) == -1) {
        perror("cd");
        return 1;
    }

    return 0;
}

static int internePwd(void) {
    char unChemin[1024];
    if (getcwd(unChemin, sizeof(unChemin)) == NULL) {
        perror("pwd"); 
        return 1; 
    }
    printf("%s\n", unChemin);

    return 0;
}

static int interneEcho(Commande *uneCommande) {
    for (int i = 1; i < uneCommande->nbArguments; i++) {
        printf("%s", uneCommande->arguments[i]);
        if (i < uneCommande->nbArguments - 1) {
            printf(" ");
        }
    }

    printf("\n");
    return 0;
}

static int interneExport(Commande *uneCommande) {
    if (uneCommande->arguments[1] == NULL) {
        fprintf(stderr, "export : usage export NOM=valeur\n");
       return 1;
    }
    
    char *unEgal = strchr(uneCommande->arguments[1], '=');
    if (unEgal == NULL) {
        fprintf(stderr, "export : usage export NOM=valeur\n");
        return 1;
    }
    *unEgal = '\0';

    if (setenv(uneCommande->arguments[1], unEgal + 1, 1) == -1) {
        perror("export");
        return 1;
    }

    return 0;
}

static int interneExit(Shell *leShell) {
    leShell->quitter = 1;
    return 0;
}

int executerInterne(Shell *leShell, Commande *uneCommande)
{
    if (uneCommande->arguments[0] == NULL) return 1;

    if (strcmp(uneCommande->arguments[0], "cd") == 0) return interneCd(uneCommande);
    if (strcmp(uneCommande->arguments[0], "pwd") == 0) return internePwd();
    if (strcmp(uneCommande->arguments[0], "echo") == 0) return interneEcho(uneCommande);
    if (strcmp(uneCommande->arguments[0], "export") == 0) return interneExport(uneCommande);
    if (strcmp(uneCommande->arguments[0], "alias") == 0) return interneAlias(leShell, uneCommande);
    if (strcmp(uneCommande->arguments[0], "exit") == 0) return interneExit(leShell);

    return 1;
}

