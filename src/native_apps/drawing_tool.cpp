#include "CydApp.h"
#include <string.h>

// Low-memory vector-stroke drawing pad. Stroke points are appended to SD;
// the display is replayed from the file at startup.
class DrawingToolApp final : public CydApp {
  struct Record { uint16_t x,y,color; };
  static constexpr int16_t TOP=36;
  static constexpr uint16_t colors[6]={TFT_WHITE,TFT_RED,TFT_YELLOW,TFT_GREEN,TFT_CYAN,TFT_MAGENTA};
  File log;
  uint16_t ink=TFT_WHITE;
  int16_t lastX=-1,lastY=-1;
  bool wasDown=false;
  void replay(){
    Cyd::clear(TFT_BLACK);
    if(!Cyd::hasStorage())return;
    File f=Cyd::open("/CYDOS/sketch.bin",FILE_READ);
    if(!f)return;
    Record r;int16_t px=-1,py=-1;uint16_t pc=0;
    while(f.read((uint8_t*)&r,sizeof(r))==sizeof(r)){
      if(r.x==0xffff){px=py=-1;pc=r.color;continue;}
      if(r.y>=TOP&&r.y<240){
        if(px>=0&&pc==r.color)Cyd::line(px,py,r.x,r.y,r.color);
        else Cyd::pixel(r.x,r.y,r.color);
      }
      px=r.x;py=r.y;pc=r.color;
    }
    f.close();
  }
  void toolbar(){
    Cyd::fillRect(0,0,320,TOP,TFT_DARKGREY);
    for(int i=0;i<6;i++){
      Cyd::fillRect(6+i*34,5,27,24,colors[i]);
      Cyd::rect(6+i*34,5,27,24,TFT_WHITE);
    }
    Cyd::fillRect(220,5,42,24,TFT_BLUE);Cyd::text("SAVE",224,11,1,TFT_WHITE,TFT_BLUE);
    Cyd::fillRect(268,5,46,24,TFT_RED);Cyd::text("CLEAR",271,11,1,TFT_WHITE,TFT_RED);
  }
public:
  const char*name()const override{return "Drawing Tool";}
  void begin()override{
    if(Cyd::hasStorage())SD.mkdir("/CYDOS");
    replay();toolbar();
    Cyd::text("Draw with stylus",8,TOP+4,1,TFT_LIGHTGREY,TFT_BLACK);
  }
  void update(float)override{
    Cyd::TouchPoint p;
    bool down=Cyd::touchRead(p);
    if(!down){
      if(wasDown){if(log)log.close();if(Cyd::hasStorage()){File f=Cyd::open("/CYDOS/sketch.bin",FILE_APPEND);if(f){Record end={0xffff,0xffff,ink};f.write((uint8_t*)&end,sizeof(end));f.close();}}}
      wasDown=false;lastX=lastY=-1;return;
    }
    if(p.y<TOP){
      if(wasDown)return;
      wasDown=true;
      if(p.x<210){int idx=p.x/34;if(idx>=0&&idx<6)ink=colors[idx];}
      else if(p.x<266){if(Cyd::hasStorage()){File f=Cyd::open("/CYDOS/sketch.bin",FILE_APPEND);if(f)f.close();} }
      else {if(Cyd::hasStorage()){File f=Cyd::open("/CYDOS/sketch.bin",FILE_WRITE);if(f)f.close();}Cyd::fillRect(0,TOP,320,204,TFT_BLACK);toolbar();}
      return;
    }
    if(p.y>=TOP&&p.y<240){
      if(!wasDown&&Cyd::hasStorage())log=Cyd::open("/CYDOS/sketch.bin",FILE_APPEND);
      if(lastX>=0)Cyd::line(lastX,lastY,p.x,p.y,ink);else Cyd::pixel(p.x,p.y,ink);
      if(log){Record r={(uint16_t)p.x,(uint16_t)p.y,ink};log.write((uint8_t*)&r,sizeof(r));}
      lastX=p.x;lastY=p.y;wasDown=true;
    }
  }
  void render()override{}
  void end()override{if(log)log.close();}
};
static DrawingToolApp app;
CydApp*createApp(){return &app;}
