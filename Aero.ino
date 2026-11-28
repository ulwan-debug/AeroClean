#include <ThingerESP8266.h>

#define USERNAME "ulwan"
#define DEVICE_ID "IoTGila"
#define DEVICE_CREDENTIAL "GNw!ISF-X8F%nvz0"

#define WIFI_SSID "Elaina"
#define WIFI_PASSWORD "12345678"

ThingerESP8266 thing(USERNAME, DEVICE_ID, DEVICE_CREDENTIAL);

int Buzzer = D5;
int Green = D6;
int Red = D7;
int UV = D4;

int sensormq2 = D1;
int sensormq7 = D2;
int sensormq135 = D3;

bool mq2;
bool mq7;
bool mq135;

void setup() {
  Serial.begin(115200);

  thing.add_wifi(WIFI_SSID, WIFI_PASSWORD);

  pinMode(Green, OUTPUT);
  pinMode(Red, OUTPUT);
  pinMode(Buzzer, OUTPUT);
  pinMode(UV, OUTPUT);

  pinMode(sensormq2, INPUT);
  pinMode(sensormq7, INPUT);
  pinMode(sensormq135, INPUT);

  thing["sensor_status"] >> [](pson &out) {
    if(mq2 || mq7 || mq135){
      out = "Bahaya! Gas terdeteksi";
    } else {
      out = "Aman";
    }
  };
}

void loop() {
  thing.handle();

  mq2 = digitalRead(sensormq2) == HIGH;
  mq7 = digitalRead(sensormq7) == HIGH;
  mq135 = digitalRead(sensormq135) == HIGH;

  if (mq7 && mq135) {
    digitalWrite(Green, LOW);
    digitalWrite(Red, HIGH);
    digitalWrite(Buzzer, LOW);
    digitalWrite(UV, HIGH);
  } else {
    digitalWrite(Green, HIGH);
    digitalWrite(Red, LOW);
    digitalWrite(Buzzer, HIGH);
    digitalWrite(UV, LOW);
  }
}