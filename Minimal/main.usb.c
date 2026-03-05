#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "ftd2xx.h"
#include "define.h"
#include "consigne.h"
#include "regulation.h"
#include "visualisationT.h"
#include "visualisationC.h"
#include "releve.h"
#include "command.h"

int main() {
    FT_HANDLE ftHandle;
    FT_STATUS ftStatus;

    // 1. OUVERTURE DE LA CONNEXION USB
    // On ouvre le premier périphérique FTDI trouvé (index 0) [cite: 9745, 9756]
    ftStatus = FT_Open(0, &ftHandle);
    if (ftStatus != FT_OK) {
        printf("Erreur critique : Impossible de detecter ou d'ouvrir la carte USB.\n");
        printf("Verifiez que la carte est bien branchee et allumee.\n");
        return 1; // On arrête tout
    }

    // 2. CONFIGURATION DE LA COMMUNICATION
    // Vitesse de 115200 bauds [cite: 10059]
    FT_SetBaudRate(ftHandle, 115200); 
    // Format des données : 8 bits, 1 bit de stop, pas de parité [cite: 10124]
    FT_SetDataCharacteristics(ftHandle, FT_BITS_8, FT_STOP_BITS_1, FT_PARITY_NONE);
    // Timeout de sécurité : 5s en lecture, 1s en écriture [cite: 10168]
    FT_SetTimeouts(ftHandle, 5000, 1000);

    printf("Connexion USB etablie avec succes !\n");

    float cons_f = 20.0; 
    float puiss_f = 0.0; 
    temp_t temperatures;

    // 3. BOUCLE DE RÉGULATION EN TEMPS RÉEL
    while (cons_f > 5.0) {
        
        // A. Écouter la carte (Les "oreilles")
        temperatures = releve(ftHandle);

        // B. Lire la consigne depuis Python
        cons_f = consigne(cons_f);

        // C. Réfléchir (Le cerveau PID avec la vraie fonction)
        puiss_f = regulation(2, cons_f, temperatures.interieure);

        // D. Envoyer l'ordre de chauffe à la carte (La "bouche")
        commande(ftHandle, puiss_f);

        // E. Mettre à jour l'interface Python
        visualisationT(temperatures);
        visualisationC(puiss_f);

        // F. Attendre 10 secondes réelles avant le prochain cycle
        Sleep(10000); 
    }

    // 4. PROCÉDURE DE SÉCURITÉ ET FIN
    printf("Arret du systeme...\n");
    commande(ftHandle, 0.0);    // On éteint le vrai radiateur
    visualisationC(0.0);        // On met à jour Python
    
    // Fermeture propre du port USB [cite: 9898]
    FT_Close(ftHandle);

    printf("Fin du programme.\n");
    return 0;
}