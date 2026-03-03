/*#include "visualisationT.h"

void visualisationT(temp_t myTemp)
{
   
}*/
#include <io.h>
#include <stdio.h>
#include "visualisationT.h"

void visualisationT(temp_t myTemp)
{
    // ÉTAPE 1 : La sécurité (Vérification du verrou)
    // L'instruction access() vérifie si le fichier ".verrouData" existe.
    // S'il est présent (access renvoie 0), on quitte la fonction sans rien modifier.
    if (access(".verrouData", F_OK) == 0) 
    {
        return; 
    }

    // On prépare une "boîte" en mémoire pour sauvegarder le témoin actuel.
    // On met "false" par défaut au cas où le fichier serait vide au tout premier lancement.
    char temoin_sauvegarde[10] = "false"; 

    // ÉTAPE 2 : La lecture (Sauvegarde de l'existant)
    // On ouvre le fichier en mode "r" (lecture)
    FILE *fichier = fopen("data.txt", "r");
    if (fichier != NULL) 
    {
        // On a besoin de ne lire QUE la première ligne (le mot "true" ou "false").
        // On le stocke dans notre variable de sauvegarde.
        fscanf(fichier, "%s", temoin_sauvegarde);  
        
        fclose(fichier); // On n'oublie pas de fermer !
    }

    // ÉTAPE 3 : L'écriture (Mise à jour des données)
    // On rouvre le fichier en mode "w" (écriture), ce qui écrase son ancien contenu.
    fichier = fopen("data.txt", "w");
    if (fichier != NULL) 
    {
        // 1. On réécrit d'abord le témoin qu'on avait sauvegardé à l'étape 2
        fprintf(fichier, "%s\n", temoin_sauvegarde);
        
        // 2. On écrit la NOUVELLE température intérieure
        // myTemp est une structure (temp_t). Pour lire ce qu'il y a à l'intérieur,
        // on utilise un point (.) suivi du nom de la variable (interieure ou exterieure).
        fprintf(fichier, "%.2f\n", myTemp.interieure);
        
        // 3. On écrit la NOUVELLE température extérieure
        fprintf(fichier, "%.2f\n", myTemp.exterieure);
        
        fclose(fichier); // On enregistre définitivement !
    }
}