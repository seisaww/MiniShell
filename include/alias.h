/**
 * @file alias.h
 * @brief Gestion des alias (FM07) : alias ll='ls -al'.
 * @author Personne A
 */
#ifndef AliasH
#define AliasH

#include "typedef.h"

/**
 * @brief Remplace le premier mot de la ligne s'il correspond à un alias.
 * @param leShell  État du shell (table des alias).
 * @param unTexte  Ligne tapée.
 * @return Une nouvelle chaîne allouée (à libérer avec free), ou NULL si erreur.
 */
char *remplacerAlias(const Shell *leShell, const char *unTexte);

/**
 * @brief Commande interne « alias » : alias, alias nom='valeur'.
 * @param leShell      État du shell.
 * @param uneCommande  Commande dont arguments[0] vaut "alias".
 * @return 0 si succès, 1 si erreur.
 */
int interneAlias(Shell *leShell, const Commande *uneCommande);

/**
 * @brief Commande interne « unalias » : supprime un alias.
 * @param leShell      État du shell.
 * @param uneCommande  Commande dont arguments[0] vaut "unalias".
 * @return 0 si succès, 1 si l'alias n'existe pas.
 */
int interneUnalias(Shell *leShell, const Commande *uneCommande);

/**
 * @brief Libère la table des alias à la fermeture du shell.
 * @param leShell  État du shell.
 */
void libererAlias(Shell *leShell);

#endif /* AliasH */
