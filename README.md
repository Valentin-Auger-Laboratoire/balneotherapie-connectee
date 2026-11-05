# Balnéothérapie connectée : régulation de la température de l'eau et suivi sur smartphone (Arduino, Bluetooth, App Inventor)

🇫🇷 [Français](#français) · 🇬🇧 [English](#english)

**▶ Démo web / Web demo :** https://valentin-auger-laboratoire.github.io/portfolio/demos/balneotherapie/
Mon programme de 2023 rejoué sur une simulation calée sur mes mesures, comparé à une version corrigée. / My 2023 program replayed on a simulation fitted to my measurements, next to a corrected version.

![Mesures reçues sur le téléphone](images/10-mesures.png)

---

## Français

### Contexte
Projet de **terminale STI2D, option SIN** (mars – avril 2023). Le besoin : le gérant d'un centre de balnéothérapie veut **surveiller en temps réel l'eau du bassin** et **alerter un agent** en cas d'anomalie, pour le confort et la sécurité des patients.

J'ai réalisé la partie **température** :
- choisir la sonde et l'élément chauffant ;
- **réguler la chauffe** avec un relais ;
- **envoyer la température sans fil vers un smartphone** (module Bluetooth et appli App Inventor).

Ce dépôt contient le programme Arduino final, des captures de l'appli, les schémas, des photos du montage et **les vraies mesures** relevées sur le téléphone.

### Architecture

![Chaîne d'information et de puissance](images/01-chaine-information-puissance.png)

![Schéma de câblage](images/00-schema-cablage.svg)

Le détail des broches et des valeurs exactes du code est dans [`docs/brochage.md`](docs/brochage.md).

### Choix des composants

| Fonction | Solution retenue | Alternative comparée | Pourquoi |
|---|---|---|---|
| Mesurer la température de l'eau | **Sonde DS18B20 étanche** : numérique 1-Wire, 9 à 12 bits, ±0,5 °C de −10 à +85 °C, étendue −55 à +125 °C | Sonde RTD PT1000 (analogique, demande un circuit de conditionnement) | Le DS18B20 se branche directement sur une broche de l'Arduino et donne directement des °C. |
| Chauffer l'eau | **Résistance chauffante 24 V, 70 W** commandée par relais | Chauffe-eau d'aquarium 230 V, 300 W | La basse tension est compatible avec un montage Arduino sur table. Le 230 V est dangereux et inutilement puissant pour la maquette. |
| Transmettre au téléphone | **Module Bluetooth série** (UART, 9600 bauds) | Shield Ethernet Arduino | Pas de câble réseau, et un smartphone le reçoit directement. |

Sur mes diapos de 2023, certaines étiquettes de ce tableau étaient fausses : la résistance chauffante était appelée « capteur à thermistance NTC100K », et le module Bluetooth « chauffe-eau d'aquarium ». Le tableau ci-dessus est corrigé.

### Algorithme prévu

![Algorigramme](images/02-algorigramme.png)

L'algorigramme prévoyait une **hystérésis** : chauffer en dessous de 32 °C et arrêter au-dessus de 36 °C.

### Le programme
[`code/regulation_temperature_bluetooth`](code/regulation_temperature_bluetooth), laissé dans son état de 2023 :
1. lire la sonde DS18B20 (bus 1-Wire sur D6) ;
2. envoyer la valeur sur l'USB et en **Bluetooth**, en texte avec 2 décimales (`23.06`) ;
3. **relais de chauffe (D7)** : allumé si la température est inférieure ou égale à 20 °C, éteint sinon ;
4. attendre 10 s.

### L'appli smartphone (App Inventor)

| Écran | Composants | Blocs |
|---|---|---|
| ![Écran de l'appli](images/03-appli-ecran.png) | ![Composants](images/04-appli-composants.png) | ![Blocs](images/05-appli-blocs.png) |

L'appli liste les appareils Bluetooth, se connecte, affiche « Connecté » ou « Déconnecté », et une horloge lit périodiquement la valeur reçue.

#### Appli recréée en 2026 : [`app/BalneoTemperature.aia`](app/BalneoTemperature.aia)
Le projet App Inventor d'origine n'a pas été conservé. J'ai donc recréé l'appli, en corrigeant les erreurs relevées plus bas (point 5). Elle reste **compatible avec le montage de 2023**, puisqu'elle lit le même message `23.06\r\n`.

| Fonction | Ce qui change par rapport à 2023 |
|---|---|
| Choisir le module, se connecter, se déconnecter | L'état affiché est juste : « Connecté » en vert, « Déconnecté » ou « Échec de la connexion » en rouge. |
| Lecture | L'appli lit une **ligne de texte** (`DelimiterByte = 10`, `RecevoirTexte(-1)`), seulement si des octets sont arrivés, puis retire le `\r`. |
| Affichage | La température s'affiche en grand (« 23.06 °C »). |
| Alertes | **sonde débranchée** (−127 °C reçu), **eau trop chaude** au-dessus de 38 °C, **plus de mesure depuis 30 s** ; eau froide sous 32 °C, eau chaude au-dessus de 36 °C. |

Pour l'utiliser, il faut l'importer dans [App Inventor](https://ai2.appinventor.mit.edu) (Projets → Importer un projet .aia), puis générer l'APK. ⚠️ Je l'ai écrite sans pouvoir la tester sur un téléphone relié au montage.

### Test et mesures
Pour les essais, j'ai lu les valeurs avec une appli de terminal Bluetooth (captures ci-dessous). J'ai recopié les mesures dans [`data/mesures_terminal_bluetooth.csv`](data/mesures_terminal_bluetooth.csv) : 48 points, en deux séries.
- **Une mesure toutes les 10,63 s** (médiane) : les 10 s du `delay`, plus la conversion du DS18B20.
- **Pas de 0,06 / 0,07 °C** : c'est la résolution de 12 bits (0,0625 °C), arrondie à 2 décimales.
- **Série A** : autour de 23 °C, puis une chute brutale à 18,56 °C, probablement quand la sonde a été plongée dans l'eau froide (ce n'était pas noté).
- **Série B** : on est sous le seuil, donc la chauffe est allumée. L'eau remonte lentement, de 18,12 à 18,44 °C en 5 min, soit environ +0,06 °C/min.
- Sur le graphique en haut de page, les deux séries sont placées sur le même axe de temps, en supposant qu'elles ont été relevées le même jour.

| Série A | Série B | Montage |
|---|---|---|
| ![Terminal, série A](images/06-terminal-serie-A.jpg) | ![Terminal, série B](images/07-terminal-serie-B.jpg) | ![Câblage 1](images/08-cablage-1.jpg) ![Câblage 2](images/09-cablage-2.jpg) |

### Relecture en 2026 : limites et ce que je ferais autrement
Je laisse le code de 2023 tel quel, mais voici ce que j'y vois aujourd'hui :

1. **⚠️ Sonde débranchée = chauffe permanente.** Si la sonde est débranchée ou en défaut, `getTempCByIndex()` renvoie **−127 °C**. Comme −127 ≤ 20, le relais reste fermé et **la résistance chauffe sans fin**, sans aucune alerte. C'est le défaut le plus grave pour un système qui chauffe l'eau d'un bassin. Il faut tester `DEVICE_DISCONNECTED_C` (et toute valeur hors plage), **couper la chauffe** et **envoyer une alarme** : en cas de doute, on ne chauffe pas.
2. **Le seuil ne correspond pas.** Le code coupe à **20 °C**, le commentaire parle de 32 °C, et l'algorigramme prévoyait 32 / 36 °C. Une eau de balnéothérapie est plutôt entre 32 et 35 °C. Le seuil de 20 °C était sans doute un réglage de test, à la température de la salle, mais il est resté dans le programme final.
3. **Pas d'hystérésis.** Avec un seul seuil, le relais commute à chaque petite variation autour de la consigne. Seul le `delay(10000)` limite la fréquence de commutation. Il faut les deux seuils de l'algorigramme : allumer sous la consigne basse, éteindre au-dessus de la consigne haute.
4. **`delay(10000)` bloque tout.** On n'a qu'une mesure toutes les 10,6 s. Le programme ne lit jamais le Bluetooth, donc impossible de changer la consigne ou d'arrêter la chauffe depuis le téléphone. Une boucle non bloquante (`millis()`) avec une lecture des commandes réglerait les deux.
5. **Pas d'alerte, alors que c'était le besoin.** Ni l'Arduino ni l'appli n'ont de seuil d'alarme (eau trop chaude, trop froide, sonde absente). De plus, l'appli lit un **entier binaire sur 2 octets** (`RecevoirOctetNonSignéNuméro2`), alors que l'Arduino envoie du **texte** (`23.06\r\n`). Elle ne pouvait donc pas afficher la bonne valeur, ce qui explique les essais avec un terminal Bluetooth. Elle affiche aussi « Déconnecté » quand elle est connectée. Il faut `RecevoirTexte`, un message structuré (par exemple `T=23.06;R=1`) et une alarme côté téléphone.
6. **Détails de câblage et de code.** Un commentaire dit que la sonde est sur la broche 2 (elle est sur D6), et `pinMode(2, INPUT)` est inutile, puisque `SoftwareSerial` gère déjà D2. Il faut vérifier que la broche RX du module Bluetooth accepte le 5 V de l'Arduino, et sinon ajouter un pont diviseur. La sonde DS18B20 a besoin d'une résistance de tirage de 4,7 kΩ.

### Ce que le projet m'a appris
- passer d'un besoin (« alerter en temps réel ») à une chaîne d'information et de puissance ;
- comparer des capteurs et des actionneurs selon des critères (précision, étendue, tension, compatibilité) ;
- faire communiquer un microcontrôleur et un smartphone (UART Bluetooth, App Inventor) ;
- et, avec le recul : sur un système qui chauffe, **le cas « capteur en panne » se traite en premier**.

### Contenu du dépôt
```
code/    programme Arduino final (.ino), état de 2023
docs/    brochage.md : broches, valeurs exactes du code, analyse des blocs de l'appli
data/    mesures_terminal_bluetooth.csv : 48 mesures réelles
images/  schémas, captures de l'appli et du terminal, photos du montage, graphique
```
Bibliothèques Arduino nécessaires : `OneWire` et `DallasTemperature` (gestionnaire de bibliothèques de l'IDE). Le projet App Inventor de 2023 n'a pas été conservé (seules les captures restent). `app/` contient la version recréée en 2026.

---

## English

### Context
Final-year project in **STI2D, digital systems option** (French technology high-school track, March – April 2023). The need: a balneotherapy centre manager wants to **monitor the pool water in real time** and **alert staff** when something goes wrong.

I built the **temperature** part: choosing the probe and heater, **controlling the heater** through a relay, and **sending the temperature wirelessly to a smartphone** (Bluetooth serial module + App Inventor app). This repository contains the final Arduino program, app screenshots, diagrams, photos of the setup and **the real measurements** received on the phone.

### Component choices
- **Water temperature:** waterproof **DS18B20** (digital 1-Wire, 9 to 12 bits, ±0.5 °C), rather than a PT1000 RTD that needs signal conditioning.
- **Heating:** **24 V, 70 W heating element** switched by a relay, rather than a 230 V, 300 W aquarium heater (dangerous and oversized for a bench model).
- **Link to the phone:** **Bluetooth serial module** (UART, 9600 baud), rather than an Ethernet shield.

Some labels in my 2023 slides were wrong (the heater was called an "NTC thermistor", the Bluetooth module an "aquarium heater"). They are fixed here.

### The program
DS18B20 on D6, relay on D7, Bluetooth on D2/D3 (`SoftwareSerial`). The program reads the temperature, sends it as text with 2 decimals (`23.06\r\n`), sets the relay HIGH if T ≤ 20 °C, then waits 10 s. The flowchart had planned a 32 / 36 °C hysteresis. Exact values are in [`docs/brochage.md`](docs/brochage.md).

### Test data
48 real readings, copied from Bluetooth terminal screenshots into [`data/mesures_terminal_bluetooth.csv`](data/mesures_terminal_bluetooth.csv):
- one reading every **10.63 s** (median);
- steps of **0.0625 °C** (12-bit resolution);
- with the heater on, the water warms up slowly, by about **+0.06 °C/min**.

### 2026 review: limitations and what I would do differently
1. **⚠️ Unplugged probe = heater stuck on.** A disconnected DS18B20 reads **−127 °C**. Since −127 ≤ 20, the relay stays on and the heater never stops, with no alert. The fix is to check `DEVICE_DISCONNECTED_C` and out-of-range values, switch the heater **off** and raise an alarm (fail safe).
2. **Mismatched set point.** The code switches at **20 °C**, the comment says 32 °C and the flowchart says 32 / 36 °C. Balneotherapy water is about 32 to 35 °C.
3. **No hysteresis.** A single threshold makes the relay chatter around the set point.
4. **`delay(10000)` blocks everything.** There is only one reading every 10.6 s, and Bluetooth is never read, so the phone cannot change the set point or stop the heater.
5. **No alert, although that was the need.** In addition, the app reads a **2-byte binary integer** while the Arduino sends **text**, so it could not show the right value (hence the tests with a generic terminal app). It also shows "Disconnected" while connected.

**App rebuilt in 2026:** the original App Inventor project was lost, so [`app/BalneoTemperature.aia`](app/BalneoTemperature.aia) is a rebuilt version. It stays compatible with the 2023 hardware, reads text lines, shows the right connection state, and raises alerts for an unplugged probe, water that is too hot, and no data for 30 s. To use it, import it into App Inventor and build the APK. It has not been tested on a phone connected to the hardware.
6. **Details:** a wrong pin comment, a useless `pinMode(2, INPUT)`, the Bluetooth module's RX voltage level to check, and the 4.7 kΩ pull-up needed by the DS18B20.

### What I learned
Turning a need into information and power chains, comparing sensors and actuators against criteria, linking a microcontroller to a smartphone, and, in hindsight: on anything that heats, **handle the failed-sensor case first**.
