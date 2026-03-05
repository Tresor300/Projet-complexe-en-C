/*#include <stdio.h>
#include "releve.h"

temp_t releve(FT_Handle ftHandle) {
    temp_t temperatures = {0.0, 0.0};
    unsigned char buffer[6];
    DWORD bytesRead;
    unsigned int sot_ext, sot_int;
    FT_STATUS status;

    // 1. Lecture des 6 octets sur la liaison USB
    // Le protocole envoie 3 octets pour Text puis 3 octets pour Tint [1, 4]
    status = FT_Read(ftHandle, buffer, 6, &bytesRead);

    if (status == FT_OK && bytesRead == 6) {
        // 2. Reconstitution de la température extérieure (SOT_ext)
        // Format : Octet1(0000+bits11-8), Octet2(0001+bits7-4), Octet3(0010+bits3-0) [4]
        sot_ext = ((buffer & 0x0F) << 8) | 
                  ((buffer[7] & 0x0F) << 4) | 
                  (buffer[8] & 0x0F);

        // 3. Reconstitution de la température intérieure (SOT_int)
        // Format : Octet4(1000+bits11-8), Octet5(1001+bits7-4), Octet6(1010+bits3-0) [5]
        sot_int = ((buffer[9] & 0x0F) << 8) | 
                  ((buffer[10] & 0x0F) << 4) | 
                  (buffer[11] & 0x0F);

        // 4. Conversion SOT en degrés Celsius (°C)
        // Formule imposée : Temp = -39,64 + 0,04 x SOT [4]
        temperatures.exterieure = -39.64 + (0.04 * (float)sot_ext);
        temperatures.interieure = -39.64 + (0.04 * (float)sot_int);
    }

    return temperatures;
}*/
#include <stdio.h>
#include "releve.h"

temp_t releve(FT_HANDLE ftHandle) {
    temp_t temperatures = {0.0, 0.0};
    DWORD bytesReceived;
    unsigned char buffer;

    int etat = 0; // Notre étape actuelle dans le puzzle
    int sot_ext = 0;
    int sot_int = 0;

    // On boucle jusqu'à avoir lu les 6 bons octets dans l'ordre parfait
    while (etat < 6) {
        // Lecture d'un seul octet via la bibliothèque FTDI
        FT_Read(ftHandle, &buffer, 1, &bytesReceived);

        if (bytesReceived > 0) {
            // Un octet = 8 bits. 
            // On le coupe en deux : 
            // Les 4 bits de gauche (identifiant) grâce au masque 0xF0
            unsigned char id = buffer & 0xF0; 
            // Les 4 bits de droite (donnée de température) grâce au masque 0x0F
            unsigned char data = buffer & 0x0F;

            // La machine à états basée sur le tableau de la page 4
            switch (etat) {
                case 0:
                    if (id == 0x00) { // Identifiant "0000" : 1er octet Extérieur
                        sot_ext = data << 8; // On décale la donnée tout à gauche
                        etat = 1;
                    }
                    break;
                case 1:
                    if (id == 0x10) { // Identifiant "0001" : 2ème octet Extérieur
                        sot_ext = sot_ext | (data << 4); // On l'ajoute au milieu
                        etat = 2;
                    } else etat = 0; // Erreur de synchronisation, on recommence tout !
                    break;
                case 2:
                    if (id == 0x20) { // Identifiant "0010" : 3ème octet Extérieur
                        sot_ext = sot_ext | data; // On l'ajoute à droite
                        etat = 3;
                    } else etat = 0;
                    break;
                case 3:
                    if (id == 0x80) { // Identifiant "1000" : 1er octet Intérieur
                        sot_int = data << 8;
                        etat = 4;
                    } else etat = 0;
                    break;
                case 4:
                    if (id == 0x90) { // Identifiant "1001" : 2ème octet Intérieur
                        sot_int = sot_int | (data << 4);
                        etat = 5;
                    } else etat = 0;
                    break;
                case 5:
                    if (id == 0xA0) { // Identifiant "1010" : 3ème octet Intérieur
                        sot_int = sot_int | data;
                        etat = 6; // VICTOIRE ! On a les 6 octets.
                    } else etat = 0;
                    break;
            }
        }
    }

    // Conversion de la valeur brute SOT en degrés Celsius
    temperatures.exterieure = -39.64 + 0.04 * (float)sot_ext;
    temperatures.interieure = -39.64 + 0.04 * (float)sot_int;

    return temperatures;
}