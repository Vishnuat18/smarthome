#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

const char* ssid = "iQOO Z6 Lite 5G";
const char* password = "11111111";

ESP8266WebServer server(80);
hd44780_I2Cexp lcd;

// Relay Pins
#define R1 D5
#define R2 D6
#define R3 D7
#define R4 D0

// ---------- LCD ----------
void showLCD(String line1, String line2){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(line1);
  lcd.setCursor(0,1);
  lcd.print(line2);
}

// ---------- WEB RESPONSE ----------
void sendMsg(String msg){
  server.sendHeader("Access-Control-Allow-Origin","*");
  server.send(200,"text/plain",msg);
}


// ---------- SETUP ----------
void setup(){


Serial.begin(115200);
delay(1000);

// Relay Output
pinMode(R1, OUTPUT);
pinMode(R2, OUTPUT);
pinMode(R3, OUTPUT);
pinMode(R4, OUTPUT);

// OFF initially (Active LOW)
digitalWrite(R1,HIGH);
digitalWrite(R2,HIGH);
digitalWrite(R3,HIGH);
digitalWrite(R4,HIGH);

// LCD Start
Wire.begin(D2,D1); // SDA,SCL
lcd.begin(16,2);
lcd.backlight();

showLCD("SMART HOME","Starting");

Serial.println("===== SMART HOME STARTED =====");

// WiFi
WiFi.begin(ssid,password);

Serial.print("Connecting WiFi");

while(WiFi.status()!=WL_CONNECTED){
delay(500);
Serial.print(".");
}

Serial.println();
Serial.println("WiFi Connected");
Serial.print("IP Address: ");
Serial.println(WiFi.localIP());

showLCD("WiFi Connected", WiFi.localIP().toString());

delay(3000);
showLCD("System Ready","Waiting");

// Serial Commands
Serial.println("SERIAL COMMANDS:");
Serial.println("1 = Relay1 ON");
Serial.println("2 = Relay1 OFF");
Serial.println("3 = Relay2 ON");
Serial.println("4 = Relay2 OFF");
Serial.println("5 = Relay3 ON");
Serial.println("6 = Relay3 OFF");
Serial.println("7 = Relay4 ON");
Serial.println("8 = Relay4 OFF");
Serial.println("9 = ALL ON");
Serial.println("0 = ALL OFF");

// ---------- WEB ROUTES ----------
server.on("/", [](){
sendMsg("ESP8266 Smart Home Running");
});

server.on("/r1on", [](){
digitalWrite(R1,LOW);
showLCD("Relay1","ON");
Serial.println("Relay1 ON from Web");
sendMsg("R1 ON");
});

server.on("/r1off", [](){
digitalWrite(R1,HIGH);
showLCD("Relay1","OFF");
Serial.println("Relay1 OFF from Web");
sendMsg("R1 OFF");
});

server.on("/r2on", [](){
digitalWrite(R2,LOW);
showLCD("Relay2","ON");
Serial.println("Relay2 ON from Web");
sendMsg("R2 ON");
});

server.on("/r2off", [](){
digitalWrite(R2,HIGH);
showLCD("Relay2","OFF");
Serial.println("Relay2 OFF from Web");
sendMsg("R2 OFF");
});

server.on("/lcd", []() {

String line1 = server.arg("l1");
String line2 = server.arg("l2");

lcd.clear();

lcd.setCursor(0,0);
lcd.print(line1);

lcd.setCursor(0,1);
lcd.print(line2);

Serial.println("LCD Updated from Web");

server.sendHeader("Access-Control-Allow-Origin","*");
server.send(200,"text/plain","LCD Updated");

});

server.begin();
Serial.println("Web Server Started");
}

// ---------- LOOP ----------
void loop(){

server.handleClient();

// ---------- SERIAL CONTROL ----------
if(Serial.available()){

char cmd = Serial.read();

switch(cmd){

case '1':
digitalWrite(R1,LOW);
showLCD("Relay1","ON");
Serial.println("Relay1 ON");
break;

case '2':
digitalWrite(R1,HIGH);
showLCD("Relay1","OFF");
Serial.println("Relay1 OFF");
break;

case '3':
digitalWrite(R2,LOW);
showLCD("Relay2","ON");
Serial.println("Relay2 ON");
break;

case '4':
digitalWrite(R2,HIGH);
showLCD("Relay2","OFF");
Serial.println("Relay2 OFF");
break;

case '5':
digitalWrite(R3,LOW);
showLCD("Relay3","ON");
Serial.println("Relay3 ON");
break;

case '6':
digitalWrite(R3,HIGH);
showLCD("Relay3","OFF");
Serial.println("Relay3 OFF");
break;

case '7':
digitalWrite(R4,LOW);
showLCD("Relay4","ON");
Serial.println("Relay4 ON");
break;

case '8':
digitalWrite(R4,HIGH);
showLCD("Relay4","OFF");
Serial.println("Relay4 OFF");
break;

case '9':
digitalWrite(R1,LOW);
digitalWrite(R2,LOW);
digitalWrite(R3,LOW);
digitalWrite(R4,LOW);
showLCD("ALL RELAYS","ON");
Serial.println("ALL ON");
break;

case '0':
digitalWrite(R1,HIGH);
digitalWrite(R2,HIGH);
digitalWrite(R3,HIGH);
digitalWrite(R4,HIGH);
showLCD("ALL RELAYS","OFF");
Serial.println("ALL OFF");
break;

default:
Serial.println("Invalid Command");
break;

}

}

}