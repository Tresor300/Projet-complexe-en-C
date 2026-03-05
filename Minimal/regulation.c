#include <stdio.h>
#include <stdlib.h>
#include "define.h"
#include "regulation.h"

float regulationTest(int regul, float consigne, float* tabT, int nT) {
    
    float cmd = 0.0;
    float erreur = 0.0;
    
    // Initialisation de la mémoire au démarrage de chaque test du VPL
    // Le type prec_t est déjà connu grâce à define.h !
    prec_t memoire = {0, 0.0, 0.0}; 
    
    float kp = 1.1;
    float ki = 0.2;
    float kd = 0.15;

    // A AJUSTER SELON TES NOTES
    float dt = 10.0; 

    for (int i = 0; i < nT; i++) {
        erreur = consigne - tabT[i]; 

        if (regul == 1) { 
            // 1. REGULATION TOUT OU RIEN
            if (tabT[i] < consigne) cmd = 50.0; 
            else cmd = 0.0;  
        } 
        else if (regul == 2) {
            // 2. REGULATION PID
            float P = kp * erreur;
            float I = 0.0;
            float D = 0.0;

            if (memoire.initFlag == 0) {
                // Premier tour : on ne calcule ni I ni D
                memoire.erreur = erreur;
                memoire.integrale = 0.0;
                memoire.initFlag = 1; 
            } else {
                // Tours suivants : Méthode des trapèzes
                
                // A AJUSTER : Division par 2.0 présente ou non selon ton prof
                memoire.integrale += (erreur + memoire.erreur) * dt / 2.0; 
                
                I = ki * memoire.integrale;
                
                // A AJUSTER : Division par dt présente ou non
                D = kd * (erreur - memoire.erreur) / dt; 

                memoire.erreur = erreur;
            }

            cmd = P + I + D;

            // Saturation
            if (cmd > 100.0) cmd = 100.0;
            if (cmd < 0.0) cmd = 0.0;
        }
    }
    return cmd;
}
// La VRAIE fonction de régulation pour ton simulateur
float regulation(int regul, float csgn, float tempInt) {
    // Les gains imposés par le cahier des charges (Page 19)
    float kp = 1.1;
    float ki = 0.2;
    float kd = 0.15;
    float deltaT = 10.0; // Le simulateur avance de 10s à chaque tour
    
    // VARIABLES STATIQUES : Le fameux "carnet de notes" qui ne s'efface pas !
    static float integrale = 0.0; 
    static float erreur_precedente = 0.0;
    static int premier_tour = 1; 
    
    float erreur = csgn - tempInt;
    float cmd = 0.0;

    if (regul == 1) { 
        // Mode 1 : Tout ou Rien (Page 6)
        if (tempInt < csgn) {
            cmd = 50.0;
        } else {
            cmd = 0.0;
        }
    } 
    else if (regul == 2) { 
        // Mode 2 : PID
        float P = kp * erreur;
        float I = 0.0;
        float D = 0.0;

        if (premier_tour == 1) {
            // Page 19 : "les termes D et I du PID ne sont pas pris en compte à la toute première itération"
            premier_tour = 0;
        } else {
            // Calcul de l'intégrale (on accumule l'erreur dans notre mémoire)
            integrale = integrale + erreur * deltaT;
            I = ki * integrale;
            
            // Calcul de la dérivée (la différence avec l'erreur du tour précédent)
            D = kd * (erreur - erreur_precedente) / deltaT;
        }
        
        cmd = P + I + D;
        
        // On sauvegarde l'erreur dans le carnet pour le prochain tour
        erreur_precedente = erreur;
    }

    // Loi de saturation : la puissance doit rester entre 0 et 100% (Page 19)
    if (cmd > 100.0) cmd = 100.0;
    if (cmd < 0.0) cmd = 0.0;

    return cmd;
}