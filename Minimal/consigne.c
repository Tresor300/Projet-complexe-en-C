#include "consigne.h"
#include <unistd.h>
#include <stdio.h>

float consigne(float thermostatPrec_f)
{
    // On initialise la valeur de retour avec la valeur précédente par défaut
    float thermostat_f = thermostatPrec_f; 
    FILE *fichier = NULL;

    // ÉTAPE 1 : Est-ce que Python est en train d'écrire la consigne ?
    if (access(".verrouConsigne", F_OK) == 0) 
    {
        // Le verrou est présent. On renvoie l'ancienne valeur (Page 18)
        return thermostatPrec_f; 
    }

    // ÉTAPE 2 : JE METS MON CADENAS !
    // Je crée le verrou pour empêcher Python d'écrire pendant que je lis
    FILE *verrou = fopen(".verrouConsigne", "w");
    if (verrou != NULL) {
        fclose(verrou);
    }

    // ÉTAPE 3 : On ouvre le fichier contenant la consigne
    fichier = fopen("consigne.txt", "r");

    if (fichier != NULL) {
        // On lit le float (%f) et on le stocke
        fscanf(fichier, "%f", &thermostat_f);
        fclose(fichier);
    }
    
    // ÉTAPE 4 : J'ENLÈVE LE CADENAS !
    // Python peut de nouveau écrire une nouvelle consigne
    remove(".verrouConsigne");

    // On retourne la nouvelle consigne
    return thermostat_f;
}