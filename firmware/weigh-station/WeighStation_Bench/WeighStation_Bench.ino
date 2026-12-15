#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <MFRC522.h>
#include <HX711.h>
#include <math.h>

constexpr int RESET=9,TFT_CS=1,TFT_DC=2,RFID_CS=10,HX_DT=44,HX_CLK=43;
constexpr int pins[]={4,5,6,7,8};
Adafruit_GC9A01A display(TFT_CS,TFT_DC,-1);
MFRC522 reader(RFID_CS,MFRC522::UNUSED_PIN);
HX711 scale;
constexpr int N=10;
long samples[N]; int count=0,head=0;
uint32_t lastReady=0,lastDraw=0,requestAt=0;
bool pending=false,zeroSet=false,calibrated=false;
double zero=0,calibrationZero=0,factor=0,knownMass=100;
bool calibrating=false;
bool stableState[5],candidate[5]; uint32_t changed[5];
char uid[21]="--";
const char* status="Push to tare";
int encoder=0;
bool previousA=true;

bool stats(double &mean){
  if(count<N || millis()-lastReady>1000) return false;
  long lo=samples[0],hi=lo; double sum=0;
  for(int i=0;i<N;i++){long v=samples[i]; if(v<=-8388600 || v>=8388600)return false; if(v<lo)lo=v;if(v>hi)hi=v;sum+=v;}
  mean=sum/N;
  // Provisional raw-count stability threshold; refine from bench noise.
  return double(hi)-lo <= (calibrated ? fmax(1.0,fabs(factor)*2.0) : 1000.0);
}
void setup(){
  Serial.begin(115200); // Native USB CDC must be enabled; UART0 TX is HX711 clock.
  pinMode(HX_CLK,OUTPUT);digitalWrite(HX_CLK,LOW);
  pinMode(TFT_CS,OUTPUT);digitalWrite(TFT_CS,HIGH);
  pinMode(RFID_CS,OUTPUT);digitalWrite(RFID_CS,HIGH);
  pinMode(RESET,OUTPUT);digitalWrite(RESET,LOW);delay(20);
  digitalWrite(RESET,HIGH);delay(150);
  SPI.begin(12,13,11,-1);
  display.begin();display.fillScreen(GC9A01A_BLACK);
  reader.PCD_Init();reader.PCD_DumpVersionToSerial();
  scale.begin(HX_DT,HX_CLK);
  // Recover from boot UART pulses / HX711 power-down.
  scale.power_down();delay(1);scale.power_up();
  for(int i=0;i<5;i++){pinMode(pins[i],INPUT_PULLUP);stableState[i]=candidate[i]=digitalRead(pins[i]);changed[i]=millis();}
  previousA=digitalRead(4);lastReady=millis();
}
void loop(){
  uint32_t now=millis();
  if(scale.is_ready()){
    long raw=scale.read();lastReady=millis();
    samples[head]=raw;head=(head+1)%N;if(count<N)count++;
  } else if(now-lastReady>1000){count=0;}
  bool a=digitalRead(4);
  if(a!=previousA && !a){int d=digitalRead(5)?1:-1;encoder+=d;if(calibrating)knownMass=fmax(10,fmin(1000,knownMass+d*10));}
  previousA=a;
  for(int i=2;i<5;i++){
    bool v=digitalRead(pins[i]);
    if(v!=candidate[i]){candidate[i]=v;changed[i]=now;}
    if(v!=stableState[i] && now-changed[i]>=30){
      stableState[i]=v;
      if(!v){
        Serial.printf("Button GPIO %d\n",pins[i]);
        if(i==2 && !calibrating){pending=true;requestAt=now;count=0;status="Taring...";}
        if(i==3){pending=false;calibrating=false;status="Cancelled";}
        if(i==4 && !pending){
          if(!zeroSet)status="Tare empty first";
          else if(!calibrating){if(calibrated){status="Reboot to recalibrate";}else{calibrating=true;status="Add known mass";}}
          else {double m;if(stats(m)&&fabs(m-zero)>1000){factor=(m-zero)/knownMass;calibrationZero=zero;calibrated=true;calibrating=false;status="Calibrated (RAM)";}else status="Unstable / low span";}
        }
      }
    }
  }
  double mean=0;bool stable=stats(mean);
  if(pending){
    if(now-requestAt>=5000){pending=false;status="Tare failed";}
    else if(stable && (!calibrated || fabs((mean-calibrationZero)/factor)<=5000)){zero=mean;zeroSet=true;pending=false;status="Tare complete";}
  }
  if(reader.PICC_IsNewCardPresent()&&reader.PICC_ReadCardSerial()){
    int len=reader.uid.size;if(len>10)len=10;
    for(int i=0;i<len;i++)snprintf(uid+2*i,3,"%02X",reader.uid.uidByte[i]);
    uid[2*len]=0;Serial.printf("UID %s\n",uid);
    reader.PICC_HaltA();reader.PCD_StopCrypto1();
  }
  if(now-lastDraw>=250){
    lastDraw=now;display.fillScreen(GC9A01A_BLACK);
    display.setTextColor(GC9A01A_WHITE);display.setTextSize(2);
    display.setCursor(60,35);display.print("MakerVault");
    display.setCursor(30,65);display.print(calibrating?"Calibration":"Bench weighing");
    display.setCursor(25,95);
    if(count==0)display.print("HX711 error");
    else if(calibrated&&zeroSet){double g=(mean-zero)/factor;if(!stable)display.print("Unstable");else if(fabs((mean-calibrationZero)/factor)>5000)display.print("Over range");else {display.print(g,1);display.print(" g");}}
    else {display.print("Raw ");display.print(samples[(head+N-1)%N]);}
    display.setTextSize(1);display.setCursor(35,125);display.print(stable?"Stable":"Not stable");
    display.setCursor(35,140);display.print(status);
    display.setCursor(35,155);if(calibrating){display.print("Mass: ");display.print(knownMass,0);display.print(" g");}else {display.print("Encoder: ");display.print(encoder);}
    display.setCursor(35,170);display.print("RFID ");display.print(uid);
    display.setCursor(45,185);display.print("Confirm: calibrate");
    Serial.printf("samples=%d stable=%d raw=%.0f\n",count,stable,mean);
  }
  delay(2);
}
