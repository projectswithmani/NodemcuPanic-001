#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>

// 🛜 WiFi Credentials
const char* ssid = "YOUR_WIFI_NAME";             // <-- Replace with your WiFi SSID
const char* password = "YOUR_WIFI_PASSWORD";     // <-- Replace with your WiFi Password

// 🤖 Telegram Bot Credentials
const char* botToken = "YOUR_BOT_TOKEN";         // <-- Replace with your Bot Token
String chatID = "YOUR_CHAT_ID";                  // <-- Replace with your Telegram Chat ID

// 🔘 Push Button Configuration
const int buttonPin = D6;                        // <-- Change pin if using another
bool lastButtonState = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);              // Use internal pull-up resistor

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi Connected!");
}

void loop() {
  bool buttonState = digitalRead(buttonPin);

  // Detect falling edge (button press)
  if (buttonState == LOW && lastButtonState == HIGH) {
    Serial.println("🔘 Button Pressed! Sending Telegram Alert...");
    sendTelegramMessage("🚨 Panic Button Pressed!");
    delay(1000); // debounce delay
  }

  lastButtonState = buttonState;
}

void sendTelegramMessage(String message) {
  WiFiClientSecure client;
  client.setInsecure();  // Skip SSL certificate check (okay for testing)

  if (!client.connect("api.telegram.org", 443)) {
    Serial.println("❌ Connection to Telegram failed");
    return;
  }

  // Prepare and send the HTTP GET request
  String url = "/bot" + String(botToken) + "/sendMessage?chat_id=" + chatID + "&text=" + message;
  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: api.telegram.org\r\n" +
               "Connection: close\r\n\r\n");

  // Wait for response
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  Serial.println("✅ Telegram message sent!");
}
