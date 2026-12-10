# 🌡️ Régulation thermique temps réel en C — carte USB, PID et IHM Python

Programme C qui **pilote un radiateur réel** à partir de deux capteurs de température :
il lit les mesures envoyées par une carte électronique en USB, calcule la puissance de chauffe avec un **correcteur PID**, renvoie la commande à la carte toutes les 10 s, et alimente une **IHM Python** de suivi en temps réel.

Le même code de régulation tourne aussi sur un **simulateur thermique**, ce qui permet de le valider avant de passer sur le matériel.

> Projet du cycle ingénieur — ISEN Nantes · réalisé en binôme (Trésor Fowe Takam & Rahim)

---

## Architecture

```mermaid
flowchart LR
    CARTE["🔌 Carte électronique<br/>capteurs T° int. / ext.<br/>+ radiateur"]

    subgraph C["Programme C — une boucle toutes les 10 s"]
        direction TB
        R["<b>releve.c</b><br/>décodage de la trame USB<br/>(machine à 6 états)"]
        CONS["<b>consigne.c</b><br/>lecture de la consigne"]
        REG["<b>regulation.c</b><br/>PID ou Tout-ou-Rien<br/>+ saturation 0–100 %"]
        CMD["<b>command.c</b><br/>% → octet 0–127"]
        VIS["<b>visualisationT.c / C.c</b><br/>écriture des données"]
    end

    PY["🖥️ <b>IHM Python</b><br/>gestiontemp.py<br/>Tkinter + Matplotlib"]
    SIM["🧪 Simulateur thermique<br/>(mode test, test_sim.c)"]

    CARTE -- "6 octets / mesure<br/>FTDI D2XX · 115 200 bauds" --> R
    R -- "T° int, T° ext (°C)" --> REG
    CONS -- "consigne (°C)" --> REG
    REG -- "puissance (%)" --> CMD
    CMD -- "1 octet" --> CARTE
    R --> VIS
    REG --> VIS
    VIS -- "data.txt<br/>🔒 .verrouData" --> PY
    PY -- "consigne.txt<br/>🔒 .verrouConsigne" --> CONS
    SIM -. "remplace la carte<br/>en simulation" .-> REG
```

**Une itération de la boucle (`main.usb.c`) :**

1. `releve()` lit et décode les températures envoyées par la carte
2. `consigne()` récupère la température cible saisie dans l'IHM
3. `regulation()` calcule la puissance de chauffe (PID)
4. `commande()` envoie l'ordre de chauffe à la carte
5. `visualisationT()` / `visualisationC()` mettent à jour les données affichées
6. attente de 10 s, puis on recommence

La boucle s'arrête quand l'utilisateur règle la consigne à 5 °C : le radiateur est alors **coupé (puissance 0 %)** avant la fermeture du port USB.

---

## Points techniques

### 1. Décodage de la trame USB (`releve.c`)

La carte envoie chaque mesure sur **6 octets**. Les 4 bits de poids fort identifient l'octet, les 4 bits de poids faible portent un morceau de la valeur 12 bits du capteur (SOT).

| Octet | Identifiant (bits 7-4) | Donnée (bits 3-0) |
|:-:|:-:|---|
| 1 | `0000` | T° extérieure — bits 11 à 8 |
| 2 | `0001` | T° extérieure — bits 7 à 4 |
| 3 | `0010` | T° extérieure — bits 3 à 0 |
| 4 | `1000` | T° intérieure — bits 11 à 8 |
| 5 | `1001` | T° intérieure — bits 7 à 4 |
| 6 | `1010` | T° intérieure — bits 3 à 0 |

Une **machine à états** lit les octets un par un, vérifie l'identifiant attendu (masque `0xF0`), reconstitue la valeur par décalages et OU binaires (masque `0x0F`), et **se resynchronise** dès qu'un octet arrive dans le désordre.
Conversion finale : `T(°C) = −39,64 + 0,04 × SOT`.

### 2. Correcteur PID (`regulation.c`)

```
erreur = consigne − T°intérieure
P = Kp · erreur
I = Ki · Σ (erreur · Δt)
D = Kd · (erreur − erreur_précédente) / Δt
puissance = P + I + D, saturée entre 0 et 100 %
```

