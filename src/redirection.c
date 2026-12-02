/**
 * @file redirection.c
 * @brief Redirections < > >> << (open + dup2).
 * @author Personne B
 */
#include "redirection.h"

int appliquerRedirections(const Commande *uneCommande)
{
    /* TODO (B) :
     *   <   open(O_RDONLY)                    puis dup2(fd, 0)
     *   >   open(O_WRONLY|O_CREAT|O_TRUNC)    puis dup2(fd, 1)
     *   >>  open(O_WRONLY|O_CREAT|O_APPEND)   puis dup2(fd, 1)
     *   <<  lire jusqu'au délimiteur, l'écrire dans un tube,
     *       puis dup2(bout lecture, 0)
     * Toujours close(fd) après dup2. */
    (void)uneCommande;
    return 0;
}
