
/**
 * @file analyse.c
 * @brief Jetons -> Ligne.
 * @author Personne A
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "analyse.h"
#include "decoupage.h"

/**
 * @brief Duplique une chaîne de caractères.
 */
static char *dupliquerTexte(const char *texte)
{
    size_t longueur = strlen(texte);
    char *copie = malloc(longueur + 1);

    if (copie == NULL) {
        return NULL;
    }

    memcpy(copie, texte, longueur + 1);
    return copie;
}

/**
 * @brief Commence une nouvelle commande dans la ligne.
 */
static int commencerCommande(Ligne *uneLigne)
{
    if (uneLigne->nbCommandes >= NbMaxCommandes) {
        errno = E2BIG;
        return -1;
    }

    int indice = uneLigne->nbCommandes;

    memset(&uneLigne->commandes[indice], 0,
           sizeof(Commande));

    uneLigne->commandes[indice].modeSortie = SortieEcrase;
    uneLigne->nbCommandes++;

    return 0;
}

/**
 * @brief Vérifie qu'une commande possède au moins un nom.
 */
static int commandeValide(const Commande *uneCommande)
{
    return uneCommande->nbArguments > 0;
}

/**
 * @brief Ajoute un argument à une commande.
 */
static int ajouterArgument(Commande *uneCommande,
                           const char *unTexte)
{
    if (uneCommande->nbArguments >= NbMaxArguments) {
        errno = E2BIG;
        return -1;
    }

    char *copie = dupliquerTexte(unTexte);

    if (copie == NULL) {
        return -1;
    }

    uneCommande->arguments[uneCommande->nbArguments] = copie;
    uneCommande->nbArguments++;

    /* execvp attend un tableau terminé par NULL. */
    uneCommande->arguments[uneCommande->nbArguments] = NULL;

    return 0;
}

/**
 * @brief Analyse une ligne : découpage puis remplissage de Ligne.
 *
 * @param unTexte Ligne à analyser.
 * @param uneLigne Structure à remplir.
 * @return 0 si OK, -1 si erreur.
 */
int analyserLigne(const char *unTexte, Ligne *uneLigne)
{
    if (unTexte == NULL || uneLigne == NULL) {
        errno = EINVAL;
        return -1;
    }

    memset(uneLigne, 0, sizeof(*uneLigne));

    Jeton jetons[NbMaxJetons];

    int nombreJetons = decouperEnJetons(unTexte, jetons);

    if (nombreJetons < 0) {
        return -1;
    }

    int commandeEnAttente = 0;
    int arrierePlanTrouve = 0;

    for (int i = 0; i < nombreJetons; i++) {

        Jeton *jeton = &jetons[i];

        /*
         * Si une nouvelle commande doit commencer,
         * on réserve sa place dans Ligne.
         */
        if (uneLigne->nbCommandes == 0 || commandeEnAttente) {

            if (jeton->type == JetonArrierePlan) {
                errno = EINVAL;
                goto erreur;
            }

            if (commencerCommande(uneLigne) == -1) {
                goto erreur;
            }

            commandeEnAttente = 0;
        }

        int indice = uneLigne->nbCommandes - 1;
        Commande *commande = &uneLigne->commandes[indice];

        switch (jeton->type) {

            /* -------------------------------- */
            /* Mot : commande ou argument       */
            /* -------------------------------- */

            case JetonMot:

                if (ajouterArgument(commande, jeton->texte) == -1) {
                    goto erreur;
                }

                break;

            /* -------------------------------- */
            /* Redirection d'entrée : <         */
            /* -------------------------------- */

            case JetonEntree:

                if (commande->fichierEntree != NULL ||
                    i + 1 >= nombreJetons ||
                    jetons[i + 1].type != JetonMot) {
                    errno = EINVAL;
                    goto erreur;
                }

                commande->fichierEntree =
                    dupliquerTexte(jetons[i + 1].texte);

                if (commande->fichierEntree == NULL) {
                    goto erreur;
                }

                i++;
                break;

            /* -------------------------------- */
            /* Redirection de sortie : >        */
            /* -------------------------------- */

            case JetonSortie:

                if (commande->fichierSortie != NULL ||
                    i + 1 >= nombreJetons ||
                    jetons[i + 1].type != JetonMot) {
                    errno = EINVAL;
                    goto erreur;
                }

                commande->fichierSortie =
                    dupliquerTexte(jetons[i + 1].texte);

                if (commande->fichierSortie == NULL) {
                    goto erreur;
                }

                commande->modeSortie = SortieEcrase;

                i++;
                break;

            /* -------------------------------- */
            /* Ajout en fin de fichier : >>     */
            /* -------------------------------- */

            case JetonAjout:

                if (commande->fichierSortie != NULL ||
                    i + 1 >= nombreJetons ||
                    jetons[i + 1].type != JetonMot) {
                    errno = EINVAL;
                    goto erreur;
                }

                commande->fichierSortie =
                    dupliquerTexte(jetons[i + 1].texte);

                if (commande->fichierSortie == NULL) {
                    goto erreur;
                }

                commande->modeSortie = SortieAjoute;

                i++;
                break;

            /* -------------------------------- */
            /* Here-document : <<               */
            /* -------------------------------- */

            case JetonHeredoc:

                if (commande->delimiteur != NULL ||
                    i + 1 >= nombreJetons ||
                    jetons[i + 1].type != JetonMot) {
                    errno = EINVAL;
                    goto erreur;
                }

                commande->delimiteur =
                    dupliquerTexte(jetons[i + 1].texte);

                if (commande->delimiteur == NULL) {
                    goto erreur;
                }

                i++;
                break;

            /* -------------------------------- */
            /* Séparateur : ;                   */
            /* -------------------------------- */

            case JetonSequence:

                if (!commandeValide(commande)) {
                    errno = EINVAL;
                    goto erreur;
                }

                uneLigne->liens[indice] = LienSequence;
                commandeEnAttente = 1;
                break;

            /* -------------------------------- */
            /* Opérateur : &&                   */
            /* -------------------------------- */

            case JetonEt:

                if (!commandeValide(commande)) {
                    errno = EINVAL;
                    goto erreur;
                }

                uneLigne->liens[indice] = LienEt;
                commandeEnAttente = 1;
                break;

            /* -------------------------------- */
            /* Opérateur : ||                   */
            /* -------------------------------- */

            case JetonOu:

                if (!commandeValide(commande)) {
                    errno = EINVAL;
                    goto erreur;
                }

                uneLigne->liens[indice] = LienOu;
                commandeEnAttente = 1;
                break;

            /* -------------------------------- */
            /* Pipe : |                         */
            /* -------------------------------- */

            case JetonTube:

                if (!commandeValide(commande)) {
                    errno = EINVAL;
                    goto erreur;
                }

                uneLigne->liens[indice] = LienTube;
                commandeEnAttente = 1;
                break;

            /* -------------------------------- */
            /* Arrière-plan : &                 */
            /* -------------------------------- */

            case JetonArrierePlan:

                if (!commandeValide(commande) ||
                    i != nombreJetons - 1) {
                    errno = EINVAL;
                    goto erreur;
                }

                uneLigne->arrierePlan = 1;
                arrierePlanTrouve = 1;
                break;
        }

        if (arrierePlanTrouve && i != nombreJetons - 1) {
            errno = EINVAL;
            goto erreur;
        }
    }

    /* Un opérateur ne doit pas terminer la ligne. */
    if (commandeEnAttente) {
        errno = EINVAL;
        goto erreur;
    }

    /* Une ligne contenant uniquement une redirection est invalide. */
    if (uneLigne->nbCommandes > 0 &&
        !commandeValide(
            &uneLigne->commandes[uneLigne->nbCommandes - 1])) {
        errno = EINVAL;
        goto erreur;
    }

    libererJetons(jetons, nombreJetons);
    return 0;

erreur:
    libererJetons(jetons, nombreJetons);
    libererLigne(uneLigne);
    return -1;
}

