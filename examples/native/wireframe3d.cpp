// Tiny software wireframe 3D example. No GPU required.
#include "CydApp.h"
#include <math.h>

class Wireframe3DApp final : public CydApp {
  struct V3 { float x,y,z; };
  V3 v[8]={{-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},
           {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1}};
  static constexpr uint8_t edges[12][2]={
    {0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},
    {0,4},{1,5},{2,6},{3,7}
  };
  float angle=0;
public:
  const char* name() const override { return "Wireframe 3D"; }
  void begin() override { Cyd::clear(TFT_BLACK); }
  void update(float dt) override { angle += dt*0.9f; }
  void render() override {
    Cyd::clear(TFT_BLACK);
    float c=cosf(angle),s=sinf(angle);
    int16_t px[8],py[8];
    for(int i=0;i<8;i++){
      float x=v[i].x*c-v[i].z*s;
      float z=v[i].x*s+v[i].z*c+4.0f;
      float y=v[i].y;
      float k=92.0f/z;
      px[i]=160+(int16_t)(x*k);
      py[i]=120+(int16_t)(y*k);
    }
    for(auto &e:edges) Cyd::line(px[e[0]],py[e[0]],px[e[1]],py[e[1]],TFT_CYAN);
    Cyd::text("SOFTWARE 3D",8,8,1,TFT_WHITE,TFT_BLACK);
  }
};
