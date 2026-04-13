

#include <OneWire.h>
#include <DallasTemperature.h>
#define BLYNK_TEMPLATE_ID "TMPL3oWP4GRW5"
#define BLYNK_TEMPLATE_NAME "project"
#define BLYNK_AUTH_TOKEN "NoWbV1iMWzPeNCXtodcs0HDxAURQqHCn"

#define BLYNK_PRINT Serial

#include <WiFi.h>

#include <WiFiClient.h>

#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;

char ssid[] = "project";

char pass[] = "123456789";
#define ONE_WIRE_BUS 27
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature usha(&oneWire);
float celcius = 0;
#define ph 39
#define turbidity 34
#define rain 35
int pv, tv;
#define trigger 22
#define echo 23
float t = 0;
float cm = 0;
int rv;
void setup() {
  Blynk.begin(auth, ssid, pass);
  usha.begin();
  pinMode(ph, INPUT);
  pinMode(turbidity, INPUT);
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(rain, INPUT);
}

void loop() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  t = pulseIn(echo, HIGH);
  cm = t * 340 / 20000;
  if (cm > 20)
    Blynk.logEvent("USHA", "fill the tank");
  pv = map(analogRead(ph), 0, 4095, 6, 7);
  tv = map(analogRead(turbidity), 0, 4095, 0, 100);
  usha.requestTemperatures();
  celcius = usha.getTempCByIndex(0);
  if (celcius > 40)
    Blynk.logEvent("USHA", "HIGH TEMPERATURE");
  if (digitalRead(rain) == LOW)
  {
    rv=1;
    Blynk.logEvent("USHA", "leakage detected");
  }
  else
  rv=0;
  Blynk.virtualWrite(V1, pv);
  Blynk.virtualWrite(V2, tv);
  Blynk.virtualWrite(V3, cm);
  Blynk.virtualWrite(V4, celcius);
  Blynk.virtualWrite(V5, rv);
  Blynk.run();
  delay(1000);
}