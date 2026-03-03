#include "consigne.h"

float consigne(float thermostatPrec_f)
{
   float thermostat_f = thermostatPrec_f;
   FILE* pf_verrou;
   FILE* pf_consigne;

   // 1. Test de l'existence du verrou pour l'exclusion mutuelle
   pf_verrou = fopen(".verrouConsigne", "r");
   
   if (pf_verrou != NULL) 
   {
      // Le verrou existe, on ne doit pas lire le fichier.
      // On ferme le descripteur du verrou et on retourne la valeur précédente.
      fclose(pf_verrou);
      return thermostatPrec_f; [2]
   }

   // 2. Si pas de verrou, lecture de la nouvelle consigne
   pf_consigne = fopen("consigne.txt", "r");
   
   if (pf_consigne != NULL) 
   {
      // Lecture de la valeur réelle dans le fichier
      fscanf(pf_consigne, "%f", &thermostat_f);
      fclose(pf_consigne);
   }
   else 
   {
      // Si le fichier est introuvable, on garde la valeur précédente par sécurité
      thermostat_f = thermostatPrec_f;
   }

   return thermostat_f;
}