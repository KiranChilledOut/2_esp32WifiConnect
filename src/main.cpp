#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>

WiFiClient client;
#define WIFI_SSID "kautomateFriends"
#define WIFI_PASSWORD "Sunilpro@11"

void setup()
{

  Serial.begin(921600); // Changed from 921600 to 9600 for PlatformIO compatibility
  pinMode(LED_BUILTIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting to WiFi...");
}

bool isConnected = false;

void loop()
{
  if (WiFi.status() == WL_CONNECTED && !isConnected)
  {
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.println("Connected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    isConnected = true;
  }

  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println(".");
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(1000);
    isConnected = false;
  }

  if (client.connect("official-joke-api.appspot.com", 80))
  {
    Serial.println("Connected to Joke API");

    // Send HTTP GET request
    client.println("GET /random_joke HTTP/1.1");
    client.println("Host: official-joke-api.appspot.com");
    client.println("Connection: close");
    client.println();

    // Wait a bit for response
    delay(500);

    while (client.available())
    {
      String line = client.readStringUntil('\n');
      Serial.println(line);
    }
    Serial.println("=====");

    // Close connection
    client.stop();
    Serial.println("Connection closed");
  }
  else
  {
    Serial.println("Failed to connect to Joke API");
  }
  delay(10000); // Fetch a joke every 10 seconds
}
