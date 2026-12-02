/**
 * @file internes.c
 * @brief Commandes internes (FM03, FM06, FM07).
 * @author Personne B
 */
#include "internes.h"
#include "alias.h"

int estInterne(const char *unNom)
{
    /* TODO (B) : comparer unNom à cd, pwd, exit, echo, export, alias. */
    (void)unNom;
    return 0;
}

int executerInterne(Shell *leShell, Commande *uneCommande)
{
    /* TODO (B) : aiguiller selon arguments[0].
     *   cd      -> chdir (sans argument : getenv("HOME"))
     *   pwd     -> getcwd
     *   exit    -> leShell->quitter = 1
     *   echo    -> afficher les arguments séparés par un espace
     *   export  -> setenv
     *   alias   -> interneAlias (A) */
    (void)leShell;
    (void)uneCommande;
    return 1;
}
