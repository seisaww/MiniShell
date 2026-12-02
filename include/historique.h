/**
 * @file historique.h
 * @brief Historique des commandes sauvegardé dans un fichier (FM04).
 * @author Personne A
 *
 * Fichier utilisé : ~/.myShHistorique, ouvert avec O_APPEND (support 01B).
 */
#ifndef HistoriqueH
#define HistoriqueH

/**
 * @brief Ouvre (ou crée) le fichier d'historique.
 * @return 0 si succès, -1 si erreur (errno positionné).
 */
int historiqueOuvrir(void);

/**
 * @brief Ajoute une ligne à la fin du fichier d'historique.
 * @param unTexte  Ligne tapée (sans le \n final).
 * @return 0 si succès, -1 si erreur.
 */
int historiqueAjouter(const char *unTexte);

/**
 * @brief Commande interne « history » : affiche les lignes numérotées.
 * @return 0 si succès, 1 si erreur.
 */
int interneHistory(void);

/** @brief Ferme le fichier d'historique. */
void historiqueFermer(void);

#endif /* HistoriqueH */
