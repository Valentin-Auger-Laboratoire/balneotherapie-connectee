# Pin mapping and exact behaviour of the program

Source: `code/regulation_temperature_bluetooth/regulation_temperature_bluetooth.ino` (April 2023, unchanged).

## Pin mapping

| Arduino pin | Component | Role | In the code |
|---|---|---|---|
| D6 | Waterproof DS18B20 probe (DATA wire, 1-Wire bus) | Measures the water temperature | `#define ONE_WIRE_BUS 6` |
| D7 | Relay module | Switches the heating element (HIGH = heating) | `#define relais 7` |
| D2 | Bluetooth serial module (its TX pin) | Arduino software RX (`SoftwareSerial`) | `SoftwareSerial BluetoothSerial(2,3)` |
| D3 | Bluetooth serial module (its RX pin) | Arduino software TX. ⚠️ If the module is 3.3 V, a voltage divider is needed | same |
| USB | PC | Serial monitor (copy of the readings) | `Serial.begin(9600)` |
| Relay contact | Heating element + lab power supply | Power circuit separate from the Arduino | — |

The DS18B20 probe needs a pull-up resistor (4.7 kΩ between DATA and 5 V), unless it is mounted on a module that already includes one.

## Exact values in the code (2023)

| Item | Value |
|---|---|
| USB serial rate | 9600 baud |
| Bluetooth rate | 9600 baud |
| Heating threshold | `temperature <= 20` → relay HIGH, otherwise LOW. The code comment says 32 °C, the flowchart planned 32 / 36 °C |
| Hysteresis | none (a single threshold) |
| Period | `delay(10000)` + DS18B20 conversion time. **Measured: 10.63 s** (median of the 48 readings in `data/`) |
| Resolution | 12 bits = 0.0625 °C (steps observed in `data/`: 0.06 / 0.07 °C, because of rounding to 2 decimals) |
| Bluetooth message format | `BluetoothSerial.println(temperature)`: the number as ASCII text, **2 decimals**, ending with `\r\n`. Example: `23.06\r\n` |
| Same message over USB | `Serial.println(temperature)` |
| Unplugged probe | `getTempCByIndex(0)` returns **−127.00** (`DEVICE_DISCONNECTED_C`). Since −127 ≤ 20, **the relay stays HIGH: heating never stops** |
| Command from the phone | none: the program never reads `BluetoothSerial` |
| Relay update | once per cycle (about 10.6 s). The relay keeps its state between two cycles |

## App Inventor app (from the screenshots of the blocks)

The block names are those of the French App Inventor interface.

| Block | What it does | Remark |
|---|---|---|
| `Sélectionneur_de_liste1.AvantPrise` (ListPicker1.BeforePicking) | Lists the paired Bluetooth devices | OK |
| `Sélectionneur_de_liste1.AprèsPrise` (ListPicker1.AfterPicking) | Connects to the chosen device, then shows "Connecté" (connected) in green or "Déconnecté" (disconnected) in red | The result of `Connect` is stored in `CharacterEncoding` instead of simply being tested |
| `Horloge1.Chronomètre` (Clock1.Timer) | If `IsConnected` and `Available`: `Label1 = "Déconnecté"`, `Label3 = ReceiveUnsigned2ByteNumber` | `Available` means the phone's Bluetooth is on, not that bytes have arrived. The text is inverted ("Disconnected" while connected). Reading a 2-byte binary integer does not match the `23.06\r\n` text sent by the Arduino: it should test `BytesAvailableToReceive > 0`, then use `ReceiveText` |

The tests in `data/` were recorded with a generic Bluetooth terminal app, not with this app.

## Test data (`data/mesures_terminal_bluetooth.csv`)

Copied by hand from two Bluetooth terminal screenshots (April 2023): columns `serie,heure,temperature_c` (series, time, temperature in °C).
- **Series A** (18 points, 11:44:39 → 11:47:40): stable around 23.0 °C, then a drop to 18.56 °C on the last reading. The probe was probably dipped into cold water, but this was not written down.
- **Series B** (30 points, 11:51:52 → 11:57:01): from 18.12 to 18.44 °C, i.e. about +0.06 °C/min. This is below the 20 °C threshold, so the relay is HIGH: this is the heating phase.
- The exact date and the volume of water are not known.
