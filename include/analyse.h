/**
 * @file analyse.h
 * @brief Phase 1 « évaluation » : range les jetons dans une Ligne.
 * @author Personne A
 */
#ifndef AnalyseH
#define AnalyseH

#include "typedef.h"

/**
 * @brief Analyse une ligne : découpage en jetons puis remplissage de la Ligne.
 * @param unTexte   Ligne déjà passée par les alias et les variables.
 * @param uneLigne  Structure à remplir (mise à zéro par la fonction).
 * @return 0 si la ligne est correcte, -1 si erreur de syntaxe
 *         (opérateur sans commande, plus de 3 commandes, < sans fichier...).
 */
int analyserLigne(const char *unTexte, Ligne *uneLigne);

/**
 * @brief Libère tous les textes alloués dans une Ligne.
 * @param uneLigne  Ligne remplie par analyserLigne.
 */
void libererLigne(Ligne *uneLigne);

/**
 * @brief Affiche le contenu d'une Ligne (aide au débogage).
 * @param uneLigne  Ligne à afficher.
 */
void afficherLigne(const Ligne *uneLigne);

#endif /* AnalyseH */
