#include <stdio.h>
#include "consigne.h"
#include "define.h"
#include "visualisationT.h"
#include "visualisationC.h"
#include "regulation.h"

int main() 
{
    //test de la fonction consigne
    printf("--- TEST DE LA FONCTION CONSIGNE ---\n");
    
    // On imagine que l'ancienne valeur du thermostat était 20.0
    float valeur_precedente = 20.0; 
    
    // On appelle TA fonction pour voir ce qu'elle arrive à lire
    float nouvelle_valeur = consigne(valeur_precedente);
    
    // On affiche le résultat à l'écran
    printf("La valeur lue par la fonction est : %f\n", nouvelle_valeur);
    
    printf("--- FIN DU TEST ---\n");
    
    //test de la fonction visualisationT
    
    /*
    printf("--- TEST DE LA FONCTION VISUALISATION_T ---\n");
    
    // 1. On prépare la "boîte" avec nos nouvelles températures de test
    temp_t mes_nouvelles_temperatures;
    mes_nouvelles_temperatures.interieure = 22.50;
    mes_nouvelles_temperatures.exterieure = 10.50;
    
    printf("Appel de la fonction pour ecrire Tint=22.50 et Text=10.50...\n");
    
    // 2. On exécute TA fonction
    visualisationT(mes_nouvelles_temperatures);
    
    printf("--- FIN DU TEST ---\n");
    printf("-> Ouvre maintenant ton fichier data.txt pour verifier le resultat !\n");
    */

    //test de la fonction VisualisationC.c
    /*
    printf("--- TEST DE LA FONCTION VISUALISATION_C ---\n");
    
    // On simule le fait que le régulateur a décidé d'allumer le chauffage à 50%
    float puissance_test = 50.0; 
    
    printf("Appel de la fonction avec une puissance de %.2f...\n", puissance_test);
    
    // On exécute TA fonction
    visualisationC(puissance_test);
    
    printf("--- FIN DU TEST ---\n");
    printf("-> Ouvre ton fichier data.txt pour verifier le resultat !\n");
    */
    /*
    printf("--- TEST DE LA FONCTION REGULATION ---\n");
    
    float consigne_test = 19.0;
    
    // On simule un tableau avec 3 relevés de température dans le temps
    float tableau_temperatures[3] = {10.0, 12.0, 14.0}; 
    int nombre_de_releves = 3;
    
    // 1. Test du Tout ou Rien (regul = 1)
    int x;
    printf("entrez la re")
    float puissance_tor = regulationTest(1, consigne_test, tableau_temperatures, nombre_de_releves);
    printf("Resultat TOUT OU RIEN final : %.2f %%\n", puissance_tor);
    
    // 2. Test du PID (regul = 2)
    float puissance_pid = regulationTest(2, consigne_test, tableau_temperatures, nombre_de_releves);
    printf("Resultat PID final : %.2f %%\n", puissance_pid);
    
    printf("--- FIN DU TEST ---\n");   */
    return 0;
}