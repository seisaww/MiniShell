/**
 * @file signaux.h
 * @brief Gestion des signaux (support 04) : Ctrl+C et fils en arrière-plan.
 * @author Personne B
 */
#ifndef SignauxH
#define SignauxH

/**
 * @brief Réglages du shell au démarrage.
 *
 * - SIGINT (Ctrl+C) ignoré : le shell ne meurt pas.
 * - SIGCHLD détourné : ramasse les fils terminés lancés avec &.
 */
void signauxInstallerShell(void);

/**
 * @brief Réglages du fils, à appeler après fork et AVANT execvp.
 *
 * Après exec, un signal ignoré reste ignoré : il faut remettre
 * SIGINT à SIG_DFL pour que Ctrl+C puisse arrêter la commande.
 */
void signauxRestaurerFils(void);

#endif /* SignauxH */
