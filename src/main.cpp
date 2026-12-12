#include <Arduino.h>
#include "CydApp.h"
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <Preferences.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <ArduinoJson.h>

static constexpr int TOUCH_CS=33, TOUCH_IRQ=36, SD_CS=5;
static constexpr int SD_SCK=18, SD_MISO=19, SD_MOSI=23;
static constexpr int W=320, H=240;
TFT_eSPI tft;
XPT2046_Touchscreen touch(TOUCH_CS,TOUCH_IRQ);
SPIClass sdSPI(HSPI);
Preferences prefs;
enum ThemeId : uint8_t { THEME_IOS6=0, THEME_ANDROID=1, THEME_CLASSIC=2 };
struct Palette { uint16_t bg,panel,panelEdge,bar,text,muted,accent,accent2,tile,success,warning; };
static Palette theme;
static uint8_t themeId=THEME_IOS6;
static const Palette palettes[3]={
 {0xC618,0xEF7D,0x8410,0x001F,0x0000,0x4208,0x001F,0x5D7F,0xFFFF,0x07E0,0xFBE0},
 {0x0000,0x18E3,0x4208,0x0000,0xFFFF,0xBDF7,0x07E0,0x03EF,0x2104,0x07E0,0xFBE0},
 {0x0841,0x18E3,0x4208,0x0010,0xFFFF,0xBDF7,0x07FF,0x780F,0x18E3,0x07E0,0xFBE0}
};
static const char* themeNames[3]={"iOS 6","Android 1.x","Classic"};
static void applyTheme(){theme=palettes[themeId%3];}
static void saveTheme(){prefs.begin("cydos",false);prefs.putUChar("theme",themeId);prefs.end();}
static void loadTheme(){prefs.begin("cydos",true);themeId=prefs.getUChar("theme",THEME_IOS6);prefs.end();applyTheme();}
bool sdReady=false, calibrated=false, fileView=false;
String currentPath="/", toastText;
uint32_t toastUntil=0;
struct Affine {float a,b,c,d,e,f;} tm;

