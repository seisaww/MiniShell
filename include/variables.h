/**
 * @file variables.h
 * @brief Remplacement des variables dans la ligne (FM06) : $HOME, $?, ...
 * @author Personne A
 */
#ifndef VariablesH
#define VariablesH

#include "typedef.h"

/**
 * @brief Remplace chaque $NOM par la valeur de la variable d'environnement,
 *        et $? par le code retour de la dernière commande.
 * @param leShell  État du shell (pour $?).
 * @param unTexte  Ligne tapée.
 * @return Une nouvelle chaîne allouée (à libérer avec free), ou NULL si erreur.
 */
char *remplacerVariables(const Shell *leShell, const char *unTexte);

#endif /* VariablesH */
