#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

#define BME_SDA 21
#define BME_SCL 22

Adafruit_BME280 bme;

const char* ssid = "Marius's S24";
const char* password = "1234";

String botToken = "7678604698:AAFCUytsTZpV6qmrYOZSqFhMFofRr8PGtCk";
String chatID = "8372310489";

WiFiClientSecure client;
UniversalTelegramBot bot(botToken, client);

unsigned long lastCheck = 0;
const int botDelay = 1000; // 1 secunda verificare mesaje

unsigned long lastAutoSend = 0; 
const unsigned long autoSendInterval = 10000; // 10 secunde

void setup() {
  Serial.begin(115200);

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Conectare la WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println(" conectat!");

  client.setInsecure(); // pentru a nu verifica certificatele HTTPS

  // BME280
  if (!bme.begin(0x76)) {
    Serial.println("Nu a gasit BME280!");
    while (1);
  } else {
    Serial.println("BME280 detectat!");
  }
}

void sendSensorData() {
  float temp = bme.readTemperature();
  float hum = bme.readHumidity();
  float pres = bme.readPressure() / 100.0F;

  Serial.print("Temp: "); Serial.print(temp); Serial.print(" °C, ");
  Serial.print("Umiditate: "); Serial.print(hum); Serial.print(" %, ");
  Serial.print("Presiune: "); Serial.print(pres); Serial.println(" hPa");

  String msg = "📡 *Date de la BME280*\n\n";
  msg += "🌡 Temperatura: " + String(temp, 2) + " °C\n";
  msg += "💧 Umiditate: " + String(hum, 2) + " %\n";
  msg += "🌬 Presiune: " + String(pres, 2) + " hPa\n";

  bot.sendMessage(chatID, msg, "Markdown");
}

void checkTelegramMessages() {
  int newMessages = bot.getUpdates(bot.last_message_received + 1);

  while (newMessages) {
    for (int i = 0; i < newMessages; i++) {
      String text = bot.messages[i].text;

      if (text == "/start") {
        bot.sendMessage(chatID, "Salut! Trimite /sensor ca sa afli valorile.");
      }

      if (text == "/sensor") {
        sendSensorData();
      }
    }

    newMessages = bot.getUpdates(bot.last_message_received + 1);
  }
}

void loop() {
  // Verificare mesaje Telegram
  if (millis() - lastCheck > botDelay) {
    checkTelegramMessages();
    lastCheck = millis();
  }

  // Trimitere automată la fiecare 10 secunde
  if (millis() - lastAutoSend > autoSendInterval) {
    sendSensorData();
    lastAutoSend = millis();
  }
}

