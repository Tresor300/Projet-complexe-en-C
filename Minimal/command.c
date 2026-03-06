#include "command.h"

void commande(FT_HANDLE ftHandle, float puissance_f) {
    DWORD bytesWritten;
    unsigned char buffer;
    int PUIS;

    // ÉTAPE 1 : Sécurité
    // On s'assure que la puissance demandée ne dépasse jamais 100% ou ne descend pas sous 0%
    if (puissance_f > 100.0) {
        puissance_f = 100.0;
    } else if (puissance_f < 0.0) {
        puissance_f = 0.0;
    }

    // ÉTAPE 2 : Calcul mathématique de l'octet (0 à 127)
    // On applique la formule inversée de la page 18
    PUIS = (int)((puissance_f * 127.0) / 100.0);

    // ÉTAPE 3 : Préparation de l'octet
    // On met notre valeur dans l'octet (le bit 7 sera automatiquement à 0 pour le chauffage)
    buffer = (unsigned char)PUIS;

    // ÉTAPE 4 : Envoi dans le câble USB
    // On utilise FT_Write (l'inverse de FT_Read qu'on a utilisé dans releve.c)
    FT_Write(ftHandle, &buffer, 1, &bytesWritten);
}