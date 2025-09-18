#include <Arduino.h>
#include <Adafruit_BME280.h>
#include <Adafruit_LiquidCrystal.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiUdp.h>
#include <coap-simple.h>
#define RGBLED_B_PIN 26
#define RGBLED_G_PIN 21
#define RGBLED_R_PIN 33
#define PWM1_Ch 5
#define PWM2_Ch 6
#define PWM3_Ch 7
#define PWM_Res 8
#define PWM_Freq 5000
#define LCD_RS 2
#define LCD_ENABLE 1
#define LCD_D4 39
#define LCD_D5 40
#define LCD_D6 41
#define LCD_D7 42
static Adafruit_LiquidCrystal lcd(LCD_RS, LCD_ENABLE, LCD_D4, LCD_D5,
LCD_D6, LCD_D7);
static const int BME280_addr = 0x76; // I2C address
static bool isBMEOk = false;
static float temperature;
static float pressure;
static float humidity;
static Adafruit_BME280 bme280; // controller class
const char* ssid = "internal.IOT.NextGen";
const char* pass = "IoTlab32768";
IPAddress localIP;
WiFiClient espClient;
PubSubClient client(espClient);
bool LEDSTATE;
WiFiUDP udp; //UDP Communication class
Coap coap(udp); //CoAP Communication class
void callback_response(CoapPacket &packet, IPAddress ip, int port); 


void callback_parameters(CoapPacket &packet, IPAddress ip, int port);
void callback_parameters(CoapPacket &packet, IPAddress ip, int port) {

// String message = "T:" + String(temperature, 1) + "C,P:" + String(pressure, 1); 
// char messageChar[message.length() + 1]; 
// message.toCharArray(messageChar, sizeof(messageChar));
// coap.sendResponse(ip, port, packet.messageid, messageChar); 

char messageChar[50];
snprintf(messageChar, sizeof(messageChar), "T:%.1fC,P:%.1f|H:%.1f%%%", temperature, pressure, humidity);
coap.sendResponse(ip, port, packet.messageid, messageChar);

}
void callback_response(CoapPacket &packet, IPAddress ip, int port) {
char p[packet.payloadlen + 1];
memcpy(p, packet.payload, packet.payloadlen);
p[packet.payloadlen] = '\0';
lcd.setCursor(0, 0);
lcd.print(p);
delay(1000);
}
void setup() {

Wire.begin(5, 4);
lcd.begin(16, 2);
lcd.clear(); 
pinMode(RGBLED_R_PIN, OUTPUT);
pinMode(RGBLED_G_PIN, OUTPUT);
pinMode(RGBLED_B_PIN, OUTPUT);

isBMEOk = bme280.begin(BME280_addr);

if (!isBMEOk) {
lcd.setCursor(0, 0); 
lcd.print("Sensor Init Fail");
lcd.setCursor(0, 1); 
lcd.print("Check Connections");
while (1); 
} else {
lcd.setCursor(0, 0); 
lcd.print("Sensor Init OK");
lcd.setCursor(0, 1); 
lcd.print("Reading Data...");
}
lcd.clear();
WiFi.mode(WIFI_STA);
WiFi.begin(ssid, pass);
while (WiFi.status() != WL_CONNECTED) {
lcd.setCursor(0, 0);
lcd.print("Connecting...");
delay(1000);
}
lcd.clear(); 

coap.server(callback_parameters, "parameters");
coap.response(callback_response);
coap.start();
}
void loop() {

temperature = bme280.readTemperature();
pressure = bme280.readPressure() / 100.0F;
humidity = bme280.readHumidity();
localIP = WiFi.localIP();

lcd.setCursor(0, 0);
lcd.print("IP:");
lcd.print(localIP);

delay(3000);
coap.loop();
}