# 🌡️ Thermostat Intelligent - Régulation Thermique via USB

## 📝 Description du projet
Ce projet implémente un système complet de régulation thermique. Il fait le pont entre une carte électronique physique (connectée en USB) et une interface logicielle. 
Le backend, développé en C, gère l'acquisition des données matérielles en temps réel, le traitement algorithmique (Correcteur PID), et l'envoi des commandes de chauffe. Le frontend, en Python, assure la visualisation des données.

Projet réalisé par Trésor et Rahim dans le cadre du cycle ingénieur à l'ISEN Nantes.

## 🛠️ Stack Technique
* **Backend :** Langage C
* **Frontend :** Python
* **Communication Matérielle :** Bibliothèque FTDI (D2XX)
* **Compilation :** GCC (sous environnement Windows / MSYS2)
* **Gestion de version :** Git

## 📂 Architecture des fichiers
* `main.usb.c` : Point d'entrée du programme et configuration du port série (115200 bauds).
* `releve.c` : Lecture des trames USB, machine à états et masquage binaire pour reconstituer la température.
* `regulation.c` : Cerveau du système (Correcteur Proportionnel, Intégral, Dérivé) avec gestion de la mémoire (`static`) pour pallier l'erreur statique.
* `command.c` : Traduction de la puissance de chauffe (0-100%) en octets de commande bruts (0-127).
* `visualisationT.c` / `visualisationC.c` : Mise à jour des fichiers textes locaux.
* `consigne.c` : Lecture de la température cible choisie par l'utilisateur.
* `gestiontemp.py` : Interface graphique de monitoring.
* `ftd2xx.lib` : Bibliothèque statique FTDI pour la communication bas niveau.

## 🚀 Installation et Exécution

### 1. Prérequis
* Un environnement de compilation C pour Windows (ex: MSYS2 MinGW 64-bit).
* Python 3.x installé.
* La carte électronique branchée en USB.
* Les bibliothèques Python suivantes : 
  * *[À COMPLÉTER : Liste ici les bibliothèques nécessaires, ex: `pip install matplotlib`]*

### 2. Compilation du Backend (C)
Ouvrir un terminal Windows dans le dossier du projet et exécuter la commande de compilation native suivante :
```cmd
gcc consigne.c visualisationT.c visualisationC.c regulation.c releve.c command.c main.usb.c ftd2xx.lib -o thermostat_usb