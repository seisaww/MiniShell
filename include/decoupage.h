/**
 * @file decoupage.h
 * @brief Automate à états : transforme le texte tapé en une suite de jetons.
 * @author Personne A
 *
 * Exemple : la ligne   ls -l | grep a
 * donne les jetons      Mot(ls) Mot(-l) Tube Mot(grep) Mot(a)
 */
#ifndef DecoupageH
#define DecoupageH

#include "typedef.h"

/**
 * @brief Découpe une ligne en jetons grâce à l'automate.
 * @param unTexte    Ligne tapée par l'utilisateur (non modifiée).
 * @param desJetons  Tableau à remplir (NbMaxJetons cases).
 * @return Le nombre de jetons produits, ou -1 en cas d'erreur
 *         (trop de jetons) avec errno positionné.
 */
int decouperEnJetons(const char *unTexte, Jeton desJetons[NbMaxJetons]);

/**
 * @brief Libère les textes alloués par decouperEnJetons.
 * @param desJetons         Tableau de jetons.
 * @param unNombreDeJetons  Nombre de jetons remplis.
 */
void libererJetons(Jeton desJetons[], int unNombreDeJetons);

#endif /* DecoupageH */
