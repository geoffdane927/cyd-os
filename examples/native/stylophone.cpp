// Stylophone-style touch instrument example.
// Compile as a native Launcher app using the CYD-OS SDK.
#include "CydApp.h"

class StylophoneApp final : public CydApp {
  static constexpr uint8_t BUZZER_PIN = 26; // Change to a verified safe GPIO.
  static constexpr int16_t X0=24, X1=296, Y0=78, Y1=190;
  static constexpr uint16_t notes[8] = {262,294,330,349,392,440,494,523};
  int active = -1;
public:
  const char* name() const override { return "Stylophone"; }
  void begin() override {
    active=-1;
    Cyd::clear(TFT_BLACK);
    Cyd::text("STYLOPHONE",12,12,2,TFT_CYAN,TFT_BLACK);
    Cyd::text("Touch a key to play",12,42,2,TFT_WHITE,TFT_BLACK);
    for(int i=0;i<8;i++){
      int x=X0+i*34;
      Cyd::fillRect(x,Y0,31,Y1-Y0,(i%2)?TFT_DARKGREY:TFT_LIGHTGREY);
      Cyd::rect(x,Y0,31,Y1-Y0,TFT_WHITE);
      Cyd::text(String(i+1),x+11,Y1+8,2,TFT_YELLOW,TFT_BLACK);
    }
  }
  void update(float) override {
    Cyd::TouchPoint p;
    if(!Cyd::touchRead(p)){ if(active!=-1){Cyd::silence(BUZZER_PIN);active=-1;} return; }
    // Raw touch needs board-specific calibration before mapping to the screen.
    // Replace this mapping with the coefficients saved by the OS calibration.
    int sx=map(p.rawY,370,3825,0,320);
    int sy=map(p.rawX,330,3700,240,0);
    int next=(sx-X0)/34;
    if(sy>=Y0&&sy<=Y1&&sx>=X0&&sx<X1&&next>=0&&next<8){
      if(next!=active){active=next;Cyd::toneOut(BUZZER_PIN,notes[active]);}
    } else if(active!=-1){Cyd::silence(BUZZER_PIN);active=-1;}
  }
  void render() override {}
  void end() override { Cyd::silence(BUZZER_PIN); }
};
