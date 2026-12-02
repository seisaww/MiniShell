/**
 * @file decoupage.c
 * @brief Automate à états : texte -> jetons.
 * @author Personne A
 */
#include <stdlib.h>
#include "decoupage.h"

int decouperEnJetons(const char *unTexte, Jeton desJetons[NbMaxJetons])
{
    /* TODO (A) : parcourir unTexte caractère par caractère.
     * Partir de EtatEntreMots, et pour chaque caractère décider :
     *   - quel jeton terminer ou commencer,
     *   - dans quel état passer.
     * Conseil : dessiner l'automate sur papier AVANT de coder
     * (il ira dans le rapport). */
    (void)unTexte;
    (void)desJetons;
    return 0;
}

void libererJetons(Jeton desJetons[], int unNombreDeJetons)
{
    for (int i = 0; i < unNombreDeJetons; i++) {
        free(desJetons[i].texte);
        desJetons[i].texte = NULL;
    }
}
