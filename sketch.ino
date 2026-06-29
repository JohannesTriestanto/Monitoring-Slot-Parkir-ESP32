#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>

// =======================
// WiFi & ThingSpeak
// =======================
const char* ssid = "Wokwi-GUEST";
const char* password = "";

String apiKey = "YVEOOF0X1NA828GN";
const char* server = "http://api.thingspeak.com/update";

// =======================
// Pin HC-SR04
// =======================
#define TRIG_PIN 5
#define ECHO_PIN 18

// =======================
// LED
// =======================
#define LED_MERAH 4
#define LED_HIJAU 2

// =======================
// LCD I2C
// =======================
LiquidCrystal_I2C lcd(0x27, 16, 2);

long duration;
float distance;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_MERAH, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);

  // LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  lcd.setCursor(0, 1);
  lcd.print("Connecting...");

  // WiFi
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Connected!");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected");
  delay(2000);
}

void loop() {

  // =======================
  // Baca HC-SR04
  // =======================
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);

  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  int statusSlot;

  // =======================
  // Logika Parkir
  // =======================
  if (distance < 10) {

    statusSlot = 1; // Terisi

    digitalWrite(LED_MERAH, HIGH);
    digitalWrite(LED_HIJAU, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Slot: TERISI");
    lcd.setCursor(0, 1);
    lcd.print("Jarak:");
    lcd.print(distance, 1);
    lcd.print("cm");

  } else {

    statusSlot = 0; // Kosong

    digitalWrite(LED_MERAH, LOW);
    digitalWrite(LED_HIJAU, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Slot: KOSONG");
    lcd.setCursor(0, 1);
    lcd.print("Jarak:");
    lcd.print(distance, 1);
    lcd.print("cm");
  }

  // =======================
  // Kirim ke ThingSpeak
  // =======================
  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;

    String url = String(server) +
                 "?api_key=" + apiKey +
                 "&field1=" + String(statusSlot) +
                 "&field2=" + String(distance);

    http.begin(url);

    int httpCode = http.GET();

    Serial.print("HTTP Response: ");
    Serial.println(httpCode);

    http.end();
  }

  // ThingSpeak minimal sekitar 15 detik
  delay(15000);
}

