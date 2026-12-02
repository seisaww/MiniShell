/**
 * @file internes.c
 * @brief Commandes internes (FM03, FM06, FM07, FM04).
 * @author Personne B
 */
#include "internes.h"
#include "alias.h"
#include "historique.h"

int estInterne(const char *unNom)
{
    /* TODO (B) : comparer unNom à cd, pwd, exit, echo, export,
     * unset, alias, unalias, history. */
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
     *   export  -> setenv ; unset -> unsetenv
     *   alias / unalias -> interneAlias / interneUnalias (A)
     *   history -> interneHistory (A) */
    (void)leShell;
    (void)uneCommande;
    return 1;
}
