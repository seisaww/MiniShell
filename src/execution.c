/**
 * @file execution.c
 * @brief Exécution d'une Ligne : fork, exec, wait, tubes, liens.
 * @author Personne B
 */
#include "execution.h"
#include "internes.h"
#include "redirection.h"
#include "signaux.h"

int executerLigne(Shell *leShell, Ligne *uneLigne)
{
    /* TODO (B) : pour chaque commande de la ligne :
     *   - interne ?  -> executerInterne, dans le père ;
     *   - externe ?  -> fork ; dans le fils : signauxRestaurerFils,
     *                   dup2 des tubes, appliquerRedirections, execvp ;
     *                   dans le père : waitpid (sauf arrierePlan).
     *   - liens[i] décide si on lance la suivante (&&, ||, ;)
     *     ou si on la relie par un tube (|). */
    (void)leShell;
    (void)uneLigne;
    return 0;
}
