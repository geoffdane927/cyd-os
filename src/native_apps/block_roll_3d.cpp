#include "CydApp.h"
#include <string.h>

// Isometric block-rolling puzzle. Original home-made stages, not copied
// level layouts. Tile types: 0 void, 1 floor, 2 fragile, 3 switch,
// 4 switch-controlled bridge, 5 goal.
class BlockRoll3D final : public CydApp {
  static constexpr int N=7;
  const char* stages[3][N]={
    {"0000000","0011100","0011100","0011110","0000110","0000110","0000050"},
    {"0000000","0111100","0010100","0011100","0003100","0004100","0000050"},
    {"0000000","0011100","0012100","0011100","0003100","0004110","0000050"}
  };
  uint8_t level=0,tiles[N][N];int x=2,y=1,orientation=0; // 0 upright, 1 lying X, 2 lying Y
  bool bridgeOpen=false,pressed=false,won=false,lost=false;
  int16_t cx(int col,int row){return 160+(col-row)*17;}
  int16_t cy(int col,int row){return 66+(col+row)*8;}
  void diamond(int px,int py,uint16_t color){
    Cyd::display().fillTriangle(px,py-7,px+15,py,px,py,color);
    Cyd::display().fillTriangle(px,py-7,px-15,py,px,py,color);
    Cyd::display().fillTriangle(px,py,px+15,py,px,py+7,color);
    Cyd::display().fillTriangle(px,py,px-15,py,px,py+7,color);
    Cyd::display().drawLine(px-15,py,px,py-7,TFT_WHITE);
    Cyd::display().drawLine(px,py-7,px+15,py,TFT_WHITE);
    Cyd::display().drawLine(px+15,py,px,py+7,TFT_WHITE);
    Cyd::display().drawLine(px,py+7,px-15,py,TFT_WHITE);
  }
  bool occupied(int tx,int ty){
    if(orientation==0)return tx==x&&ty==y;
    if(orientation==1)return ty==y&&(tx==x||tx==x+1);
    return tx==x&&(ty==y||ty==y+1);
  }
  bool solid(int tx,int ty){
    if(tx<0||ty<0||tx>=N||ty>=N)return false;
    uint8_t t=tiles[ty][tx];
    return t==1||t==2||t==3||t==5||(t==4&&bridgeOpen);
  }
  void reset(){
    for(int r=0;r<N;r++)for(int c=0;c<N;c++)tiles[r][c]=(uint8_t)(stages[level][r][c]-'0');
    x=2;y=1;orientation=0;bridgeOpen=false;won=lost=false;
  }
  void move(int dir){
    if(won||lost)return;
    int nx=x,ny=y,no=orientation;
    if(orientation==0){
      if(dir==0){nx=x-2;no=1;} // left
      if(dir==1){nx=x+1;no=1;} // right
      if(dir==2){ny=y-2;no=2;} // up
      if(dir==3){ny=y+1;no=2;} // down
    }else if(orientation==1){
      if(dir==0){nx=x-1;no=0;}
      if(dir==1){nx=x+2;no=0;}
      if(dir==2)ny=y-1;
      if(dir==3)ny=y+1;
    }else{
      if(dir==0)nx=x-1;
      if(dir==1)nx=x+1;
      if(dir==2){ny=y-1;no=0;}
      if(dir==3){ny=y+2;no=0;}
    }
    int ox=x,oy=y,oo=orientation;x=nx;y=ny;orientation=no;
    bool valid=true;
    for(int r=0;r<N;r++)for(int c=0;c<N;c++)if(occupied(c,r)){
      if(!solid(c,r))valid=false;
      if(orientation==0&&tiles[r][c]==2)valid=false;
    }
    if(!valid){x=ox;y=oy;orientation=oo;lost=true;return;}
    bool onSwitch=false,atGoal=false;
    for(int r=0;r<N;r++)for(int c=0;c<N;c++)if(occupied(c,r)){
      if(tiles[r][c]==3)onSwitch=true;
      if(tiles[r][c]==5)atGoal=true;
    }
    if(onSwitch)bridgeOpen=!bridgeOpen;
    if(atGoal&&orientation==0)won=true;
  }
  void drawBlock(){
    int count=orientation==0?1:2;
    int ax=cx(x,y),ay=cy(x,y)-4;
    if(orientation==1){ax+=17;ay+=8;}
    if(orientation==2){ax-=17;ay+=8;}
    uint16_t col=TFT_ORANGE;
    if(orientation==0){
      Cyd::display().fillRect(ax-10,ay-27,20,25,col);
      Cyd::display().drawRect(ax-10,ay-27,20,25,TFT_WHITE);
      diamond(ax,ay-27,TFT_YELLOW);
    }else{
      diamond(ax,ay,col);
      if(orientation==1)diamond(ax+17,ay+8,TFT_ORANGE);
      else diamond(ax-17,ay+8,TFT_ORANGE);
    }
  }
  void draw(){
    Cyd::clear(TFT_BLACK);
    for(int r=0;r<N;r++)for(int c=0;c<N;c++){
      uint8_t t=tiles[r][c];if(!t)continue;
      uint16_t col=t==1?0x4208:t==2?TFT_RED:t==3?TFT_GREEN:t==4?(bridgeOpen?TFT_CYAN:TFT_DARKGREY):TFT_YELLOW;
      diamond(cx(c,r),cy(c,r),col);
    }
    drawBlock();
    Cyd::text("BLOCK ROLL 3D",8,8,2,TFT_CYAN,TFT_BLACK);
    Cyd::text(String("STAGE ")+(level+1),244,10,1,TFT_WHITE,TFT_BLACK);
    const char* labels[4]={"LEFT","RIGHT","UP","DOWN"};
    int bx[4]={4,82,160,238};
    for(int i=0;i<4;i++){Cyd::display().fillRoundRect(bx[i],198,74,34,5,TFT_BLUE);Cyd::text(labels[i],bx[i]+14,210,1,TFT_WHITE,TFT_BLUE);}
    if(won)Cyd::text("STAGE CLEAR - TAP",72,174,2,TFT_GREEN,TFT_BLACK);
    if(lost)Cyd::text("FELL! TAP TO RETRY",68,174,2,TFT_RED,TFT_BLACK);
  }
public:
  const char*name()const override{return "Block Roll 3D";}
  void begin()override{reset();draw();}
  void update(float)override{
    Cyd::TouchPoint p;bool down=Cyd::touchRead(p);
    if(!down){pressed=false;return;}if(pressed)return;pressed=true;
    if(won){level=(level+1)%3;reset();draw();return;}
    if(lost){reset();draw();return;}
    if(p.y>=195){
      if(p.x<80)move(0);else if(p.x<158)move(1);else if(p.x<236)move(2);else move(3);
      draw();
    }
  }
  void render()override{}
};
static BlockRoll3D app;
CydApp*createApp(){return &app;}
