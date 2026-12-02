/**
 * @file execution.h
 * @brief Phases 2 et 3 : exécute une Ligne et rend le code retour.
 * @author Personne B
 */
#ifndef ExecutionH
#define ExecutionH

#include "typedef.h"

/**
 * @brief Exécute les commandes d'une ligne en respectant ; && || | et &.
 *
 * Les commandes externes sont lancées dans des fils (fork + execvp),
 * le père attend leur fin (waitpid) sauf si la ligne est en arrière-plan.
 *
 * @param leShell   État du shell (dernierCode est mis à jour).
 * @param uneLigne  Ligne remplie par analyserLigne.
 * @return Le code retour de la dernière commande exécutée.
 */
int executerLigne(Shell *leShell, Ligne *uneLigne);

#endif /* ExecutionH */
