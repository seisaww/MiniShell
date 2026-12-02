/**
 * @file redirection.h
 * @brief Redirections < > >> << avec open + dup2 (supports 01B et 02A).
 * @author Personne B
 */
#ifndef RedirectionH
#define RedirectionH

#include "typedef.h"

/**
 * @brief Applique les redirections d'une commande.
 *
 * À appeler dans le FILS, après fork et avant execvp :
 * dup2 remplace l'entrée (0) ou la sortie (1) du processus courant.
 *
 * @param uneCommande  Commande dont on lit fichierEntree, fichierSortie, delimiteur.
 * @return 0 si succès, -1 si erreur (errno positionné).
 */
int appliquerRedirections(const Commande *uneCommande);

#endif /* RedirectionH */
