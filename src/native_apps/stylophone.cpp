#include "CydApp.h"

class StylophoneApp final : public CydApp {
  static constexpr uint8_t BUZZER_PIN=26; // Verify this pin is free on your clone.
  static constexpr uint16_t notes[8]={262,294,330,349,392,440,494,523};
  int active=-1;
public:
  const char* name() const override{return "Stylophone";}
  void begin() override{
    active=-1;Cyd::clear(TFT_BLACK);
    Cyd::text("STYLOPHONE",12,12,2,TFT_CYAN,TFT_BLACK);
    Cyd::text("Touch a key to play",12,42,2,TFT_WHITE,TFT_BLACK);
    for(int i=0;i<8;i++){
      int x=24+i*34;
      Cyd::fillRect(x,78,31,112,(i&1)?TFT_DARKGREY:TFT_LIGHTGREY);
      Cyd::rect(x,78,31,112,TFT_WHITE);
      Cyd::text(String(i+1),x+11,198,2,TFT_YELLOW,TFT_BLACK);
    }
  }
  void update(float) override{
    Cyd::TouchPoint p;
    if(!Cyd::touchRead(p)){if(active!=-1){Cyd::silence(BUZZER_PIN);active=-1;}return;}
    // Raw touch requires per-device calibration; these are starter defaults.
    int sx=map(p.rawY,370,3825,0,320);
    int sy=map(p.rawX,330,3700,240,0);
    int next=(sx-24)/34;
    if(sy>=78&&sy<=190&&sx>=24&&sx<296&&next>=0&&next<8){
      if(next!=active){active=next;Cyd::toneOut(BUZZER_PIN,notes[active]);}
    }else if(active!=-1){Cyd::silence(BUZZER_PIN);active=-1;}
  }
  void render() override{}
  void end() override{Cyd::silence(BUZZER_PIN);}
};
static StylophoneApp app;
CydApp* createApp(){return &app;}