static bool safePath(String p){return p.startsWith("/")&&p.length()<=180&&p.indexOf("..")<0&&p.indexOf('\\')<0;}
static void toast(const String&s){toastText=s;toastUntil=millis()+1800;}
static void header(const String&s){tft.fillRect(0,0,W,30,theme.bar);tft.setTextColor(theme.text,theme.bar);tft.drawString("CYD-OS",8,8,2);tft.setTextColor(theme.accent2,theme.bar);tft.drawRightString(s,W-8,8,2);}
static bool solve3(float m[3][4],float o[3]){
 for(int i=0;i<3;i++){int p=i;for(int r=i+1;r<3;r++)if(fabsf(m[r][i])>fabsf(m[p][i]))p=r;if(fabsf(m[p][i])<0.00001f)return false;
  if(p!=i)for(int c=i;c<4;c++){float z=m[i][c];m[i][c]=m[p][c];m[p][c]=z;}
  float q=m[i][i];for(int c=i;c<4;c++)m[i][c]/=q;
  for(int r=0;r<3;r++)if(r!=i){q=m[r][i];for(int c=i;c<4;c++)m[r][c]-=q*m[i][c];}}
 for(int i=0;i<3;i++)o[i]=m[i][3];return true;
}
static bool getTouch(int&x,int&y){
 if(!touch.touched())return false;TS_Point p=touch.getPoint();
 if(calibrated){x=(int)(tm.a*p.x+tm.b*p.y+tm.c);y=(int)(tm.d*p.x+tm.e*p.y+tm.f);}
 else{x=map(p.y,370,3825,0,W);y=map(p.x,330,3700,H,0);}
 x=constrain(x,0,W-1);y=constrain(y,0,H-1);while(touch.touched())delay(8);return true;
}
static void cross(int x,int y){tft.drawCircle(x,y,9,TFT_YELLOW);tft.drawFastHLine(x-14,y,28,TFT_YELLOW);tft.drawFastVLine(x,y-14,28,TFT_YELLOW);}
static bool calibrate(){
 const int tx[4]={22,298,22,298},ty[4]={48,48,212,212};int rx[4],ry[4];
 tft.fillScreen(TFT_BLACK);header("Touch setup");tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawCentreString("Tap each cross in order",160,88,2);
 for(int i=0;i<4;i++){tft.fillRect(0,130,320,24,TFT_BLACK);tft.drawCentreString("Point "+String(i+1)+" / 4",160,134,2);cross(tx[i],ty[i]);
  uint32_t start=millis();while(!touch.touched()){if(millis()-start>30000)return false;delay(10);}
  long sx=0,sy=0;int n=0;while(touch.touched()&&n<30){TS_Point p=touch.getPoint();sx+=p.x;sy+=p.y;n++;delay(5);}while(touch.touched())delay(5);if(!n)return false;rx[i]=sx/n;ry[i]=sy/n;tft.fillCircle(tx[i],ty[i],12,TFT_GREEN);delay(180);}
 float mx[3][4]={{(float)rx[0],(float)ry[0],1,(float)tx[0]},{(float)rx[1],(float)ry[1],1,(float)tx[1]},{(float)rx[2],(float)ry[2],1,(float)tx[2]}};
 float my[3][4]={{(float)rx[0],(float)ry[0],1,(float)ty[0]},{(float)rx[1],(float)ry[1],1,(float)ty[1]},{(float)rx[2],(float)ry[2],1,(float)ty[2]}};
 float a[3],b[3];if(!solve3(mx,a)||!solve3(my,b))return false;tm={a[0],a[1],a[2],b[0],b[1],b[2]};
 prefs.begin("cydos",false);prefs.putFloat("a",tm.a);prefs.putFloat("b",tm.b);prefs.putFloat("c",tm.c);prefs.putFloat("d",tm.d);prefs.putFloat("e",tm.e);prefs.putFloat("f",tm.f);prefs.putBool("cal",true);prefs.end();calibrated=true;return true;
}
static void loadCal(){prefs.begin("cydos",true);calibrated=prefs.getBool("cal",false);if(calibrated)tm={prefs.getFloat("a"),prefs.getFloat("b"),prefs.getFloat("c"),prefs.getFloat("d"),prefs.getFloat("e"),prefs.getFloat("f")};prefs.end();}
static void tile(int x,int y,const char*g,const char*l,uint16_t c){tft.fillRoundRect(x,y,88,70,9,theme.tile);tft.drawRoundRect(x,y,88,70,9,theme.panelEdge);tft.fillRoundRect(x+27,y+7,34,32,7,c);tft.setTextColor(TFT_WHITE,c);tft.drawCentreString(g,x+44,y+14,2);tft.setTextColor(theme.text,theme.tile);tft.drawCentreString(l,x+44,y+47,2);}
static void home(){fileView=false;tft.fillScreen(theme.bg);header("Personal");tft.setTextColor(theme.muted,theme.bg);tft.drawString("Your pocket computer",10,38,2);
 tile(14,62,"TXT","Notes",0x07E0);tile(116,62,"SD","Files",0x001F);tile(218,62,"123","Calc",0xFBE0);tile(65,145,"APP","Apps",0x780F);tile(167,145,"SET","Setup",0x7BEF);
 tft.fillRect(0,226,320,14,theme.bar);tft.setTextColor(sdReady?theme.success:theme.warning,theme.bar);tft.drawString(sdReady?"SD READY":"NO SD CARD",8,227,1);tft.setTextColor(theme.muted,theme.bar);tft.drawRightString("USB SERIAL 115200",312,227,1);}
