// Entry point for separately compiled native Launcher app slots.
#include "CydApp.h"
#include <Preferences.h>

TFT_eSPI tft;
XPT2046_Touchscreen touch(33,36);
bool sdReady=false;
static SPIClass sdSPI(HSPI);
extern CydApp* createApp();
static CydApp* app=nullptr;
static uint32_t previousFrame=0;
static bool touchCalibrated=false;
static float ta=0,tb=0,tc=0,td=0,te=0,tf=0;

bool cydMapTouch(int16_t rawX,int16_t rawY,int16_t& x,int16_t& y){
  if(touchCalibrated){
    x=(int16_t)(ta*rawX+tb*rawY+tc);
    y=(int16_t)(td*rawX+te*rawY+tf);
  }else{
    x=map(rawY,370,3825,0,320);
    y=map(rawX,330,3700,240,0);
  }
  x=constrain(x,0,319);y=constrain(y,0,239);
  return true;
}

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
  Preferences prefs;
  prefs.begin("cydos",true);
  touchCalibrated=prefs.getBool("cal",false);
  if(touchCalibrated){
    ta=prefs.getFloat("a");tb=prefs.getFloat("b");tc=prefs.getFloat("c");
    td=prefs.getFloat("d");te=prefs.getFloat("e");tf=prefs.getFloat("f");
  }
  prefs.end();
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
