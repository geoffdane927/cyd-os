#include "CydApp.h"
#include <BluetoothA2DPSource.h>
#include "minimp3.h"
#include <string.h>

// Streaming MP3 -> PCM -> Bluetooth A2DP source.
// Put a 44.1 kHz MP3 at /music.mp3 on the SD card. Pair the target headphones
// first/enable pairing mode. This is Classic Bluetooth A2DP, not BLE audio.
class BluetoothMP3App final : public CydApp {
  BluetoothA2DPSource bt;
  File file;
  mp3dec_t decoder;
  static constexpr int IN_SIZE=4096;
  static uint8_t input[IN_SIZE];
  static int16_t pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
  static int pcmCount,pcmPos;
  static BluetoothMP3App* self;
  static int32_t audioData(uint8_t* out,int32_t bytes){
    if(!self||!out||bytes<=0)return 0;
    int16_t* dst=(int16_t*)out;int samples=bytes/2;int written=0;
    while(written<samples){
      if(pcmPos>=pcmCount){
        if(!self->decodeNext())break;
      }
      int n=min(samples-written,pcmCount-pcmPos);
      memcpy(dst+written,pcm+pcmPos,n*sizeof(int16_t));
      written+=n;pcmPos+=n;
    }
    if(written<samples)memset(dst+written,0,(samples-written)*sizeof(int16_t));
    return bytes;
  }
  bool decodeNext(){
    if(!file)return false;
    uint8_t frame[IN_SIZE];int n=file.read(frame,sizeof(frame));if(n<4)return false;
    mp3dec_frame_info_t info;
    int samples=mp3dec_decode_frame(&decoder,frame,n,pcm,&info);
    if(info.frame_bytes<n){
      file.seek(file.position()-(n-info.frame_bytes));
    }
    if(samples<=0)return false;
    // Keep this demo deliberately to 44.1 kHz stereo/mono tracks; mono is
    // expanded to stereo. A later audio engine can resample other rates.
    if(info.hz!=44100)return false;
    pcmCount=samples*info.channels;pcmPos=0;
    if(info.channels==1){
      for(int i=samples-1;i>=0;i--){int16_t v=pcm[i];pcm[i*2]=v;pcm[i*2+1]=v;}
      pcmCount=samples*2;
    }
    return true;
  }
  static uint8_t input[IN_SIZE];
public:
  const char*name()const override{return "Bluetooth MP3";}
  void begin()override{
    Cyd::clear(TFT_BLACK);Cyd::text("BLUETOOTH MP3",10,12,2,TFT_CYAN,TFT_BLACK);
    Cyd::text("SD: /music.mp3",10,52,2,TFT_WHITE,TFT_BLACK);
    Cyd::text("Pair headphones, then tap",10,82,1,TFT_WHITE,TFT_BLACK);
    if(Cyd::hasStorage()){file=Cyd::open("/music.mp3",FILE_READ);}
    if(file){mp3dec_init(&decoder);pcmCount=pcmPos=0;self=this;bt.start("Bluetooth Headphones",audioData);Cyd::text("SEARCHING / STREAMING",10,140,1,TFT_GREEN,TFT_BLACK);}
    else Cyd::text("MP3 NOT FOUND",10,140,2,TFT_RED,TFT_BLACK);
    Cyd::text("Classic Bluetooth A2DP",10,190,1,TFT_LIGHTGREY,TFT_BLACK);
  }
  void update(float)override{}
  void render()override{}
  void end()override{bt.end();if(file)file.close();self=nullptr;}
};
BluetoothMP3App* BluetoothMP3App::self=nullptr;
uint8_t BluetoothMP3App::input[BluetoothMP3App::IN_SIZE];
int16_t BluetoothMP3App::pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
int BluetoothMP3App::pcmCount=0;
int BluetoothMP3App::pcmPos=0;
static BluetoothMP3App app;
CydApp*createApp(){return &app;}
