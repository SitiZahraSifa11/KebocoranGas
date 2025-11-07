#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

// WiFi credentials
const char* ssid = "Akar dua dari 25";
const char* password = "zahra2004";

// Telegram Bot Info
#define BOT_TOKEN "7825284009:AAGbigIYUUpun6TI6t3_T1tFqsEpCjW-sL8"
#define CHAT_ID "1531331071"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// Pin setup 
const int buzzerPin = 2;         // Buzzer
const int ledRed = 5;            // LED merah (gas terdeteksi)
const int ledGreen = 4;          // LED hijau (WiFi connected)
const int mq2Pin = 34;           // Sensor gas (AO - analog input)

// State control
bool alreadyNotified = false;
bool blinkState = false;
unsigned long lastBlink = 0;
const unsigned long blinkInterval = 300; // 300 ms interval blinking

// Threshold MQ2
const int mq2Threshold = 650;

void setup() {
  Serial.begin(115200);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledRed, OUTPUT);
  pinMode(ledGreen, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledRed, LOW);
  digitalWrite(ledGreen, LOW);

  // WiFi connection
  Serial.println("Menyambungkan ke WiFi...");
  WiFi.begin(ssid, password);

  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 20) {
    delay(500);
    Serial.print(".");
    retries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi Tersambung!");
    digitalWrite(ledGreen, HIGH); // LED hijau nyala

    client.setInsecure(); // Untuk HTTPS tanpa sertifikat
    String pesan = "🚨 SENSOR GAS:\nSensor   : DAPUR LT 1\nStatus   : Terhubung ✅";
    bot.sendMessage(CHAT_ID, pesan, "Markdown");
    alreadyNotified = true;
  } else {
    Serial.println("\n❌ WiFi gagal tersambung.");
    digitalWrite(ledGreen, LOW);
  }
}

void loop() {
  int mq2Value = analogRead(mq2Pin);
  Serial.print("MQ2: ");
  Serial.println(mq2Value);

  bool smokeDetected = (mq2Value >= mq2Threshold);

  if (smokeDetected) {
    // Kirim notifikasi sekali
    if (!alreadyNotified) {
      String notif = "🚨 SENSOR GAS:\nSensor   : DAPUR LT1\nStatus   : Gas terdeteksi! 💨 SEGERA PERIKSA GAS ANDA !";
      bot.sendMessage(CHAT_ID, notif, "Markdown");
      alreadyNotified = true;
    }

    // Blinking LED merah dan buzzer secara bersamaan
    if (millis() - lastBlink >= blinkInterval) {
      blinkState = !blinkState;
      digitalWrite(ledRed, blinkState);
      digitalWrite(buzzerPin, blinkState);
      lastBlink = millis();
    }
  } else {
    // Reset kondisi
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledRed, LOW);
    blinkState = false;
    alreadyNotified = false;
  }

  delay(10);
}