#include <Arduino.h>
#include <DHT.h>

#define DHT_PIN  2
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

const float TEMP_ON  = 30.0;
const float TEMP_OFF = 28.0;

const float HUM_ON   = 80.0;
const float HUM_OFF  = 75.0;

const int LED_TEMP = 9;
const int LED_HUM  = 10;
const int BUZZER   = 8;

bool alertaTemp = false;
bool alertaHum  = false;

void setup() {
  dht.begin();
  pinMode(LED_TEMP, OUTPUT);
  pinMode(LED_HUM, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("Error en sensor");
    delay(2000);
    return;
  }

  // Histéresis temperatura
  if (!alertaTemp && t >= TEMP_ON) alertaTemp = true;
  if (alertaTemp && t <= TEMP_OFF) alertaTemp = false;

  // Histéresis humedad
  if (!alertaHum && h >= HUM_ON) alertaHum = true;
  if (alertaHum && h <= HUM_OFF) alertaHum = false;

  digitalWrite(LED_TEMP, alertaTemp);
  digitalWrite(LED_HUM, alertaHum);
  digitalWrite(BUZZER, alertaTemp || alertaHum);

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print("  Hum: ");
  Serial.println(h);

  delay(2000);
}