- Gains du cahier des charges : `Kp = 1,1` · `Ki = 0,2` · `Kd = 0,15` · `Δt = 10 s`
- L'intégrale et l'erreur précédente sont gardées d'un appel à l'autre (variables `static`), ce qui **supprime l'erreur statique**
- I et D sont ignorés à la toute première itération (pas d'historique)
- Un mode **Tout-ou-Rien** (50 % / 0 %) est disponible pour comparaison

### 3. Commande du radiateur (`command.c`)

La puissance (0–100 %) est bornée par sécurité, convertie en octet (`0–127`) puis envoyée à la carte avec `FT_Write`.

### 4. Échange C ↔ Python par fichiers verrouillés

Le programme C et l'IHM partagent deux fichiers texte. Pour éviter qu'un programme lise un fichier pendant que l'autre l'écrit, chaque accès est protégé par un **fichier verrou** (`.verrouData`, `.verrouConsigne`) : si le verrou existe, on ne touche pas au fichier et on réessaie au cycle suivant.

| Fichier | Écrit par | Lu par | Contenu |
|---|---|---|---|
| `data.txt` | C | Python | chauffage actif (`true`/`false`), T° int., T° ext. |
| `consigne.txt` | Python | C | température cible |

---

## Résultat en simulation

Réponse du PID sur le simulateur thermique (extérieur à 10 °C), tracée à partir du fichier `Minimal/trace.txt` produit par le programme :

![Réponse du PID](docs/reponse_pid.png)

- La température intérieure se **stabilise sur la consigne (±0,1 °C) en ~73 min**, sans erreur statique
- On observe un **dépassement d'environ 3,5 °C** et des oscillations au début, principalement liés à l'action intégrale qui continue d'accumuler pendant que la puissance est saturée à 100 % (pas d'anti-windup) — piste d'amélioration ci-dessous

---

## Structure du dépôt

```
Minimal/
├── main.usb.c              # boucle de régulation sur la vraie carte (USB)
├── test_sim.c              # même boucle, branchée sur le simulateur
├── releve.c / .h           # acquisition et décodage de la trame USB
├── regulation.c / .h       # PID + Tout-ou-Rien
├── command.c / .h          # envoi de la commande de chauffe
├── consigne.c / .h         # lecture de la consigne (consigne.txt)
├── visualisationT.c / .h   # écriture des températures (data.txt)
├── visualisationC.c / .h   # écriture de l'état du chauffage (data.txt)
├── define.h                # types partagés (temp_t, prec_t)
├── test_unitaire.c         # tests unitaires des fonctions
├── gestiontemp.py          # IHM de suivi (Tkinter + Matplotlib)
├── ftd2xx.h / ftd2xx.lib   # bibliothèque FTDI D2XX
└── Makefile                # compilation de la version simulation
docs/
└── reponse_pid.png         # courbe de réponse du PID
```

---

## Compiler et lancer

**Prérequis** : GCC sous Windows (MSYS2 / MinGW 64 bits), Python 3 avec `numpy` et `matplotlib` (`pip install numpy matplotlib`).

Toutes les commandes se lancent depuis le dossier `Minimal/` : le programme C et l'IHM doivent tourner dans le **même dossier** pour partager `data.txt` et `consigne.txt`.

**Version simulation** (sans matériel) :
```bash
make
./thermostat_sim
```

**Version carte réelle** (carte branchée en USB) :
```bash
gcc consigne.c visualisationT.c visualisationC.c regulation.c releve.c command.c main.usb.c ftd2xx.lib -o thermostat_usb
./thermostat_usb
```

**IHM** (dans un second terminal) :
```bash
python gestiontemp.py
```

Pour arrêter proprement : régler la consigne à **5 °C** dans l'IHM.

---

## Tests et validation

- **Tests unitaires** (`test_unitaire.c`) : chaque fonction (consigne, visualisation, régulation) est testée séparément avant intégration
- **Validation en simulation** (`test_sim.c`) : la boucle complète est d'abord validée sur le modèle thermique, puis le même `regulation.c` est réutilisé tel quel sur la carte réelle

---

## Pistes d'amélioration

- **Tests de non-régression automatisés** : rejouer la simulation à chaque modification et comparer la courbe obtenue à une trace de référence (`trace.txt`) avec une tolérance, pour détecter tout changement de comportement du PID
- **Anti-windup** sur l'intégrale pour réduire le dépassement initial
- **Script Python de post-traitement** des traces : calcul automatique du dépassement, du temps de réponse et de l'erreur statique
- **Gains PID** passés en paramètres plutôt qu'écrits en dur

---

## Stack

`C` · `GCC / MinGW` · `FTDI D2XX` · `Python` · `Tkinter` · `Matplotlib` · `Make` · `Git`
