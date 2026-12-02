/**
 * @file signaux.c
 * @brief Signaux : SIGINT et SIGCHLD (support 04).
 * @author Personne B
 */
#include "signaux.h"

void signauxInstallerShell(void)
{
    /* TODO (B) : sigaction(SIGINT) avec SIG_IGN,
     * sigaction(SIGCHLD) avec un gestionnaire qui fait
     * waitpid(-1, NULL, WNOHANG) en boucle. */
}

void signauxRestaurerFils(void)
{
    /* TODO (B) : remettre SIGINT et SIGCHLD à SIG_DFL. */
}
