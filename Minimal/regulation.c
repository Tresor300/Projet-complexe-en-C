    #include <stdio.h>
	 #include <stdlib.h>
    #include "regulation.h"
	 
	float regulationTest(int regul,float consigne,float* tabT, int nT){
	
	float cmd = 0.0;
    float erreur = 0.0;
    float erreur_precedente = 0.0;
    float somme_erreurs = 0.0;
    
    // Gains imposés pour le PID [1]
    float kp = 1.1;
    float ki = 0.2;
    float kd = 0.15;

    for (int i = 0; i < nT; i++) {
        float t_interieure = tabT[i];
        erreur = consigne - t_interieure; [2]

        if (regul == 1) { 
            // 1. REGULATION TOUT OU RIEN [1, 3]
            if (t_interieure < consigne) {
                cmd = 50.0; // Chauffage à 50% si en dessous de la consigne [3]
            } else {
                cmd = 0.0;  // Chauffage éteint sinon [3]
            }
        } 
        else if (regul == 2) {
            // 2. REGULATION PID [1, 3, 4]
            float P = kp * erreur; [2]
            float I = 0.0;
            float D = 0.0;

            // Au premier appel (i=0), I et D ne sont pas pris en compte [1]
            if (i > 0) {
                somme_erreurs += erreur; [4]
                I = ki * somme_erreurs; [5]
                D = kd * (erreur - erreur_precedente); [5]
            }

            cmd = P + I + D; [4]

            // Loi de saturation linéaire : la commande doit rester entre 0% et 100% [1, 6]
            if (cmd > 100.0) cmd = 100.0;
            if (cmd < 0.0) cmd = 0.0;

            erreur_precedente = erreur;
        }
    }

    return cmd; // Retourne la dernière commande calculée après nT itérations [1]
}
    
  
