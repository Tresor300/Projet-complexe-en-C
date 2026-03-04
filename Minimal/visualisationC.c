#include <unistd.h>
#include <stdio.h>
#include <math.h>
#include "visualisationC.h"

void visualisationC(float puissance_f)
{
    // ÉTAPE 1 : Est-ce que Python est en train de lire ?
    if (access(".verrouData", F_OK) == 0) 
    {
        return; // On arrête tout, l'interface Python est occupée
    }

    // ÉTAPE 2 : JE METS MON CADENAS !
    // On crée un fichier vide nommé .verrouData pour bloquer Python
    FILE *verrou = fopen(".verrouData", "w");
    if (verrou != NULL) {
        fclose(verrou);
    }

    char temoin_poubelle[10]; // Pour lire la ligne 1 sans la conserver
    float tempInt_sauvegarde = 0.0;
    float tempExt_sauvegarde = 0.0;

    // ÉTAPE 3 : La lecture
    FILE *fichier = fopen("data.txt", "r");
    if (fichier != NULL) 
    {
        fscanf(fichier, "%s", temoin_poubelle);      
        fscanf(fichier, "%f", &tempInt_sauvegarde);  
        fscanf(fichier, "%f", &tempExt_sauvegarde);  
        fclose(fichier); 
    }

    // ÉTAPE 4 : L'écriture
    fichier = fopen("data.txt", "w");
    if (fichier != NULL) {
        
        // On écrit la ligne 1 (le nouveau témoin)
        if (puissance_f > 0.0) {
            fprintf(fichier, "true\n");
        } else {
            fprintf(fichier, "false\n");
        }
        
        // On écrit les lignes 2 et 3 (les températures sauvegardées)
        fprintf(fichier, "%.2f\n", tempInt_sauvegarde);
        fprintf(fichier, "%.2f\n", tempExt_sauvegarde);
        
        fclose(fichier);
    } 

    // ÉTAPE 5 : J'ENLÈVE LE CADENAS !
    // Python a de nouveau le droit de venir lire le fichier
    remove(".verrouData");
}