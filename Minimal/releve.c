#include <stdio.h>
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
}