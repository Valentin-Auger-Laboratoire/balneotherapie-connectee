#include <SoftwareSerial.h>
#include <OneWire.h>
#include <DallasTemperature.h> //Le fil de données est sur la broche 2 
#define ONE_WIRE_BUS 6
#define relais 7

OneWire oneWire(ONE_WIRE_BUS);// Configurez une instance oneWire pour communiquer avec n'importe quel appareil OneWire
DallasTemperature sensors(&oneWire);//Passez notre référence oneWire à la température de Dallas. 
SoftwareSerial BluetoothSerial(2,3);

void setup()
{
  Serial.begin(9600);
  sensors.begin();
  pinMode(relais, OUTPUT);
  pinMode(2,INPUT);
  BluetoothSerial.begin(9600);
}


void loop()
{ 
  float temperature = 0;
  sensors.requestTemperatures(); // Envoyez la commande pour obtenir les températures
  temperature = sensors.getTempCByIndex(0);
  Serial.println(temperature);

  // code principal ici, à exécuter à plusieurs reprises:
  BluetoothSerial.println(temperature);

  if(temperature<= 20){ //Si inferieur ou egal a 32°C
  digitalWrite(relais, HIGH);
}
  else{
  digitalWrite(relais, LOW);
}   
delay(10000);
}
