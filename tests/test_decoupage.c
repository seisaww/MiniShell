
#include <stdio.h>
#include "decoupage.h"

int main(void)
{
    Jeton jetons[NbMaxJetons];

    //const char *texte = "echo bonjour ; echo salut";
    //const char *texte = "echo \"bonjour tout le monde\"";
    //const char *texte = "echo bonjour && echo salut || echo erreur";
    const char *texte = "cat < entree.txt > sortie.txt";
    int nombre = decouperEnJetons(texte, jetons);

    if (nombre < 0)
    {
        printf("Erreur pendant le decoupage\n");
        return 1;
    }

    printf("Nombre de jetons : %d\n", nombre);

    for (int i = 0; i < nombre; i++)
    {
        printf("Jeton %d : texte='%s', type=%d\n",
               i, jetons[i].texte, jetons[i].type);
    }

    libererJetons(jetons, nombre);

    return 0;
}
