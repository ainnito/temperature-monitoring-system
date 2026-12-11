#include <SoftwareSerial.h>
#include <LiquidCrystal.h>

// ESP8266 RX TX
SoftwareSerial ESP8266(2, 3); // D2 = RX, D3 = TX

// LCD RS, E, D4, D5, D6, D7
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);

// Temperature variables
float voltage = 0;
float degreesC = 0;
float degreesF = 0;

// ThingSpeak WRITE API KEY
String apiKey = "     ";

// WiFi
String ssid = "   ";
String password = "12345678";

void setup() {

  // Serial Monitor
  Serial.begin(115200);

  // ESP8266
  ESP8266.begin(115200);

  // LCD
  lcd.begin(16, 2);
  lcd.clear();

  Serial.println("System Starting");

  // Reset ESP8266
  ESP8266.println("AT+RST");
  delay(3000);

  // WiFi mode
  ESP8266.println("AT+CWMODE=1");
  delay(2000);

  // Connect WiFi
  Serial.println("Connecting WiFi");

  ESP8266.print("AT+CWJAP=\"");
  ESP8266.print(ssid);
  ESP8266.print("\",\"");
  ESP8266.print(password);
  ESP8266.println("\"");

  delay(10000);

  while (ESP8266.available()) {
    Serial.write(ESP8266.read());
  }

  Serial.println("WiFi Connected");
}

void loop() {

  // Read LM35 from A0
  voltage = analogRead(A0) * 0.004882814;

  // Celsius
  degreesC = (voltage - 0.5 ) * 100.0;

  // Fahrenheit
  degreesF = (degreesC * 9.0 / 5.0) + 32.0;

  // LCD Display
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("C:");
  lcd.print(degreesC);

  lcd.setCursor(0, 1);
  lcd.print("F:");
  lcd.print(degreesF);

  // Serial Monitor
  Serial.print("Celsius: ");
  Serial.println(degreesC);

  Serial.print("Fahrenheit: ");
  Serial.println(degreesF);

  // Send to ThingSpeak
  sendToThingSpeak();

  // ThingSpeak delay
  delay(15000);
}

void sendToThingSpeak() {

  Serial.println("Connecting to ThingSpeak");

  // Start TCP connection
  ESP8266.println("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80");

  delay(3000);

  while (ESP8266.available()) {
    Serial.write(ESP8266.read());
  }

  // GET request
  String cmd = "GET /update?api_key=" + apiKey +
               "&field1=" + String(degreesC) +
               "&field2=" + String(degreesF) +
               "HTTP/1.1\r\nHost: api.thingspeak.com\r\nConnection: close\r\n\r\n";

  // Send length
  ESP8266.print("AT+CIPSEND=");
  ESP8266.println(cmd.length() + 2);

  delay(2000);

  while (ESP8266.available()) {
    Serial.write(ESP8266.read());
  }

  // Send data
  ESP8266.print(cmd);

  Serial.println("Data Sent");

  delay(5000);

  // Show response
  while (ESP8266.available()) {
    Serial.write(ESP8266.read());
  }

  // Close connection
  ESP8266.println("AT+CIPCLOSE");

  delay(1000);

  Serial.println("Upload Complete");
}