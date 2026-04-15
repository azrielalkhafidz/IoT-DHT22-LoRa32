//------- Nama Program : Sensor DHT22 -------
//------- Author : Azriel Al Khafidz ------
//------- Versi : 2.3.8  ------
//------- Ownership : Pribadi ------
//------- Deskripsi : Memonitoring Sensor DHT + LED flip-flop sebagai keluaran High/Low + data dikirim ke thingspeak ------
//------- Depedency : Wifi, DHT ------

// ----------------- Library ------------
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// ===== WiFi =====
const char* ssid = "mikro3";
const char* password = "mikro12345";

// ===== ThingSpeak =====
String apiKey = "SF5AY7KMU6FICPVP";

// ===== DHT =====
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ===== LED =====
const int ledMerah = 26;
const int ledBiru  = 27;

// ===== Timer =====
unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);

  pinMode(ledMerah, OUTPUT);
  pinMode(ledBiru, OUTPUT);

  dht.begin();

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void loop() {

  float suhu = random(25,40); //dht.readTemperature();
  float kelembapan = random(30,70); //dht.readHumidity();

  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Gagal membaca DHT!");
    delay(2000);
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" | Kelembapan: ");
  Serial.println(kelembapan);

  // ===== LOGIKA LED =====
  int statusLED = 0;

  if (suhu > 25 && kelembapan > 25) {
    digitalWrite(ledMerah, HIGH);
    digitalWrite(ledBiru, LOW);
    statusLED = 1;
  } else {
    digitalWrite(ledMerah, LOW);
    digitalWrite(ledBiru, HIGH);
    statusLED = 0;
  }

  // ===== Kirim ke ThingSpeak tiap 15 detik =====
  if (millis() - lastSend > 15000) {

    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;

      String url = "http://api.thingspeak.com/update?api_key=" + apiKey +
                   "&field1=" + String(suhu) +
                   "&field2=" + String(kelembapan) +
                   "&field3=" + String(statusLED);

      http.begin(url);
      int httpCode = http.GET();

      Serial.println("=== KIRIM DATA ===");
      Serial.print("HTTP Code: ");
      Serial.println(httpCode);

      http.end();
    }

    lastSend = millis();
  }

  delay(2000); // delay baca sensor
}