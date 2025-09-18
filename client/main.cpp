#include <Arduino.h>
#include <Adafruit_BME280.h>
#include <Adafruit_LiquidCrystal.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiUdp.h>
#include <coap-simple.h>
#define LCD_RS 2
#define LCD_ENABLE 1
#define LCD_D4 39
#define LCD_D5 40
#define LCD_D6 41
#define LCD_D7 42
#define CoAPport 5683
#define CoAPpath "parameters"
IPAddress coapExtSeviceIP(192,168,91,14);
static Adafruit_LiquidCrystal lcd(LCD_RS, LCD_ENABLE, LCD_D4, LCD_D5,
LCD_D6, LCD_D7);
static float temperature;
static float pressure;
static float humidity;
const char* ssid = "internal.IOT.NextGen";
const char* pass = "IoTlab32768";
IPAddress localIP;
WiFiUDP udp; //UDP Communication class
Coap coap(udp); //CoAP Communication class


void callback_response(CoapPacket &packet, IPAddress ip, int port); 


void callback_response(CoapPacket &packet, IPAddress ip, int port) {
  char p[packet.payloadlen + 1];
  memcpy(p, packet.payload, packet.payloadlen);
  p[packet.payloadlen] = '\0'; 

 
  char* line1 = strtok(p, "|"); 
  char* line2 = strtok(NULL, "|"); 


  lcd.clear();


  lcd.setCursor(0, 0);
  if (line1 != NULL) {
    lcd.print(line1);
  } else {
    lcd.print("Brak danych");
  }

 
  lcd.setCursor(0, 1);
  if (line2 != NULL) {
    lcd.print(line2);
  } else {
    lcd.print("Brak danych");
  }
}
void setup() {

Wire.begin(5, 4);
lcd.begin(16, 2);
lcd.clear(); 
WiFi.mode(WIFI_STA);
WiFi.begin(ssid, pass);
while (WiFi.status() != WL_CONNECTED) {
lcd.setCursor(0, 0); 
lcd.print("Connecting...");
delay(1000);
}
lcd.clear(); 

coap.response(callback_response);
coap.start();
delay(5000);

}
void loop() {
localIP = WiFi.localIP();
int msgid = coap.get(coapExtSeviceIP,CoAPport,CoAPpath);

coap.loop();
}