# Connected balneotherapy: water temperature control and smartphone monitoring (Arduino, Bluetooth, App Inventor)

**▶ Web demo:** https://valentin-auger-laboratoire.github.io/portfolio/demos/balneotherapie/
My 2023 program replayed on a simulation fitted to my measurements, next to a corrected version.

![Readings received on the phone](images/10-mesures.png)

## Context
Final-year high-school project in **STI2D, digital systems option** (French technology track, March – April 2023). The need: the manager of a balneotherapy centre wants to **monitor the pool water in real time** and **alert a staff member** when something goes wrong, for the comfort and safety of patients.

The system designed here **regulates the water temperature and sends it to a phone**:
- choice of the probe and of the heating element;
- **heater control** through a relay;
- **wireless transmission of the temperature to a smartphone** (Bluetooth module and App Inventor app).

This repository contains the final Arduino program, screenshots of the app, the diagrams, photos of the setup and **the real measurements** read on the phone.

## Architecture

![Information and power chains](images/01-chaine-information-puissance.png)

![Wiring diagram](images/00-schema-cablage.svg)

The pin mapping and the exact values used in the code are in [`docs/brochage.md`](docs/brochage.md).

## Component choices

| Function | Chosen solution | Alternative considered | Why |
|---|---|---|---|
| Measure the water temperature | **Waterproof DS18B20 probe**: digital 1-Wire, 9 to 12 bits, ±0.5 °C from −10 to +85 °C, range −55 to +125 °C | PT1000 RTD probe (analogue, needs a conditioning circuit) | The DS18B20 connects directly to an Arduino pin and gives °C directly. |
| Heat the water | **24 V, 70 W heating element** switched by a relay | 230 V, 300 W aquarium heater | Low voltage is compatible with a bench Arduino setup. 230 V is dangerous and needlessly powerful for a model. |
| Send to the phone | **Bluetooth serial module** (UART, 9600 baud) | Arduino Ethernet shield | No network cable, and a smartphone receives it directly. |

In my 2023 slides, some labels of this table were wrong: the heating element was called an "NTC100K thermistor sensor", and the Bluetooth module an "aquarium heater". The table above is corrected.

## Planned algorithm

![Flowchart](images/02-algorigramme.png)

The flowchart planned a **hysteresis**: heat below 32 °C and stop above 36 °C.

## The program
[`code/regulation_temperature_bluetooth`](code/regulation_temperature_bluetooth), left as it was in 2023:
1. read the DS18B20 probe (1-Wire bus on D6);
2. send the value over USB and over **Bluetooth**, as text with 2 decimals (`23.06`);
3. **heater relay (D7)**: on if the temperature is less than or equal to 20 °C, off otherwise;
4. wait 10 s.

## The smartphone app (App Inventor)

| Screen | Components | Blocks |
|---|---|---|
| ![App screen](images/03-appli-ecran.png) | ![Components](images/04-appli-composants.png) | ![Blocks](images/05-appli-blocs.png) |

The app lists the Bluetooth devices, connects, shows "Connected" or "Disconnected", and a clock periodically reads the received value.

### App rebuilt in 2026: [`app/BalneoTemperature.aia`](app/BalneoTemperature.aia)
The original App Inventor project was not kept. I therefore rebuilt the app, fixing the errors listed below (point 5). It stays **compatible with the 2023 setup**, since it reads the same `23.06\r\n` message.

| Feature | What changes compared with 2023 |
|---|---|
| Choose the module, connect, disconnect | The displayed state is right: "Connected" in green, "Disconnected" or "Connection failed" in red. |
| Reading | The app reads a **line of text** (`DelimiterByte = 10`, `ReceiveText(-1)`), only if bytes have arrived, then strips the `\r`. |
| Display | The temperature is shown in large type ("23.06 °C"). |
| Alerts | **probe unplugged** (−127 °C received), **water too hot** above 38 °C, **no reading for 30 s**; cold water below 32 °C, hot water above 36 °C. |

