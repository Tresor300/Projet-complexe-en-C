/*#include "visualisationT.h"

void visualisationT(temp_t myTemp)
{
   
}*/
//#include <io.h>
#include <unistd.h>
#include <stdio.h>
#include "visualisationT.h"

void visualisationT(temp_t myTemp)
{
    // ÉTAPE 1 : Est-ce que Python est en train de lire ?
    if (access(".verrouData", F_OK) == 0) 
    {
        return; // Oui, je reviendrai plus tard.
    }

    // ÉTAPE 2 : Je verrouille la porte pour empêcher Python d'entrer !
    // On crée un fichier vide nommé .verrouData
    FILE *verrou = fopen(".verrouData", "w");
    if (verrou != NULL) {
        fclose(verrou);
    }

    // On prépare notre sauvegarde
    char temoin_sauvegarde[10] = "false"; 

    // ÉTAPE 3 : La lecture (Sauvegarde de l'existant)
    FILE *fichier = fopen("data.txt", "r");
    if (fichier != NULL) 
    {
        fscanf(fichier, "%s", temoin_sauvegarde);  
        fclose(fichier); 
    }

    // ÉTAPE 4 : L'écriture (Mise à jour des données)
    fichier = fopen("data.txt", "w");
    if (fichier != NULL) 
    {
        fprintf(fichier, "%s\n", temoin_sauvegarde);
        fprintf(fichier, "%.2f\n", myTemp.interieure);
        fprintf(fichier, "%.2f\n", myTemp.exterieure);
        fclose(fichier); 
    }

    // ÉTAPE 5 : J'ai fini ! Je détruis le verrou pour que Python puisse revenir.
    remove(".verrouData");
}