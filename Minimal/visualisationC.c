#include <unistd.h>
#include <stdio.h>
#include <math.h>
#include "visualisationC.h"



   void visualisationC(float puissance_f)
   {
      //je verifis qu'il n ya pas de fichier verrou
      if (access(".verrouData", F_OK) == 0) 
      {
        return; // On arrête tout, l'interface Python est occupée
      }
      char temoin_poubelle[10]; // Pour lire la ligne 1 sans la conserver
      float tempInt_sauvegarde = 0.0;
      float tempExt_sauvegarde = 0.0;

      FILE *fichier = fopen("data.txt", "r");
      if (fichier != NULL) 
      {
        fscanf(fichier, "%s", temoin_poubelle);      // Lit la ligne 1
        fscanf(fichier, "%f", &tempInt_sauvegarde);  // Lit la ligne 2 (Tint)
        fscanf(fichier, "%f", &tempExt_sauvegarde);  // Lit la ligne 3 (Text)
        fclose(fichier); // Toujours fermer !
      }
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
   }
   int main()
   {
      float puissance_f = 10.5;
      visualisationC(puissance_f);
      return 0;
   }
