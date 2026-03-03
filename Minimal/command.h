#ifndef COMMANDE_H
#define COMMANDE_H

#include <windows.h>
#include "ftd2xx.h"

/**
 * Envoie la puissance de chauffage à la carte via la liaison USB.
 * 
 * @param puissance_f : Puissance de chauffage en % (comprise entre 0.0 et 100.0). [2]
 * @param ftHandle : Identifiant de la connexion USB (handle) fourni par le driver FTDI. [1]
 */
void commande(float puissance_f, FT_Handle ftHandle);

#endif