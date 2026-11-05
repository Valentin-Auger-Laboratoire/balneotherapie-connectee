# Brochage et comportement exact du programme / Pin mapping and exact behaviour

Source : `code/regulation_temperature_bluetooth/regulation_temperature_bluetooth.ino` (avril 2023, non modifié).

## Brochage

| Broche Arduino | Composant | Rôle | Dans le code |
|---|---|---|---|
| D6 | Sonde DS18B20 étanche (fil DATA, bus 1-Wire) | Mesure de la température de l'eau | `#define ONE_WIRE_BUS 6` |
| D7 | Module relais | Commande de la résistance chauffante (HIGH = chauffe) | `#define relais 7` |
| D2 | Module Bluetooth série (sa broche TX) | RX logiciel de l'Arduino (`SoftwareSerial`) | `SoftwareSerial BluetoothSerial(2,3)` |
| D3 | Module Bluetooth série (sa broche RX) | TX logiciel de l'Arduino. ⚠️ Si le module est en 3,3 V, il faut un pont diviseur | idem |
| USB | PC | Moniteur série (copie des mesures) | `Serial.begin(9600)` |
| Contact du relais | Résistance chauffante + alimentation de laboratoire | Circuit de puissance séparé de l'Arduino | — |

La sonde DS18B20 demande une résistance de tirage (4,7 kΩ entre DATA et 5 V), sauf si elle est montée sur un module qui l'intègre déjà.

## Valeurs exactes du code (2023)

| Élément | Valeur |
|---|---|
| Débit série USB | 9600 bauds |
| Débit Bluetooth | 9600 bauds |
| Seuil de chauffe | `temperature <= 20` → relais HIGH, sinon LOW. Le commentaire du code dit 32 °C, l'algorigramme prévoyait 32 / 36 °C |
| Hystérésis | aucune (un seul seuil) |
| Période | `delay(10000)` + durée de la conversion DS18B20. **Mesuré : 10,63 s** (médiane des 48 mesures de `data/`) |
| Résolution | 12 bits = 0,0625 °C (pas observés dans `data/` : 0,06 / 0,07 °C, à cause de l'arrondi à 2 décimales) |
| Format du message Bluetooth | `BluetoothSerial.println(temperature)` : le nombre en texte ASCII, **2 décimales**, terminé par `\r\n`. Exemple : `23.06\r\n` |
| Même message sur l'USB | `Serial.println(temperature)` |
| Sonde débranchée | `getTempCByIndex(0)` renvoie **−127.00** (`DEVICE_DISCONNECTED_C`). Comme −127 ≤ 20, **le relais reste à HIGH : la chauffe ne s'arrête plus** |
| Commande depuis le téléphone | aucune : le programme ne lit jamais `BluetoothSerial` |
| Mise à jour du relais | une fois par cycle (environ 10,6 s). Le relais reste dans son état entre deux cycles |

## Appli App Inventor (d'après les captures des blocs)

| Bloc | Ce qu'il fait | Remarque |
|---|---|---|
| `Sélectionneur_de_liste1.AvantPrise` | Liste les appareils Bluetooth appairés | OK |
| `Sélectionneur_de_liste1.AprèsPrise` | Se connecte à l'appareil choisi, puis affiche « Connecté » en vert ou « Déconnecté » en rouge | Le résultat de `Se connecter` est rangé dans `Codage caractères` au lieu d'être simplement testé |
| `Horloge1.Chronomètre` | Si `Est connecté` et `Disponible` : `Label1 = "Déconnecté"`, `Label3 = RecevoirOctetNonSignéNuméro2` | `Disponible` indique que le Bluetooth du téléphone est activé, pas que des octets sont arrivés. Le texte est inversé (« Déconnecté » alors qu'on est connecté). Lire un entier binaire sur 2 octets ne correspond pas au texte `23.06\r\n` envoyé par l'Arduino : il faudrait tester `OctetsDisponiblesPourRéception > 0`, puis `RecevoirTexte` |

Les essais de `data/` ont été relevés avec une appli de terminal Bluetooth générique, et non avec cette appli.

## Données de test (`data/mesures_terminal_bluetooth.csv`)

Recopiées à la main depuis deux captures du terminal Bluetooth (avril 2023) : colonnes `serie,heure,temperature_c`.
- **Série A** (18 points, 11:44:39 → 11:47:40) : stable vers 23,0 °C, puis chute à 18,56 °C sur la dernière mesure. La sonde a probablement été plongée dans l'eau froide, mais ce n'est pas noté.
- **Série B** (30 points, 11:51:52 → 11:57:01) : de 18,12 à 18,44 °C, soit environ +0,06 °C/min. On est sous le seuil de 20 °C, donc le relais est à HIGH : c'est la phase de chauffe.
- La date exacte et le volume d'eau ne sont pas connus.