To use it, import it into [App Inventor](https://ai2.appinventor.mit.edu) (Projects → Import project (.aia)), then build the APK. The app's labels are in French.

## Test and measurements
For the tests, I read the values with a Bluetooth terminal app (screenshots below). I copied the readings into [`data/mesures_terminal_bluetooth.csv`](data/mesures_terminal_bluetooth.csv): 48 points, in two series.
- **One reading every 10.63 s** (median): the 10 s of the `delay`, plus the DS18B20 conversion.
- **Steps of 0.06 / 0.07 °C**: this is the 12-bit resolution (0.0625 °C), rounded to 2 decimals.
- **Series A**: around 23 °C, then a sudden drop to 18.56 °C, probably when the probe was dipped into cold water (this was not written down).
- **Series B**: below the threshold, so the heater is on. The water warms up slowly, from 18.12 to 18.44 °C in 5 min, i.e. about +0.06 °C/min.
- On the graph at the top of the page, both series are placed on the same time axis, assuming they were recorded on the same day.

| Series A | Series B | Setup |
|---|---|---|
| ![Terminal, series A](images/06-terminal-serie-A.jpg) | ![Terminal, series B](images/07-terminal-serie-B.jpg) | ![Wiring 1](images/08-cablage-1.jpg) ![Wiring 2](images/09-cablage-2.jpg) |

## 2026 review: limitations and what I would do differently
I leave the 2023 code as it is, but here is what I see in it today:

1. **⚠️ Unplugged probe = heater always on.** If the probe is unplugged or faulty, `getTempCByIndex()` returns **−127 °C**. Since −127 ≤ 20, the relay stays closed and **the heater never stops**, with no alert at all. This is the most serious flaw for a system that heats pool water. The code must test `DEVICE_DISCONNECTED_C` (and any out-of-range value), **switch the heater off** and **send an alarm**: when in doubt, do not heat.
2. **The threshold does not match.** The code switches at **20 °C**, the comment mentions 32 °C, and the flowchart planned 32 / 36 °C. Balneotherapy water is rather between 32 and 35 °C. The 20 °C threshold was probably a test setting, at room temperature, but it stayed in the final program.
3. **No hysteresis.** With a single threshold, the relay switches at every small variation around the set point. Only the `delay(10000)` limits how often it switches. Both thresholds from the flowchart are needed: switch on below the low set point, switch off above the high one.
4. **`delay(10000)` blocks everything.** There is only one reading every 10.6 s. The program never reads Bluetooth, so the set point cannot be changed and the heater cannot be stopped from the phone. A non-blocking loop (`millis()`) with command reading would solve both.
5. **No alert, although that was the need.** Neither the Arduino nor the app has an alarm threshold (water too hot, too cold, probe missing). Moreover, the app reads a **2-byte binary integer** (`ReceiveUnsignedBytes` number 2) whereas the Arduino sends **text** (`23.06\r\n`). It therefore could not show the right value, which explains the tests with a Bluetooth terminal. It also shows "Disconnected" when it is connected. It needs `ReceiveText`, a structured message (for example `T=23.06;R=1`) and an alarm on the phone side.
6. **Wiring and code details.** A comment says the probe is on pin 2 (it is on D6), and `pinMode(2, INPUT)` is useless, since `SoftwareSerial` already handles D2. The RX pin of the Bluetooth module must be checked for 5 V tolerance, and a voltage divider added if needed. The DS18B20 probe needs a 4.7 kΩ pull-up resistor.

## What the project taught me
- going from a need ("alert in real time") to information and power chains;
- comparing sensors and actuators against criteria (accuracy, range, voltage, compatibility);
- making a microcontroller and a smartphone communicate (Bluetooth UART, App Inventor);
- and, in hindsight: on a system that heats, **the "failed sensor" case comes first**.

## Repository content
```
code/    final Arduino program (.ino), as of 2023
docs/    brochage.md: pins, exact values in the code, analysis of the app blocks
data/    mesures_terminal_bluetooth.csv: 48 real readings
images/  diagrams, app and terminal screenshots, photos of the setup, graph
```
Arduino libraries required: `OneWire` and `DallasTemperature` (IDE library manager). The 2023 App Inventor project was not kept (only the screenshots remain). `app/` contains the version rebuilt in 2026.
