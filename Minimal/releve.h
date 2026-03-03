#ifndef RELEVE_H
#define RELEVE_H

#include <windows.h>
#include "ftd2xx.h"
#include "define.h"

/**
 * Lit les températures intérieure et extérieure depuis la carte via USB.
 * 
 * @param ftHandle : Handle de la connexion USB ouverte.
 * @return Une structure temp_t contenant les températures converties en °C.
 */
temp_t releve(FT_Handle ftHandle);

#endif