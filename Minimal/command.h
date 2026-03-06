#ifndef COMMANDE_H
#define COMMANDE_H

#include <windows.h>
#include "ftd2xx.h"

// Envoie l'ordre de puissance au radiateur via USB
void commande(FT_HANDLE ftHandle, float puissance_f);

#endif