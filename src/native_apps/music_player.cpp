#include "CydApp.h"
#include <string.h>

// WAV: unsigned 8-bit, mono, 8 kHz PCM, canonical 44-byte header.
// Connect GPIO25 to an audio amplifier; never connect a speaker directly.
class MusicPlayerApp final : public CydApp {
  static constexpr uint8_t DAC_PIN=25;
  volatile bool playing=false;
  TaskHandle_t task=nullptr;
  static uint16_t le16(const uint8_t*p){return (uint16_t)p[0]|((uint16_t)p[1]<<8);}
  static uint32_t le32(const uint8_t*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
  static void taskEntry(void*arg){static_cast<MusicPlayerApp*>(arg)->playTask();}
  void playTask(){
    File f=Cyd::open("/music.wav",FILE_READ);uint8_t h[44];
    if(!f||f.read(h,44)!=44||memcmp(h,"RIFF",4)||memcmp(h+8,"WAVE",4)||
       le16(h+20)!=1||le16(h+22)!=1||le32(h+24)!=8000||le16(h+34)!=8){
      playing=false;if(f)f.close();task=nullptr;vTaskDelete(nullptr);return;
    }
    uint8_t buf[512];
    while(playing&&f.available()){
      int n=f.read(buf,sizeof(buf));if(n<=0)break;
      for(int i=0;i<n&&playing;i++){Cyd::dacOut(DAC_PIN,buf[i]);delayMicroseconds(125);}
    }
    Cyd::dacOut(DAC_PIN,128);f.close();playing=false;task=nullptr;vTaskDelete(nullptr);
  }
public:
  const char*name()const override{return "Music Player";}
  void begin()override{
    Cyd::clear(TFT_BLACK);Cyd::text("MUSIC PLAYER",12,16,2,TFT_CYAN,TFT_BLACK);
    Cyd::text("Put /music.wav on SD",12,58,2,TFT_WHITE,TFT_BLACK);
    Cyd::text("8-bit mono PCM / 8 kHz",12,84,2,TFT_WHITE,TFT_BLACK);
    Cyd::display().fillRoundRect(50,142,220,52,8,TFT_BLUE);
    Cyd::text("PLAY / STOP",105,160,2,TFT_WHITE,TFT_BLUE);
    if(!Cyd::hasStorage())Cyd::text("NO SD CARD",12,210,2,TFT_RED,TFT_BLACK);
  }
  void update(float)override{
    Cyd::TouchPoint p;
    if(Cyd::touchRead(p)&&p.x>=40&&p.x<=280&&p.y>=130&&p.y<=205){
      if(playing)playing=false;
      else if(Cyd::hasStorage()){
        playing=true;xTaskCreatePinnedToCore(taskEntry,"wav-player",4096,this,1,&task,0);
      }
      delay(220);
    }
  }
  void render()override{
    Cyd::fillRect(80,215,160,18,TFT_BLACK);
    Cyd::text(playing?"PLAYING":"STOPPED",120,215,1,playing?TFT_GREEN:TFT_LIGHTGREY,TFT_BLACK);
  }
  void end()override{playing=false;}
};
static MusicPlayerApp app;
CydApp*createApp(){return &app;}
