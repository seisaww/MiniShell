/**
 * @file internes.h
 * @brief Commandes internes (FM03) : cd, pwd, exit, echo, export, unset,
 *        et aiguillage vers alias, unalias, history.
 * @author Personne B
 *
 * Une commande interne s'exécute DANS LE PÈRE, sans fork :
 * un cd fait dans un fils ne changerait que le dossier du fils.
 */
#ifndef InternesH
#define InternesH

#include "typedef.h"

/**
 * @brief Indique si un nom de commande est une commande interne.
 * @param unNom  arguments[0] de la commande.
 * @return 1 si interne, 0 sinon.
 */
int estInterne(const char *unNom);

/**
 * @brief Exécute une commande interne dans le processus du shell.
 * @param leShell      État du shell (exit met quitter à 1).
 * @param uneCommande  Commande interne à exécuter.
 * @return Le code retour de la commande (0 = succès).
 */
int executerInterne(Shell *leShell, Commande *uneCommande);

#endif /* InternesH */