static void files(){
 fileView=true;tft.fillScreen(theme.bg);header("Files");tft.setTextColor(theme.accent2,theme.bg);tft.drawString(currentPath,8,36,2);
 if(!sdReady){tft.setTextColor(TFT_ORANGE,0x0841);tft.drawString("Insert FAT32 SD card",8,80,2);return;}
 File d=SD.open(currentPath);if(!d||!d.isDirectory()){toast("Folder unavailable");home();return;}
 int y=60;File f=d.openNextFile();while(f&&y<218){String n=f.name();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);tft.fillRoundRect(6,y,308,31,4,theme.panel);tft.setTextColor(f.isDirectory()?theme.accent2:theme.text,theme.panel);tft.drawString((f.isDirectory()?"[DIR] ":"      ")+n,12,y+8,2);if(!f.isDirectory()){tft.setTextColor(theme.muted,theme.panel);tft.drawRightString(String((unsigned long)f.size())+" B",306,y+9,1);}y+=35;f.close();f=d.openNextFile();}f.close();d.close();tft.fillRect(0,224,320,16,theme.bar);tft.setTextColor(theme.text,theme.bar);tft.drawString("Tap item  |  Home",8,226,1);
}
static void appScreen(const String&n,const String&body,const String&btn){tft.fillScreen(theme.bg);header("SD App");tft.setTextColor(theme.accent2,theme.bg);tft.drawString(n,12,48,4);tft.setTextColor(theme.text,theme.bg);tft.drawString(body,12,102,2);tft.fillRoundRect(20,164,180,44,8,theme.accent);tft.setTextColor(TFT_WHITE,theme.accent);tft.drawCentreString(btn,110,178,2);tft.setTextColor(theme.muted,theme.bg);tft.drawString("Tap button or elsewhere to exit",12,218,1);}
// CYA2 compact bytecode runtime. Apps are binary packages loaded from SD;
// no app-specific code or assets are linked into the OS firmware.
#pragma pack(push,1)
struct CyaHeader { char magic[4]; uint16_t version,headerSize; uint32_t codeOffset,codeSize,stringOffset,stringSize,stackWords; };
struct CyaInstruction { uint8_t op,a; uint16_t b; int32_t imm; };
#pragma pack(pop)
enum CyaOpcode : uint8_t {
 CYA_END=0,CYA_PUSH=1,CYA_LOAD=2,CYA_STORE=3,CYA_ADD=4,CYA_SUB=5,CYA_MUL=6,CYA_DIV=7,
 CYA_MOD=8,CYA_EQ=9,CYA_LT=10,CYA_GT=11,CYA_JMP=12,CYA_JZ=13,CYA_DUP=14,CYA_DROP=15,
 CYA_CLEAR=16,CYA_PIXEL=17,CYA_LINE=18,CYA_FILLRECT=19,CYA_RECT=20,CYA_CIRCLE=21,
 CYA_TEXT=22,CYA_TOUCH=23,CYA_WAIT=24,CYA_TONE=25,CYA_RANDOM=26,CYA_TIME=27
};
static int32_t cyaStack[128],cyaVars[32];
static bool cyaPop(int32_t&v,int&sp){if(sp<=0)return false;v=cyaStack[--sp];return true;}
static bool cyaPush(int32_t v,int&sp,int cap){if(sp>=cap)return false;cyaStack[sp++]=v;return true;}
static bool cyaReadTouch(int&x,int&y,bool&down){
 down=touch.touched();if(!down)return false;TS_Point p=touch.getPoint();
 if(calibrated){x=(int)(tm.a*p.x+tm.b*p.y+tm.c);y=(int)(tm.d*p.x+tm.e*p.y+tm.f);}
 else{x=map(p.y,370,3825,0,W);y=map(p.x,330,3700,H,0);}
 x=constrain(x,0,W-1);y=constrain(y,0,H-1);return true;
}
static void runApp(const String&path){
 if(!safePath(path)||!path.endsWith(".cya")||!sdReady){toast("Invalid SD app");return;}
 File f=SD.open(path,FILE_READ);if(!f){toast("Cannot open app");return;}
 CyaHeader h;
 if(f.read((uint8_t*)&h,sizeof(h))!=sizeof(h)||memcmp(h.magic,"CYA2",4)||h.version!=2||h.headerSize!=sizeof(h)||
    !h.codeSize||h.codeSize>32768||h.codeSize%sizeof(CyaInstruction)||h.stringSize>8192||
    h.stackWords<8||h.stackWords>128||h.codeOffset<sizeof(h)||h.stringOffset<h.codeOffset+h.codeSize||
    h.stringOffset+h.stringSize>(uint32_t)f.size()){
   f.close();toast("Bad CYA2 package");return;
 }
 uint8_t* code=(uint8_t*)malloc(h.codeSize);char* strings=(char*)malloc(h.stringSize+1);
 if(!code||!strings){if(code)free(code);if(strings)free(strings);f.close();toast("Not enough RAM");return;}
 bool loaded=f.seek(h.codeOffset)&&f.read(code,h.codeSize)==h.codeSize&&f.seek(h.stringOffset)&&f.read((uint8_t*)strings,h.stringSize)==h.stringSize;
 f.close();if(!loaded){free(code);free(strings);toast("App read failed");return;}strings[h.stringSize]=0;
 const uint32_t count=h.codeSize/sizeof(CyaInstruction);uint32_t pc=0,wake=0,lastFrame=millis();int sp=0;bool running=true,downPrev=false;uint32_t holdStart=0;
 memset(cyaVars,0,sizeof(cyaVars));tft.fillScreen(TFT_BLACK);
 while(running){
  int tx=0,ty=0;bool down=false;cyaReadTouch(tx,ty,down);
  if(down&&tx<24&&ty<24){if(!holdStart)holdStart=millis();if(millis()-holdStart>1100)break;}else holdStart=0;
  if(millis()<wake){delay(3);continue;}
  bool pressed=down&&!downPrev;downPrev=down;
  cyaVars[0]=tx;cyaVars[1]=ty;cyaVars[2]=down?1:0;cyaVars[3]=pressed?1:0;
  uint32_t frameStart=millis();int budget=1600;
  while(running&&budget-->0&&pc<count){
   CyaInstruction in;memcpy(&in,code+pc*sizeof(in),sizeof(in));uint32_t here=pc++;
   int32_t a=0,b=0,c=0,d=0,e=0;
   switch(in.op){
    case CYA_END:running=false;break;
    case CYA_PUSH:if(!cyaPush(in.imm,sp,h.stackWords))running=false;break;
    case CYA_LOAD:if(in.a>=32||!cyaPush(cyaVars[in.a],sp,h.stackWords))running=false;break;
    case CYA_STORE:if(in.a>=32||!cyaPop(c,sp))running=false;else cyaVars[in.a]=c;break;
    case CYA_ADD:case CYA_SUB:case CYA_MUL:case CYA_DIV:case CYA_MOD:
    case CYA_EQ:case CYA_LT:case CYA_GT:
      if(!cyaPop(b,sp)||!cyaPop(a,sp)){running=false;break;}
      if(in.op==CYA_ADD)c=a+b;else if(in.op==CYA_SUB)c=a-b;else if(in.op==CYA_MUL)c=a*b;
      else if(in.op==CYA_DIV)c=b?a/b:0;else if(in.op==CYA_MOD)c=b?a%b:0;
      else if(in.op==CYA_EQ)c=a==b;else if(in.op==CYA_LT)c=a<b;else c=a>b;
      if(!cyaPush(c,sp,h.stackWords))running=false;break;
    case CYA_JMP:if(in.imm<0||(uint32_t)in.imm>=count)running=false;else pc=(uint32_t)in.imm;break;
    case CYA_JZ:if(!cyaPop(a,sp)){running=false;break;}if(!a){if(in.imm<0||(uint32_t)in.imm>=count)running=false;else pc=(uint32_t)in.imm;}break;
    case CYA_DUP:if(sp<=0||!cyaPush(cyaStack[sp-1],sp,h.stackWords))running=false;break;
    case CYA_DROP:if(!cyaPop(a,sp))running=false;break;
    case CYA_CLEAR:tft.fillScreen((uint16_t)in.imm);break;
    case CYA_PIXEL:if(!cyaPop(e,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;else tft.drawPixel(a,b,(uint16_t)e);break;
    case CYA_LINE:if(!cyaPop(e,sp)||!cyaPop(d,sp)||!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;else tft.drawLine(a,b,c,d,(uint16_t)e);break;
    case CYA_FILLRECT:case CYA_RECT:
      if(!cyaPop(e,sp)||!cyaPop(d,sp)||!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;
      else if(in.op==CYA_FILLRECT)tft.fillRect(a,b,c,d,(uint16_t)e);else tft.drawRect(a,b,c,d,(uint16_t)e);break;
    case CYA_CIRCLE:if(!cyaPop(d,sp)||!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;else tft.drawCircle(a,b,c,(uint16_t)d);break;
    case CYA_TEXT:
      if(!cyaPop(b,sp)||!cyaPop(a,sp)||in.imm<0||(uint32_t)in.imm>=h.stringSize)running=false;
      else {const char*q=strings+in.imm;size_t rem=h.stringSize-in.imm;if(!memchr(q,0,rem))running=false;else{tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawString(String(q),a,b,2);}}
      break;
    case CYA_TOUCH:for(int i=0;i<4;i++)if(!cyaPush(cyaVars[i],sp,h.stackWords))running=false;break;
    case CYA_WAIT:wake=millis()+(uint32_t)constrain(in.imm,1,60000);budget=0;break;
    case CYA_TONE:if(!cyaPop(b,sp)||!cyaPop(a,sp))running=false;else if(a>0)tone(26,constrain(a,50,4000),constrain(b,0,60000));else noTone(26);break;
    case CYA_RANDOM:if(!cyaPush(in.imm>0?random(in.imm):0,sp,h.stackWords))running=false;break;
    case CYA_TIME:if(!cyaPush((int32_t)millis(),sp,h.stackWords))running=false;break;
    default:running=false;break;
   }
   if(!running)break;
   if(pc>=count&&in.op!=CYA_JMP&&in.op!=CYA_JZ)running=false;
   (void)here;
  }
  uint32_t elapsed=millis()-frameStart;if(elapsed<16)delay(16-elapsed);
 }
 noTone(26);tft.fillScreen(TFT_BLACK);free(code);free(strings);home();
}
static void notes(){
 if(!sdReady){toast("SD required");return;}
 if(!SD.exists("/CYDOS"))SD.mkdir("/CYDOS");
 String note="";
 File old=SD.open("/CYDOS/notes.txt",FILE_READ);if(old){note=old.readString();old.close();note.trim();}
 const char* rows[3]={"QWERTYUIOP","ASDFGHJKL","ZXCVBNM"};
 const int starts[3]={4,20,54};
 const int counts[3]={10,9,7};
 const int bx[4]={8,91,166,241},bw[4]={78,70,70,70};
 const char* labels[4]={"SPACE","DEL","SAVE","EXIT"};
 bool done=false,redraw=true;
 while(!done){
  if(redraw){
   redraw=false;tft.fillScreen(theme.bg);header("Notepad");
   tft.fillRoundRect(6,38,308,54,5,theme.panel);tft.setTextColor(theme.text,theme.panel);
   String shown=note.length()>34?note.substring(note.length()-34):note;tft.drawString(shown,12,56,2);
   for(int row=0;row<3;row++)for(int i=0;i<counts[row];i++){int x=starts[row]+i*31,y=101+row*30;tft.fillRoundRect(x,y,28,25,3,theme.panel);tft.setTextColor(theme.text,theme.panel);tft.drawCentreString(String(rows[row][i]),x+14,y+5,2);}
   for(int i=0;i<4;i++){uint16_t col=i==2?theme.success:theme.panelEdge;tft.fillRoundRect(bx[i],198,bw[i],30,4,col);tft.setTextColor(TFT_WHITE,col);tft.drawCentreString(labels[i],bx[i]+bw[i]/2,207,2);}
  }
  int x,y;if(!getTouch(x,y)){delay(10);continue;}
  if(y>=198){if(x<88){if(note.length()<140)note+=" ";}else if(x<162){if(note.length())note.remove(note.length()-1);}else if(x<238){SD.remove("/CYDOS/notes.txt");File out=SD.open("/CYDOS/notes.txt",FILE_WRITE);if(out){out.print(note);out.close();toast("Note saved");}else toast("Save failed");done=true;}else done=true;redraw=true;}
  else if(y>=101&&y<191){int row=(y-101)/30;int idx=(x-starts[row])/31;if(x>=starts[row]&&x<starts[row]+counts[row]*31&&idx>=0&&idx<counts[row]&&note.length()<140){note+=rows[row][idx];redraw=true;}}
 }
 home();
}
static void calculator(){
 String display="0";float lhs=0;char pending=0;bool fresh=true,redraw=true;
 const char keys[4][4]={{'7','8','9','/'},{'4','5','6','*'},{'1','2','3','-'},{'C','0','=','+'}};
 while(true){
  if(redraw){
   redraw=false;tft.fillScreen(theme.bg);header("Calculator");
   tft.fillRoundRect(8,38,304,32,4,theme.panel);tft.setTextColor(theme.success,theme.panel);tft.drawRightString(display,302,45,4);
   for(int row=0;row<4;row++)for(int col=0;col<4;col++){int x=6+col*78,y=78+row*38;char k=keys[row][col];uint16_t color=(k=='+'||k=='-'||k=='*'||k=='/'||k=='=')?theme.accent:(k=='C'?theme.warning:theme.panelEdge);tft.fillRoundRect(x,y,72,34,4,color);tft.setTextColor(TFT_WHITE,color);tft.drawCentreString(String(k),x+36,y+8,2);}
  }
  int x,y;if(!getTouch(x,y)){delay(10);continue;}if(y<32){home();return;}if(y<78||y>=230)continue;
  int row=(y-78)/38,col=x/78;if(row<0||row>3||col<0||col>3)continue;char k=keys[row][col];
  if(k>='0'&&k<='9'){if(fresh||display=="0")display=String(k);else if(display.length()<10)display+=k;fresh=false;}
  else if(k=='C'){display="0";lhs=0;pending=0;fresh=true;}
  else if(k=='+'||k=='-'||k=='*'||k=='/'){lhs=display.toFloat();pending=k;fresh=true;}
  else if(k=='='&&pending){float rhs=display.toFloat(),v=rhs;if(pending=='+')v=lhs+rhs;else if(pending=='-')v=lhs-rhs;else if(pending=='*')v=lhs*rhs;else if(pending=='/')v=rhs==0?0:lhs/rhs;display=String(v,4);while(display.indexOf('.')>=0&&display.endsWith("0"))display.remove(display.length()-1);if(display.endsWith("."))display.remove(display.length()-1);pending=0;fresh=true;}
  redraw=true;
 }
}
static void settings(){
 tft.fillScreen(theme.bg);header("Customize");
 tft.setTextColor(theme.text,theme.bg);tft.drawString("Appearance",12,43,2);
 tft.fillRoundRect(10,66,300,42,6,theme.panel);tft.setTextColor(theme.text,theme.panel);tft.drawString("Theme",20,79,2);tft.setTextColor(theme.accent2,theme.panel);tft.drawRightString(themeNames[themeId],298,79,2);
 tft.fillRoundRect(10,116,145,34,6,theme.accent);tft.setTextColor(TFT_WHITE,theme.accent);tft.drawCentreString("NEXT THEME",82,126,2);
 tft.fillRoundRect(165,116,145,34,6,theme.panelEdge);tft.drawCentreString("CALIBRATE",237,126,2);
 tft.setTextColor(theme.muted,theme.bg);tft.drawString(String("SD card: ")+(sdReady?"Ready":"Not found"),12,166,2);
 tft.fillRoundRect(165,190,145,34,6,theme.panelEdge);tft.setTextColor(theme.text,theme.panelEdge);tft.drawCentreString("HOME",237,200,2);
 uint32_t st=millis();while(millis()-st<30000){int x,y;if(getTouch(x,y)){if(y>=116&&y<155&&x<160){themeId=(themeId+1)%3;applyTheme();saveTheme();home();return;}if(y>=116&&y<155&&x>=160){if(calibrate())toast("Touch saved");else toast("Calibration cancelled");home();return;}if(y>=185){home();return;}}delay(10);}home();
}
static void ui(){
 int x,y;if(!getTouch(x,y))return;
 if(fileView){if(y<52&&x<90){if(currentPath!="/"){int k=currentPath.lastIndexOf('/');currentPath=k<=0?"/":currentPath.substring(0,k);files();}else home();return;}
  if(y>=60&&y<220){int row=(y-60)/35;File d=SD.open(currentPath);if(!d)return;File f=d.openNextFile();for(int i=0;f&&i<row;i++){f.close();f=d.openNextFile();}if(f){String n=f.name();bool dir=f.isDirectory();f.close();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);if(dir){currentPath+=(currentPath=="/"?"":"/")+n;files();}else if(n.endsWith(".cya"))runApp(currentPath+(currentPath=="/"?"":"/")+n);else toast("File: "+n);}d.close();}return;}
 if(y>=62&&y<135){if(x<108)notes();else if(x<212){currentPath="/";files();}else calculator();}
 else if(y>=145&&y<220){if(x<160){currentPath="/APPS";if(!sdReady||!SD.exists("/APPS"))toast("Create /APPS on SD");else files();}else settings();}
}
static bool recvExact(uint8_t*b,size_t n,uint32_t timeout=30000){size_t got=0;uint32_t last=millis();while(got<n&&millis()-last<timeout){int a=Serial.available();if(a>0){size_t take=min((size_t)a,n-got);size_t r=Serial.readBytes((char*)b+got,take);got+=r;last=millis();}else delay(1);}return got==n;}
static void reply(const String&s){Serial.println(s);}
static void serialService(){
 if(!Serial.available())return;String line=Serial.readStringUntil('\n');line.trim();
 if(line=="CYDOS HELLO"){reply("CYDOS/1 READY");return;}if(line=="PING"){reply("PONG");return;}
 if(line=="INFO"){reply("CYDOS/1 SD="+String(sdReady?"1":"0")+" SCREEN=320x240");return;}
 if(line.startsWith("LIST ")){String p=line.substring(5);if(!safePath(p)||!sdReady){reply("ERR PATH_OR_SD");return;}File d=SD.open(p);if(!d||!d.isDirectory()){reply("ERR NOT_DIR");return;}File f=d.openNextFile();while(f){String n=f.name();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);Serial.print(f.isDirectory()?"D\t":"F\t");Serial.print(n);Serial.print("\t");Serial.println((unsigned long)f.size());f.close();f=d.openNextFile();}f.close();d.close();reply(".");return;}
 if(line.startsWith("GET ")){String p=line.substring(4);if(!safePath(p)||!sdReady){reply("ERR PATH_OR_SD");return;}File f=SD.open(p,FILE_READ);if(!f||f.isDirectory()){reply("ERR NOT_FILE");return;}size_t sz=f.size();Serial.print("DATA ");Serial.println((unsigned long)sz);uint8_t b[512];while(f.available()){size_t n=f.read(b,sizeof(b));if(n)Serial.write(b,n);else break;}f.close();Serial.print("DONE\n");return;}
 if(line.startsWith("PUT ")){int k=line.lastIndexOf(' ');if(k<5){reply("ERR SYNTAX");return;}String p=line.substring(4,k);size_t sz=(size_t)line.substring(k+1).toInt();if(!safePath(p)||!sdReady||sz>8*1024*1024){reply("ERR PATH_OR_SIZE");return;}String tmp=p+".part";File f=SD.open(tmp,FILE_WRITE);if(!f){reply("ERR OPEN");return;}reply("READY");uint8_t b[512];size_t left=sz;bool ok=true;while(left){size_t n=min(left,sizeof(b));if(!recvExact(b,n)){ok=false;break;}if(f.write(b,n)!=n){ok=false;break;}left-=n;}f.flush();f.close();if(ok){if(SD.exists(p))SD.remove(p);reply(SD.rename(tmp,p)?"OK":"ERR RENAME");}else{SD.remove(tmp);reply("ERR TIMEOUT");}return;}
 if(line.startsWith("MKDIR ")){String p=line.substring(6);reply(safePath(p)&&sdReady&&SD.mkdir(p)?"OK":"ERR MKDIR");return;}
 if(line.startsWith("DELETE ")){String p=line.substring(7);reply(safePath(p)&&sdReady&&SD.remove(p)?"OK":"ERR DELETE");return;}
 if(line=="CALIBRATE"){bool ok=calibrate();home();reply(ok?"OK":"ERR CALIBRATION");return;}
 if(line=="HELP"){reply("CYDOS HELLO | INFO | PING | LIST path | GET path | PUT path size | MKDIR path | DELETE path | CALIBRATE");return;}reply("ERR UNKNOWN_COMMAND");
}
void setup(){
 Serial.begin(115200);Serial.setTimeout(50);loadTheme();SPI.begin(14,12,13,15);tft.init();tft.setRotation(1);tft.fillScreen(TFT_BLACK);pinMode(27,OUTPUT);digitalWrite(27,HIGH);touch.begin(SPI);touch.setRotation(1);loadCal();
 sdSPI.begin(SD_SCK,SD_MISO,SD_MOSI,SD_CS);sdReady=SD.begin(SD_CS,sdSPI,16000000);if(sdReady&&!SD.exists("/APPS"))SD.mkdir("/APPS");home();if(!calibrated)toast("Open Setup to calibrate touch");
}
void loop(){serialService();ui();if(toastUntil&&millis()<toastUntil){tft.fillRoundRect(30,194,260,25,6,TFT_DARKGREY);tft.setTextColor(TFT_WHITE,TFT_DARKGREY);tft.drawCentreString(toastText,160,200,2);}else if(toastUntil){toastUntil=0;home();}delay(8);}
