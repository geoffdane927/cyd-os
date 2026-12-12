// Entry point for separately compiled native Launcher app slots.
#include "CydApp.h"

TFT_eSPI tft;
XPT2046_Touchscreen touch(33,36);
bool sdReady=false;
static SPIClass sdSPI(HSPI);
extern CydApp* createApp();
static CydApp* app=nullptr;
static uint32_t previousFrame=0;

void setup(){
  Serial.begin(115200);
  SPI.begin(14,12,13,15);
  tft.init();
  tft.setRotation(1);
  pinMode(27,OUTPUT);
  digitalWrite(27,HIGH);
  touch.begin(SPI);
  touch.setRotation(1);
  sdSPI.begin(18,19,23,5);
  sdReady=SD.begin(5,sdSPI,16000000);
  app=createApp();
  if(app) app->begin();
  previousFrame=micros();
}

void loop(){
  if(!app){delay(100);return;}
  uint32_t now=micros();
  float dt=(now-previousFrame)/1000000.0f;
  previousFrame=now;
  if(dt>0.1f)dt=0.1f;
  app->update(dt);
  app->render();
  delay(1);
}
