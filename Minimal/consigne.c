#include "consigne.h"
#include <io.h>

float consigne(float thermostatPrec_f)
{

    // On initialise la valeur de retour avec la valeur précédente par défaut
    float thermostat_f = thermostatPrec_f; 
    FILE *fichier = NULL;

    // ÉTAPE 1 : Vérifier la présence du verrou
    // La fonction access renvoie 0 si le fichier existe

    if (access(".verrouConsigne", F_OK) == 0) //on verifi les droits ou  l'existence du fichier
    {
        // Le verrou est présent (l'IHM Python est en train d'écrire).
        // On ne fait rien de plus et on renverra l'ancienne valeur.
        return thermostatPrec_f; 
    }

    // ÉTAPE 2 : Si pas de verrou, on ouvre le fichier contenant la consigne
    fichier = fopen("consigne.txt", "r");

    // On s'assure que le fichier s'est bien ouvert avant de le lire
    if (fichier != NULL) {
        
        // ÉTAPE 3 : On lit le float (%f) et on le stocke à l'adresse de thermostat_f
        fscanf(fichier, "%f", &thermostat_f);
        
        // ÉTAPE 4 : On ferme le fichier
        fclose(fichier);
    }
    
    // On retourne la nouvelle consigne (ou l'ancienne si le fichier était illisible)
    return thermostat_f;


}