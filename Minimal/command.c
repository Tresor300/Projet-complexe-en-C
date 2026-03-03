#include <windows.h>
#include "ftd2xx.h"
#include "commande.h"

/**
 * Envoie la commande de puissance à la carte via USB
 * @param puissance_f : Puissance en % (0.0 à 100.0)
 * @param ftHandle : Handle de la connexion USB ouverte
 */
void commande(float puissance_f, FT_Handle ftHandle) {
    unsigned char octet_commande;
    DWORD bytesWritten;
    int puis_i;

    // 1. Conversion de la puissance % en valeur sur 7 bits (0 à 127)
    // Formule issue des specs : puis_i = (puissance_f * 127) / 100
    puis_i = (int)((puissance_f * 127.0) / 100.0);

    // Sécurité : saturation entre 0 et 127
    if (puis_i > 127) puis_i = 127;
    if (puis_i < 0) puis_i = 0;

    // 2. Construction de l'octet selon le format imposé :
    // Bit 7 : 0 (pour le mode chauffage)
    // Bits 6-0 : la valeur PUIS
    octet_commande = (unsigned char)(puis_i & 0x7F); 

    // 3. Envoi de l'octet via le driver FTDI
    // On envoie 1 octet pointé par &octet_commande
    FT_Write(ftHandle, &octet_commande, 1, &bytesWritten);
}