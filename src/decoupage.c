
/**
 * @file decoupage.c
 * @brief Automate à états : texte -> jetons.
 * @author Personne A
 */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "decoupage.h"

/**
 * @brief Ajoute un jeton dans le tableau.
 * @param desJetons Tableau de jetons.
 * @param unNombre Nombre de jetons déjà présents.
 * @param unType Type du jeton.
 * @param unTexte Texte du jeton.
 * @param uneLongueur Longueur du texte.
 * @return 0 si OK, -1 si erreur.
 */
static int ajouterJeton(Jeton desJetons[],
                        int *unNombre,
                        TypeJeton unType,
                        const char *unTexte,
                        size_t uneLongueur)
{
    if (*unNombre >= NbMaxJetons) {
        errno = E2BIG;
        return -1;
    }

    char *texte = malloc(uneLongueur + 1);

    if (texte == NULL) {
        return -1;
    }

    memcpy(texte, unTexte, uneLongueur);
    texte[uneLongueur] = '\0';

    desJetons[*unNombre].type = unType;
    desJetons[*unNombre].texte = texte;

    (*unNombre)++;
    return 0;
}

/**
 * @brief Découpe une ligne en jetons grâce à l'automate.
 * @param unTexte Ligne à découper.
 * @param desJetons Tableau à remplir.
 * @return Nombre de jetons, ou -1 en cas d'erreur.
 */
int decouperEnJetons(const char *unTexte,
                     Jeton desJetons[NbMaxJetons])
{
    if (unTexte == NULL || desJetons == NULL) {
        errno = EINVAL;
        return -1;
    }

    size_t longueur = strlen(unTexte);
    char *tampon = malloc(longueur + 1);

    if (tampon == NULL) {
        return -1;
    }

    int nombre = 0;
    size_t position = 0;
    Etat etat = EtatEntreMots;
    char guillemet = '\0';
    int motCommence = 0;

    for (size_t i = 0; i <= longueur; i++) {

        char caractere = unTexte[i];

        /* Gestion des guillemets */
        if (guillemet != '\0') {

            if (caractere == '\0') {
                errno = EINVAL;
                goto erreur;
            }

            if (caractere == guillemet) {
                guillemet = '\0';
            } else {
                tampon[position++] = caractere;
            }

            etat = EtatDansMot;
            continue;
        }

        /* Début ou fin des guillemets */
        if (caractere == '"' || caractere == '\'') {
            guillemet = caractere;
            motCommence = 1;
            etat = EtatDansMot;
            continue;
        }

        /* État : entre les mots */
        if (etat == EtatEntreMots) {

            if (caractere == '\0') {
                break;
            }

            if (isspace((unsigned char)caractere)) {
                continue;
            }

            etat = EtatDansMot;
        }

        /* Fin d'un mot ou fin de ligne */
        if (caractere == '\0' ||
            isspace((unsigned char)caractere)) {

            if (motCommence) {
                if (ajouterJeton(desJetons, &nombre,
                                 JetonMot, tampon, position) == -1) {
                    goto erreur;
                }

                position = 0;
                motCommence = 0;
            }

            etat = EtatEntreMots;

            if (caractere == '\0') {
                break;
            }

            continue;
        }

        /* Reconnaissance des opérateurs */
        TypeJeton type;
        int longueurOperateur = 1;
        int estOperateur = 1;

        switch (caractere) {

            case ';':
                type = JetonSequence;
                break;

            case '&':
                if (unTexte[i + 1] == '&') {
                    type = JetonEt;
                    longueurOperateur = 2;
                } else {
                    type = JetonArrierePlan;
                }
                break;

            case '|':
                if (unTexte[i + 1] == '|') {
                    type = JetonOu;
                    longueurOperateur = 2;
                } else {
                    type = JetonTube;
                }
                break;

            case '<':
                if (unTexte[i + 1] == '<') {
                    type = JetonHeredoc;
                    longueurOperateur = 2;
                } else {
                    type = JetonEntree;
                }
                break;

            case '>':
                if (unTexte[i + 1] == '>') {
                    type = JetonAjout;
                    longueurOperateur = 2;
                } else {
                    type = JetonSortie;
                }
                break;

            default:
                estOperateur = 0;
                break;
        }

        if (estOperateur) {

            /* Terminer le mot précédent */
            if (motCommence) {
                if (ajouterJeton(desJetons, &nombre,
                                 JetonMot, tampon, position) == -1) {
                    goto erreur;
                }

                position = 0;
                motCommence = 0;
            }

            etat = EtatOperateur;

            if (ajouterJeton(desJetons, &nombre,
                             type, unTexte + i,
                             (size_t)longueurOperateur) == -1) {
                goto erreur;
            }

            i += (size_t)longueurOperateur - 1;

            etat = EtatEntreMots;
            continue;
        }

        /* État : construction d'un mot */
        tampon[position++] = caractere;
        motCommence = 1;
        etat = EtatDansMot;
    }

    /* Ajouter le dernier mot si nécessaire */
    if (motCommence) {
        if (ajouterJeton(desJetons, &nombre,
                         JetonMot, tampon, position) == -1) {
            goto erreur;
        }
    }

    free(tampon);
    return nombre;

erreur:
    free(tampon);
    libererJetons(desJetons, nombre);
    return -1;
}

/**
 * @brief Libère les textes des jetons.
 * @param desJetons Tableau de jetons.
 * @param unNombreDeJetons Nombre de jetons.
 */
void libererJetons(Jeton desJetons[], int unNombreDeJetons)
{
    for (int i = 0; i < unNombreDeJetons; i++) {
        free(desJetons[i].texte);
        desJetons[i].texte = NULL;
    }
}
