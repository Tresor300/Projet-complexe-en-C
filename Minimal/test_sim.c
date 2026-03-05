#include <stdio.h>
#include <stdlib.h>
#include "define.h"
#include "consigne.h"
#include "regulation.h"
#include "visualisationT.h"
#include "visualisationC.h"
#include "simulateur.h"

int main() {
    // 1. Initialisation des températures (Text = 10°C, Tint = 20°C par défaut) [4]
    temp_t temperatures;
    temperatures.exterieure = 10.0;
    temperatures.interieure = 20.0;

    // 2. Construction du simulateur à partir des températures initiales [5]
    struct simParam_s* param_ps = simConstruct(temperatures);
    
    float cons_f = 20.0; // Valeur de consigne initiale
    float puiss_f = 0.0; // Puissance de chauffage initiale

    // 3. Boucle principale de simulation
    // Le programme s'arrête si l'utilisateur règle la consigne à 5.0°C [6]
    while (cons_f > 5.0) {
        
        // A. Récupération de la consigne depuis le fichier consigne.txt [7]
        cons_f = consigne(cons_f);

        // B. Calcul de la régulation (mode 2 pour le PID) [8]
        // On utilise nT=1 pour calculer la puissance sur un seul échantillon à chaque tour
        //puiss_f = regulationTest(2, cons_f, &temperatures.interieure, 1);

        
        // On utilise la nouvelle fonction qui possède une mémoire !
        puiss_f = regulation(2, cons_f, temperatures.interieure);

        // C. Mise à jour des données pour l'IHM Python (fichier data.txt) [9, 10]
        visualisationT(temperatures);
        visualisationC(puiss_f);

        // D. Simulation du pas de temps thermique (10 secondes réelles) [3, 11]
        // Cette fonction retourne les nouvelles températures après 10s d'échange
        temperatures = simCalc(puiss_f, param_ps);
    }

    // 4. Procédure de fin de programme [6]
    // Mise en sécurité impérative : on éteint le chauffage avant de quitter
    visualisationC(0.0);
    
    // Libération de la mémoire allouée au simulateur [12]
    simDestruct(param_ps);

    printf("Simulation arrêtée : consigne de 5°C détectée.\n");
    
    return 0;
}