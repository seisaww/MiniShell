#include <stdio.h>
#include "analyse.h"

int main(void)
{
    Ligne ligne;

    //if (analyserLigne("echo bonjour ; ls -l", &ligne) == -1) {
    //if (analyserLigne("echo bonjour && ls -l", &ligne) == -1) {
    //if (analyserLigne("echo bonjour || ls -l", &ligne) == -1) {
    //if (analyserLigne("ls -l | grep txt", &ligne) == -1) {
    //if (analyserLigne("echo bonjour > resultat.txt", &ligne) == -1) {
    //if (analyserLigne("echo bonjour >> resultat.txt", &ligne) == -1) {
    //if (analyserLigne("cat < entree.txt", &ligne) == -1) {

    //if (analyserLigne("sleep 10 &", &ligne) == -1) {
    //perror("Erreur analyse");
      //  return 1;
    //}

    if (analyserLigne("echo bonjour |", &ligne) == -1) {
        printf("Erreur de syntaxe detectee !\n");
        return 0;
    }

    afficherLigne(&ligne);
    libererLigne(&ligne);

    return 0;
}