/**
 * @brief Libère tous les textes d'une ligne.
 */
void libererLigne(Ligne *uneLigne)
{
    if (uneLigne == NULL) {
        return;
    }

    for (int i = 0; i < uneLigne->nbCommandes; i++) {

        Commande *commande = &uneLigne->commandes[i];

        for (int j = 0; j < commande->nbArguments; j++) {
            free(commande->arguments[j]);
            commande->arguments[j] = NULL;
        }

        free(commande->fichierEntree);
        free(commande->fichierSortie);
        free(commande->delimiteur);

        commande->fichierEntree = NULL;
        commande->fichierSortie = NULL;
        commande->delimiteur = NULL;
        commande->nbArguments = 0;
    }

    uneLigne->nbCommandes = 0;
    uneLigne->arrierePlan = 0;
}

/**
 * @brief Affiche une ligne pour faciliter le débogage.
 */
void afficherLigne(const Ligne *uneLigne)
{
    if (uneLigne == NULL) {
        return;
    }

    printf("Nombre de commandes : %d\n",
           uneLigne->nbCommandes);

    for (int i = 0; i < uneLigne->nbCommandes; i++) {

        const Commande *commande = &uneLigne->commandes[i];

        printf("\nCommande %d :\n", i);

        printf("  Arguments : ");

        for (int j = 0; j < commande->nbArguments; j++) {
            printf("[%s] ", commande->arguments[j]);
        }

        printf("\n");

        if (commande->fichierEntree != NULL) {
            printf("  Entrée : %s\n",
                   commande->fichierEntree);
        }

        if (commande->fichierSortie != NULL) {
            printf("  Sortie : %s\n",
                   commande->fichierSortie);

            if (commande->modeSortie == SortieAjoute) {
                printf("  Mode : ajout\n");
            } else {
                printf("  Mode : écrasement\n");
            }
        }

        if (commande->delimiteur != NULL) {
            printf("  Délimiteur heredoc : %s\n",
                   commande->delimiteur);
        }

        if (i < uneLigne->nbCommandes - 1) {
            printf("  Lien suivant : ");

            switch (uneLigne->liens[i]) {
                case LienSequence:
                    printf(";\n");
                    break;

                case LienEt:
                    printf("&&\n");
                    break;

                case LienOu:
                    printf("||\n");
                    break;

                case LienTube:
                    printf("|\n");
                    break;

                case LienAucun:
                    printf("aucun\n");
                    break;
            }
        }
    }

    if (uneLigne->arrierePlan) {
        printf("\nExécution en arrière-plan : oui\n");
    }
}
