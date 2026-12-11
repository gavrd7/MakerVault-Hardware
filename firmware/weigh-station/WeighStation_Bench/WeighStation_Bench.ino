#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <MFRC522.h>
#include <HX711.h>

constexpr int TFT_CS=1,TFT_DC=2,TFT_RST=43, RFID_CS=10,RFID_RST=9;
constexpr int HX_DT=14,HX_CLK=15;
constexpr int controls[]={4,5,6,7,8};
Adafruit_GC9A01A display(TFT_CS,TFT_DC,TFT_RST);
MFRC522 reader(RFID_CS,RFID_RST);
HX711 scale;
bool previous[5];
uint32_t lastSample=0,lastReady=0;
bool faultShown=false;

void setup(){
  Serial.begin(115200);
  pinMode(TFT_CS,OUTPUT); digitalWrite(TFT_CS,HIGH);
  pinMode(RFID_CS,OUTPUT); digitalWrite(RFID_CS,HIGH);
  SPI.begin(12,13,11,-1);
  display.begin();
  display.fillScreen(GC9A01A_BLACK);
  display.setTextColor(GC9A01A_WHITE);
  display.setTextSize(2);
  display.setCursor(48,65); display.print("MakerVault");
  display.setCursor(48,90); display.print("Bench test");
  reader.PCD_Init();
  reader.PCD_DumpVersionToSerial();
  scale.begin(HX_DT,HX_CLK);
  for(int i=0;i<5;i++){pinMode(controls[i],INPUT_PULLUP);previous[i]=digitalRead(controls[i]);}
  lastReady=millis();
}
void loop(){
  uint32_t now=millis();
  for(int i=0;i<5;i++){
    bool state=digitalRead(controls[i]);
    if(state!=previous[i]){Serial.printf("GPIO %d: %d\n",controls[i],state);previous[i]=state;}
  }
  if(scale.is_ready()){
    long raw=scale.read();
    lastReady=now; faultShown=false;
    if(now-lastSample>=250){
      lastSample=now;
      Serial.printf("HX711 raw: %ld\n",raw);
      display.fillRect(25,120,190,40,GC9A01A_BLACK);
      display.setCursor(35,130);display.print(raw);
    }
  } else if(now-lastReady>1500 && !faultShown){
    faultShown=true;
    Serial.println("HX711 not ready");
    display.fillRect(25,120,190,40,GC9A01A_BLACK);
    display.setCursor(35,130);display.print("HX711 error");
  }
  if(reader.PICC_IsNewCardPresent() && reader.PICC_ReadCardSerial()){
    Serial.print("UID:");
    for(byte i=0;i<reader.uid.size;i++) Serial.printf("%02X",reader.uid.uidByte[i]);
    Serial.println();
    reader.PICC_HaltA();reader.PCD_StopCrypto1();
  }
  delay(2);
}
