#include <Arduino.h>
#include <string.h>
#include <math.h>
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <Preferences.h>
#include <WiFi.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Bluepad32.h>
#include "esp_app_desc.h"

static constexpr int CYD_TOUCH_CS=33, TOUCH_IRQ=36, SD_CS=5;
static constexpr int SD_SCK=18, SD_MISO=19, SD_MOSI=23;
static constexpr int W=320, H=240;
TFT_eSPI tft;
XPT2046_Touchscreen touch(CYD_TOUCH_CS,TOUCH_IRQ);
SPIClass sdSPI(HSPI);
Preferences prefs;
static ControllerPtr gamepadSlots[BP32_MAX_GAMEPADS]={};
static void gamepadConnected(ControllerPtr ctl){for(int i=0;i<BP32_MAX_GAMEPADS;i++)if(!gamepadSlots[i]){gamepadSlots[i]=ctl;break;}}
static void gamepadDisconnected(ControllerPtr ctl){for(int i=0;i<BP32_MAX_GAMEPADS;i++)if(gamepadSlots[i]==ctl){gamepadSlots[i]=nullptr;break;}}
static void gamepadUpdate(){BP32.update();}
struct Palette { uint16_t bg,panel,panelEdge,bar,text,muted,accent,accent2,tile,success,warning; };
static Palette theme={0xC618,0xEF7D,0x8410,0x001F,0x0000,0x4208,0x001F,0x5D7F,0xFFFF,0x07E0,0xFBE0};
bool sdReady=false, calibrated=false, fileView=false;
String currentPath="/", toastText;
static int fileScroll=0;
static bool wifiGoHome=false;
static bool bootWasDown=false,bootHomeRequested=false;
static void pollBootButton(){bool down=digitalRead(0)==LOW;if(down&&!bootWasDown)bootHomeRequested=true;bootWasDown=down;}
static String wifiSsid[12];static int wifiAuth[12],wifiRssi[12],wifiCount=0,wifiScroll=0;
uint32_t toastUntil=0;
struct Affine {float a,b,c,d,e,f;} tm;

static bool safePath(String p){return p.startsWith("/")&&p.length()<=180&&p.indexOf("..")<0&&p.indexOf('\\')<0;}
static void toast(const String&s){toastText=s;toastUntil=millis()+1800;}
static void header(const String&s){tft.fillRect(0,0,W,30,theme.bar);tft.setTextColor(theme.text,theme.bar);tft.drawString(fileView?"< BACK":"CYD-OS",8,8,2);tft.setTextColor(theme.accent2,theme.bar);tft.drawRightString(s,W-8,8,2);}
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
// A firmware version change invalidates the old affine transform; calibration is required before Home.
static void forceCalibrationForNewVersion(){
 const esp_app_desc_t* app=esp_app_get_description();
 const String version=String(app->version);
 prefs.begin("cydos",false);
 String previous=prefs.getString("cal_version","");
 bool newVersion=previous!=version;
 if(newVersion){prefs.putBool("cal",false);prefs.remove("a");prefs.remove("b");prefs.remove("c");prefs.remove("d");prefs.remove("e");prefs.remove("f");}
 prefs.end();
 if(!newVersion)return;
 calibrated=false;
 for(;;){
  if(calibrate())break;
  tft.fillScreen(TFT_BLACK);header("Calibration required");
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.drawCentreString("Touch was not detected.",160,88,2);
  tft.drawCentreString("Tap the screen to retry.",160,116,2);
  tft.drawCentreString("Calibration is required",160,144,2);
  tft.drawCentreString("for this OS version.",160,166,2);
  delay(700);
 }
 prefs.begin("cydos",false);prefs.putString("cal_version",version);prefs.end();
}
static void tile(int x,int y,const char*g,const char*l,uint16_t c){tft.fillRoundRect(x,y,88,70,9,theme.tile);tft.drawRoundRect(x,y,88,70,9,theme.panelEdge);tft.fillRoundRect(x+27,y+7,34,32,7,c);tft.setTextColor(TFT_WHITE,c);tft.drawCentreString(g,x+44,y+14,2);tft.setTextColor(theme.text,theme.tile);tft.drawCentreString(l,x+44,y+47,2);}
static void home(){fileView=false;fileScroll=0;tft.fillScreen(theme.bg);header("Personal");tft.setTextColor(theme.muted,theme.bg);tft.drawString("Your pocket computer",10,38,2);
 tile(65,92,"APP","Apps",0x780F);tile(167,92,"SET","Settings",0x7BEF);
 tft.setTextColor(theme.muted,theme.bg);tft.drawCentreString("Apps are loaded from the SD card",160,178,2);tft.drawCentreString("Transfer packages with the PC tool",160,198,1);
 tft.fillRect(0,226,320,14,theme.bar);tft.setTextColor(sdReady?theme.success:theme.warning,theme.bar);tft.drawString(sdReady?"SD READY":"NO SD CARD",8,227,1);tft.setTextColor(theme.muted,theme.bar);tft.drawCentreString(WiFi.status()==WL_CONNECTED?"WIFI CONNECTED":"WIFI OFFLINE",166,227,1);tft.drawRightString("USB",312,227,1);}
static void files(){
 fileView=true;tft.fillScreen(theme.bg);header(currentPath=="/APPS"?"Apps":"SD Card");tft.setTextColor(theme.accent2,theme.bg);tft.drawString(currentPath,8,36,2);
 if(!sdReady){tft.setTextColor(TFT_ORANGE,0x0841);tft.drawString("Insert FAT32 SD card",8,80,2);return;}
 File d=SD.open(currentPath);if(!d||!d.isDirectory()){toast("Folder unavailable");home();return;}
 int total=0;File f=d.openNextFile();while(f){total++;f.close();f=d.openNextFile();}d.close();
 int maxScroll=max(0,total-4);if(fileScroll>maxScroll)fileScroll=maxScroll;if(fileScroll<0)fileScroll=0;
 d=SD.open(currentPath);if(!d||!d.isDirectory())return;f=d.openNextFile();int index=0,visible=0;
 while(f&&visible<4){if(index++<fileScroll){f.close();f=d.openNextFile();continue;}
  String n=f.name();bool isDir=f.isDirectory();unsigned long size=f.size();f.close();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);
  int y=57+visible*38;tft.fillRoundRect(6,y,308,33,4,theme.panel);tft.setTextColor(isDir?theme.accent2:theme.text,theme.panel);
  String label=(isDir?"[DIR] ":"")+n;if(label.length()>24)label=label.substring(0,23)+"…";tft.drawString(label,12,y+9,2);
  if(!isDir){tft.setTextColor(theme.muted,theme.panel);tft.drawRightString(String(size)+" B",306,y+10,1);}visible++;f=d.openNextFile();
 }
 if(f)f.close();d.close();
 tft.fillRect(0,213,320,27,theme.bar);tft.setTextColor(theme.text,theme.bar);
 tft.drawCentreString(fileScroll>0?"< PREV":"",76,220,1);tft.drawCentreString(String(total?fileScroll+1:0)+"-"+String(min(total,fileScroll+4))+" / "+String(total),160,220,1);
 tft.drawCentreString(fileScroll<maxScroll?"NEXT >":"",244,220,1);
}
static void appScreen(const String&n,const String&body,const String&btn){tft.fillScreen(theme.bg);header("SD App");tft.setTextColor(theme.accent2,theme.bg);tft.drawString(n,12,48,4);tft.setTextColor(theme.text,theme.bg);tft.drawString(body,12,102,2);tft.fillRoundRect(20,164,180,44,8,theme.accent);tft.setTextColor(TFT_WHITE,theme.accent);tft.drawCentreString(btn,110,178,2);tft.setTextColor(theme.muted,theme.bg);tft.drawString("Tap button or elsewhere to exit",12,218,1);}
// CYA2 compact bytecode runtime. Apps are binary packages loaded from SD;
// no app-specific code or assets are linked into the OS firmware.
#pragma pack(push,1)
struct CyaHeader { char magic[4]; uint16_t version,headerSize; uint32_t codeOffset,codeSize,stringOffset,stringSize,stackWords; };
struct CyaHeaderV3 { CyaHeader base; uint32_t instructionBudget,flags; };
struct CyaInstruction { uint8_t op,a; uint16_t b; int32_t imm; };
static constexpr uint32_t CYA_FLAG_FASTDRAW=1u, CYA_FLAG_UNCAPPED=2u;
static constexpr uint32_t CYA_MAX_INSTRUCTION_BUDGET=12000u;
#pragma pack(pop)
enum CyaOpcode : uint8_t {
 CYA_END=0,CYA_PUSH=1,CYA_LOAD=2,CYA_STORE=3,CYA_ADD=4,CYA_SUB=5,CYA_MUL=6,CYA_DIV=7,
  CYA_MOD=8,CYA_EQ=9,CYA_LT=10,CYA_GT=11,CYA_JMP=12,CYA_JZ=13,CYA_DUP=14,CYA_DROP=15,
  CYA_CLEAR=16,CYA_PIXEL=17,CYA_LINE=18,CYA_FILLRECT=19,CYA_RECT=20,CYA_CIRCLE=21,
  CYA_TEXT=22,CYA_TOUCH=23,CYA_WAIT=24,CYA_TONE=25,CYA_RANDOM=26,CYA_TIME=27,
  CYA_RESERVED_28=28,CYA_RESERVED_29=29,CYA_RESERVED_30=30,CYA_RESERVED_31=31,CYA_RESERVED_32=32,CYA_GLYPHTEXT=33,CYA_RESERVED_34=34,
  CYA_FILEOPEN=35,CYA_FILEREAD=36,CYA_FILEWRITE=37,CYA_FILECLOSE=38,CYA_FILESIZE=39,CYA_FILESEEK=40,CYA_FILEEXISTS=41,CYA_FILEDELETE=42,CYA_FILEMKDIR=43,CYA_FILEFLUSH=44,
  CYA_CANVASCLEAR=45,CYA_CANVASLINE=46,CYA_CANVASDRAW=47,CYA_BMPSAVE=48,CYA_BMPOPEN=49,
  CYA_RESERVED_50=50,CYA_RESERVED_51=51,CYA_RESERVED_52=52,CYA_RESERVED_53=53,CYA_RESERVED_54=54,CYA_RESERVED_55=55,CYA_RESERVED_56=56,CYA_RESERVED_57=57,CYA_RESERVED_58=58,CYA_RESERVED_59=59,CYA_RESERVED_60=60,CYA_RESERVED_61=61,CYA_RESERVED_62=62,CYA_RESERVED_63=63,CYA_RESERVED_64=64,CYA_RESERVED_65=65,CYA_KEYBOARD=66,CYA_GAMEPAD=67,
 CYA_MAPRESET=68,CYA_MAPLINE=69,CYA_MAPDRAW=70,CYA_MAPSAVE=71,CYA_MAPLOAD=72,CYA_MODE7=73,CYA_MODE7DRIVE=74,CYA_MODE7RESET=75
};
static int32_t cyaStack[128],cyaVars[32];
static File cyaAppFile;
static bool cyaAppFileOpen=false;
static uint32_t cyaBytesWritten=0;
static uint16_t* paintCanvas=nullptr;
static bool paintCanvasEnsure(){if(paintCanvas)return true;paintCanvas=(uint16_t*)malloc(320u*176u*sizeof(uint16_t));return paintCanvas!=nullptr;}
static constexpr uint32_t CYA_WRITE_BUDGET=512u*1024u;
static bool cyaPop(int32_t&v,int&sp){if(sp<=0)return false;v=cyaStack[--sp];return true;}
static bool cyaPush(int32_t v,int&sp,int cap){if(sp>=cap)return false;cyaStack[sp++]=v;return true;}
static int32_t cyaArithmetic(uint8_t op,int32_t a,int32_t b){
 int64_t r=0;
 if(op==CYA_ADD)r=(int64_t)a+b;
 else if(op==CYA_SUB)r=(int64_t)a-b;
 else if(op==CYA_MUL)r=(int64_t)a*b;
 else if(op==CYA_DIV)r=(b==0)?0:((int64_t)a/b);
 else if(op==CYA_MOD)r=(b==0)?0:((a==INT32_MIN&&b==-1)?0:(a%b));
 else if(op==CYA_EQ)return a==b;
 else if(op==CYA_LT)return a<b;
 else if(op==CYA_GT)return a>b;
 if(r>INT32_MAX)return INT32_MAX;
 if(r<INT32_MIN)return INT32_MIN;
 return (int32_t)r;
}
static bool cyaReadTouch(int&x,int&y,bool&down){
 down=touch.touched();if(!down)return false;TS_Point p=touch.getPoint();
 if(calibrated){x=(int)(tm.a*p.x+tm.b*p.y+tm.c);y=(int)(tm.d*p.x+tm.e*p.y+tm.f);}
 else{x=map(p.y,370,3825,0,W);y=map(p.x,330,3700,H,0);}
 x=constrain(x,0,W-1);y=constrain(y,0,H-1);return true;
}

// Shared on-screen text keyboard. Apps call: keyboard "/DATA/INPUT.TXT".
// The selected file is the exchange buffer, so apps share one keyboard UI.
static void keyboardKey(int x,int y,int w,int h,const String&label,uint16_t fill){
 tft.fillRoundRect(x,y,w,h,4,fill);tft.drawRoundRect(x,y,w,h,4,TFT_WHITE);tft.setTextColor(TFT_WHITE,fill);tft.drawCentreString(label,x+w/2,y+(h-16)/2,2);}
static void keyboardDraw(const String&value,bool shift,bool numbers){
 tft.fillScreen(TFT_BLACK);tft.setTextColor(TFT_CYAN,TFT_BLACK);tft.drawString(numbers?"CYD-OS KEYBOARD 123":"CYD-OS KEYBOARD ABC",8,5,2);
 tft.fillRoundRect(7,29,306,37,4,TFT_DARKGREY);tft.drawRoundRect(7,29,306,37,4,TFT_WHITE);tft.setTextColor(TFT_WHITE,TFT_DARKGREY);String shown=value;if(shown.length()>24)shown=shown.substring(shown.length()-24);tft.drawString(shown,13,40,2);
 if(numbers){
  const char*r0="1234567890",*r1="@#$%&*()-",*r2="+=!?/:;";
  for(int i=0;i<10;i++)keyboardKey(7+i*31,77,29,29,String(r0[i]),TFT_DARKGREY);
  for(int i=0;i<9;i++)keyboardKey(23+i*31,111,29,29,String(r1[i]),TFT_DARKGREY);
  keyboardKey(7,145,49,29,"ABC",TFT_BLUE);for(int i=0;i<7;i++)keyboardKey(59+i*29,145,27,29,String(r2[i]),TFT_DARKGREY);keyboardKey(264,145,49,29,"BKSP",TFT_RED);
 }else{
  const char*r0="qwertyuiop",*r1="asdfghjkl",*r2="zxcvbnm";
  for(int i=0;i<10;i++){String k=String(r0[i]);if(shift)k.toUpperCase();keyboardKey(7+i*31,77,29,29,k,TFT_DARKGREY);}
  for(int i=0;i<9;i++){String k=String(r1[i]);if(shift)k.toUpperCase();keyboardKey(23+i*31,111,29,29,k,TFT_DARKGREY);}
  keyboardKey(7,145,49,29,"123",TFT_BLUE);for(int i=0;i<7;i++){String k=String(r2[i]);if(shift)k.toUpperCase();keyboardKey(59+i*29,145,27,29,k,TFT_DARKGREY);}keyboardKey(264,145,49,29,"BKSP",TFT_RED);
 }
 keyboardKey(7,185,145,43,"SPACE",TFT_BLUE);keyboardKey(156,185,34,43,".",TFT_DARKGREY);keyboardKey(194,185,34,43,"-",TFT_DARKGREY);keyboardKey(232,185,39,43,"NO",TFT_RED);keyboardKey(275,185,38,43,"OK",TFT_GREEN);
}
static bool osKeyboard(const char*path){
 if(!sdReady||!path||!safePath(String(path))||String(path)=="/")return false;String target(path),value;
 if(SD.exists(target)){File in=SD.open(target,FILE_READ);if(!in||in.isDirectory()){if(in)in.close();return false;}if(in.size()>120){in.close();return false;}while(in.available()&&value.length()<120)value+=(char)in.read();in.close();}
 bool shift=false,numbers=false,wasDown=false;uint32_t exitStart=0;keyboardDraw(value,shift,numbers);while(touch.touched())delay(8);
 for(;;){pollBootButton();if(bootHomeRequested)return false;int x=0,y=0;bool down=false;cyaReadTouch(x,y,down);if(down&&x<24&&y<24){if(!exitStart)exitStart=millis();if(millis()-exitStart>1100)return false;}else exitStart=0;if(down&&!wasDown){bool redraw=true;
  if(y>=77&&y<106&&x>=7&&x<317){int i=(x-7)/31;if(i>=0&&i<10&&value.length()<120){const char*keys=numbers?"1234567890":"qwertyuiop";char c=keys[i];value+=(char)(!numbers&&shift?toupper(c):c);shift=false;}}
  else if(y>=111&&y<140&&x>=23&&x<302){int i=(x-23)/31;if(i>=0&&i<9&&value.length()<120){const char*keys=numbers?"@#$%&*()-":"asdfghjkl";value+=keys[i];shift=false;}}
  else if(y>=145&&y<174){if(x<56){if(numbers){numbers=false;shift=false;}else numbers=true;}else if(x>=59&&x<262){int i=(x-59)/29;if(i>=0&&i<7&&value.length()<120){const char*keys=numbers?"+=!?/:;":"zxcvbnm";char c=keys[i];value+=(char)(!numbers&&shift?toupper(c):c);shift=false;}}else if(x>=264&&value.length())value.remove(value.length()-1);}
  else if(y>=185&&y<229){if(x<153&&value.length()<120)value+=' ';else if(x>=156&&x<192&&value.length()<120)value+='.';else if(x>=194&&x<230&&value.length()<120)value+='-';else if(x>=232&&x<272)return false;else if(x>=275){if(!SD.exists("/DATA"))SD.mkdir("/DATA");if(SD.exists(target)&&!SD.remove(target))return false;File out=SD.open(target,FILE_WRITE);if(!out)return false;bool ok=out.write((const uint8_t*)value.c_str(),value.length())==value.length();out.flush();out.close();return ok;}}
  else redraw=false;if(redraw)keyboardDraw(value,shift,numbers);
 }wasDown=down;delay(12);}
}
static void paintCanvasClear(uint16_t color){if(!paintCanvasEnsure())return;for(size_t i=0;i<320u*176u;i++)paintCanvas[i]=color;}
static void paintCanvasLine(int x0,int y0,int x1,int y1,uint16_t color){
 if(!paintCanvasEnsure())return;
 y0-=64;y1-=64;
 int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;
 for(;;){if(x0>=0&&x0<320&&y0>=0&&y0<176)paintCanvas[(size_t)y0*320u+(size_t)x0]=color;
  if(x0==x1&&y0==y1)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}
 }
}
static uint16_t paintLE16(const uint8_t*p){return (uint16_t)p[0]|((uint16_t)p[1]<<8);}
static uint32_t paintLE32(const uint8_t*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static void paintPut16(uint8_t*p,uint16_t v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
static void paintPut32(uint8_t*p,uint32_t v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);p[2]=(uint8_t)(v>>16);p[3]=(uint8_t)(v>>24);}
static bool paintBmpSave(const char*path){
 if(!path||!safePath(String(path))||!sdReady||!paintCanvasEnsure())return false;String p(path);if(SD.exists(p)&&!SD.remove(p))return false;
 File f=SD.open(p,FILE_WRITE);if(!f)return false;
 uint8_t h[54]={0};h[0]='B';h[1]='M';paintPut32(h+2,54u+320u*176u*3u);paintPut32(h+10,54);paintPut32(h+14,40);paintPut32(h+18,320);paintPut32(h+22,176);paintPut16(h+26,1);paintPut16(h+28,24);paintPut32(h+34,320u*176u*3u);paintPut32(h+38,2835);paintPut32(h+42,2835);
 bool ok=f.write(h,sizeof(h))==sizeof(h);uint8_t row[960];
 for(int y=175;ok&&y>=0;y--){for(int x=0;x<320;x++){uint16_t c=paintCanvas[(size_t)y*320u+(size_t)x];uint8_t r=(uint8_t)(((c>>11)&31)*255/31),g=(uint8_t)(((c>>5)&63)*255/63),b=(uint8_t)((c&31)*255/31);row[x*3]=b;row[x*3+1]=g;row[x*3+2]=r;}if(f.write(row,sizeof(row))!=sizeof(row))ok=false;}
 f.flush();f.close();if(!ok)SD.remove(p);return ok;
}
static bool paintBmpOpen(const char*path){
 if(!path||!safePath(String(path))||!sdReady||!paintCanvasEnsure())return false;File f=SD.open(String(path),FILE_READ);if(!f||f.isDirectory()){if(f)f.close();return false;}
 uint8_t h[54];bool ok=f.read(h,sizeof(h))==sizeof(h)&&h[0]=='B'&&h[1]=='M';
 uint32_t offset=ok?paintLE32(h+10):0,dib=ok?paintLE32(h+14):0;
 int32_t width=ok?(int32_t)paintLE32(h+18):0,height=ok?(int32_t)paintLE32(h+22):0;
 uint16_t planes=ok?paintLE16(h+26):0,bpp=ok?paintLE16(h+28):0;uint32_t compression=ok?paintLE32(h+30):1;
 if(!ok||dib<40||width!=320||(height!=176&&height!=-176)||planes!=1||bpp!=24||compression!=0||offset<54||(uint64_t)offset+960u*176u>f.size())ok=false;
 uint8_t row[960];if(ok&&!f.seek(offset))ok=false;
 for(int rowNo=0;ok&&rowNo<176;rowNo++){if(f.read(row,sizeof(row))!=sizeof(row)){ok=false;break;}int y=height>0?175-rowNo:rowNo;
  for(int x=0;x<320;x++){uint8_t b=row[x*3],g=row[x*3+1],r=row[x*3+2];paintCanvas[(size_t)y*320u+(size_t)x]=(uint16_t)(((r>>3)<<11)|((g>>2)<<5)|(b>>3));}
 }
 f.close();return ok;
}


 // Generic 128x128 RGB565 world-map and Mode 7 ground renderer. Apps remain
 // ordinary SD-hosted CYA bytecode; these are reusable graphics/game primitives.
 static constexpr int M7_SIZE=128;
 static constexpr uint16_t M7_GRASS_A=0x2E66, M7_GRASS_B=0x36A8;
 static constexpr uint16_t M7_ROAD=0x632C, M7_EDGE=0xFFE0;
 static uint16_t* m7Map=nullptr;
 static float m7CarX=64.0f,m7CarY=64.0f,m7Heading=0.0f,m7Speed=0.0f;
 static uint32_t m7LastDrive=0;
 static uint16_t m7MapRow[160];
 static uint16_t m7FrameRow[320];

 static bool m7Ensure(){
  if(m7Map)return true;
  m7Map=(uint16_t*)malloc(M7_SIZE*M7_SIZE*sizeof(uint16_t));
  return m7Map!=nullptr;
 }
 static void m7MapReset(){
  if(!m7Ensure())return;
  for(int y=0;y<M7_SIZE;y++)for(int x=0;x<M7_SIZE;x++)
   m7Map[y*M7_SIZE+x]=(((x>>3)^(y>>3))&1)?M7_GRASS_A:M7_GRASS_B;
  m7CarX=64.0f;m7CarY=64.0f;m7Heading=0.0f;m7Speed=0.0f;m7LastDrive=millis();
 }
 static void m7Stamp(int cx,int cy,int radius){
  if(!m7Map)return;
  int r2=radius*radius,inner=max(0,radius-2);inner*=inner;
  for(int y=-radius;y<=radius;y++)for(int x=-radius;x<=radius;x++){
   int d=x*x+y*y;if(d>r2)continue;
   int px=cx+x,py=cy+y;if(px<0||px>=M7_SIZE||py<0||py>=M7_SIZE)continue;
   m7Map[py*M7_SIZE+px]=(d>inner)?M7_EDGE:M7_ROAD;
  }
 }
 static void m7MapLine(int x0,int y0,int x1,int y1,int width){
  if(!m7Ensure())return;
  x0=constrain(x0,0,127);x1=constrain(x1,0,127);y0=constrain(y0,0,127);y1=constrain(y1,0,127);
  int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;
  int radius=constrain(width,3,24)/2;
  for(;;){m7Stamp(x0,y0,radius);if(x0==x1&&y0==y1)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}
 }
 static bool m7MapSave(const char*path){
  if(!path||!sdReady||!m7Map||!safePath(String(path)))return false;
  if(!SD.exists("/DATA")&&!SD.mkdir("/DATA"))return false;
  String p(path);if(SD.exists(p)&&!SD.remove(p))return false;
  File f=SD.open(p,FILE_WRITE);if(!f)return false;
  const uint8_t header[8]={'T','R','K','1',128,0,128,0};
  bool ok=f.write(header,sizeof(header))==sizeof(header)&&f.write((const uint8_t*)m7Map,M7_SIZE*M7_SIZE*2u)==M7_SIZE*M7_SIZE*2u;
  f.flush();f.close();if(!ok)SD.remove(p);return ok;
 }
 static bool m7MapLoad(const char*path){
  if(!path||!sdReady||!safePath(String(path)))return false;
  File f=SD.open(String(path),FILE_READ);if(!f||f.isDirectory()){if(f)f.close();return false;}
  uint8_t h[8];bool ok=f.read(h,sizeof(h))==sizeof(h)&&memcmp(h,"TRK1",4)==0&&h[4]==128&&h[5]==0&&h[6]==128&&h[7]==0&&f.size()==8u+M7_SIZE*M7_SIZE*2u;
  if(ok&&!m7Ensure())ok=false;
  if(ok)ok=f.read((uint8_t*)m7Map,M7_SIZE*M7_SIZE*2u)==M7_SIZE*M7_SIZE*2u;
  f.close();if(ok){m7CarX=64.0f;m7CarY=64.0f;m7Heading=0.0f;m7Speed=0.0f;m7LastDrive=millis();}
  return ok;
 }
 static void m7MapDraw(int x,int y,int size){
  if(!m7Ensure())return;
  size=constrain(size,32,160);x=constrain(x,0,320-size);y=constrain(y,30,240-size);
  for(int row=0;row<size;row++){
   int sy=row*M7_SIZE/size;
   for(int col=0;col<size;col++){
    int sx=col*M7_SIZE/size;uint16_t c=m7Map[sy*M7_SIZE+sx];
    int carx=(int)m7CarX,cary=(int)m7CarY;
    if((abs(sx-carx)<=1&&abs(sy-cary)<=3)||(abs(sy-cary)<=1&&abs(sx-carx)<=3))c=TFT_RED;
    m7MapRow[col]=c;
   }
   tft.pushImage(x,y+row,size,1,m7MapRow);
  }
  tft.drawRect(x-1,y-1,size+2,size+2,TFT_WHITE);
 }
 static bool m7OnRoad(float x,float y){
  int ix=(int)floorf(x+0.5f),iy=(int)floorf(y+0.5f);
  if(ix<0||ix>=M7_SIZE||iy<0||iy>=M7_SIZE)return false;
  uint16_t c=m7Map[iy*M7_SIZE+ix];return c==M7_ROAD||c==M7_EDGE;
 }
 static void m7Drive(int steer,int throttleValue,int brakeValue){
  if(!m7Ensure())return;
  uint32_t now=millis();float dt=m7LastDrive?(now-m7LastDrive)*0.001f:0.016f;m7LastDrive=now;
  dt=constrain(dt,0.001f,0.05f);
  float throttle=constrain(throttleValue,0,1023)/1023.0f;
  float brake=constrain(brakeValue,0,1023)/1023.0f;
  m7Speed+=throttle*34.0f*dt;m7Speed-=brake*76.0f*dt;
  if(!throttle&&!brake)m7Speed-=7.0f*dt;
  m7Speed=constrain(m7Speed,0.0f,42.0f);
  float turn=(constrain(steer,-512,512)/512.0f)*(0.30f+m7Speed*0.047f);
  m7Heading+=turn*dt;
  const float fx=sinf(m7Heading),fy=-cosf(m7Heading);
  float nx=m7CarX+fx*m7Speed*dt,ny=m7CarY+fy*m7Speed*dt;
  if(m7OnRoad(nx,ny)){m7CarX=nx;m7CarY=ny;}
  else {m7Speed=max(0.0f,m7Speed-28.0f*dt);m7CarX+=fx*m7Speed*dt*0.2f;m7CarY+=fy*m7Speed*dt*0.2f;}
 }
 static void m7Render(){
  if(!m7Ensure())return;
  const int horizon=66;const float focal=104.0f,cameraHeight=7.8f;
  float fx=sinf(m7Heading),fy=-cosf(m7Heading),rx=cosf(m7Heading),ry=sinf(m7Heading);
  tft.fillScreen(0x4D7F);
  tft.fillRect(0,horizon,320,240-horizon,0x2E66);
  tft.startWrite();
  for(int sy=horizon+1;sy<240;sy++){
   float depth=cameraHeight*focal/(float)(sy-horizon);
   for(int sx=0;sx<320;sx++){
    float lateral=((float)sx-160.0f)*depth/focal;
    float wx=m7CarX+fx*depth+rx*lateral,wy=m7CarY+fy*depth+ry*lateral;
    int ix=(int)floorf(wx),iy=(int)floorf(wy);uint16_t c=M7_GRASS_A;
    if(ix>=0&&ix<128&&iy>=0&&iy<128)c=m7Map[iy*128+ix];
    else if((((ix>>3)^(iy>>3))&1))c=M7_GRASS_B;
    if(depth>26.0f&&c==M7_GRASS_B)c=M7_GRASS_A;
    m7FrameRow[sx]=c;
   }
   tft.pushImage(0,sy,320,1,m7FrameRow);
  }
  tft.endWrite();
  tft.fillRoundRect(143,202,34,30,7,0xF800);tft.fillRect(149,205,22,8,0x7DFF);
  tft.drawFastHLine(149,226,22,TFT_WHITE);
  tft.fillRoundRect(5,5,92,26,4,TFT_BLACK);tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.drawString(String((int)(m7Speed*3.6f))+" KM/H",10,11,2);
  tft.fillRoundRect(224,5,91,26,4,TFT_BLACK);
  tft.drawRightString(gamepadSlots[0]&&gamepadSlots[0]->isConnected()?"XBOX PAD":"TOUCH",308,11,2);
 }
 static void m7Reset(){m7CarX=64.0f;m7CarY=64.0f;m7Heading=0.0f;m7Speed=0.0f;m7LastDrive=millis();}

static const char* cyaPathAt(const char* strings,uint32_t size,int32_t offset){
 if(offset<0||(uint32_t)offset>=size)return nullptr;const char*p=strings+offset;size_t remain=size-(uint32_t)offset;if(!memchr(p,0,remain))return nullptr;String path(p);if(!safePath(path)||path=="/")return nullptr;return p;
}
static void runApp(const String&path){
 if(!sdReady){toast("SD unavailable");return;}
 if(!safePath(path)||!path.endsWith(".cya")){toast("Invalid app path");return;}
 File f=SD.open(path,FILE_READ);if(!f){toast("Cannot open app");return;}
 CyaHeader h;
 uint32_t instructionBudget=1600,appFlags=0;
 bool headerOk=f.read((uint8_t*)&h,sizeof(h))==sizeof(h)&&memcmp(h.magic,"CYA2",4)==0;
 if(headerOk&&h.version==2)headerOk=h.headerSize==sizeof(CyaHeader);
 else if(headerOk&&h.version==3){
  uint32_t extra[2]={1600,0};
  headerOk=h.headerSize==sizeof(CyaHeaderV3)&&f.read((uint8_t*)extra,sizeof(extra))==sizeof(extra);
  if(headerOk){instructionBudget=extra[0];appFlags=extra[1];}
 }else headerOk=false;
 if(!headerOk||!h.codeSize||h.codeSize>32768||h.codeSize%sizeof(CyaInstruction)||h.stringSize>8192||
    h.stackWords<8||h.stackWords>128||h.codeOffset<h.headerSize||
    instructionBudget<1||instructionBudget>CYA_MAX_INSTRUCTION_BUDGET||(appFlags&~(CYA_FLAG_FASTDRAW|CYA_FLAG_UNCAPPED))||
    (uint64_t)h.codeOffset+h.codeSize>(uint64_t)f.size()||h.stringOffset<(uint64_t)h.codeOffset+h.codeSize||(uint64_t)h.stringOffset+h.stringSize>(uint64_t)f.size()){
   f.close();toast("Bad CYA package");return;
 }
 uint8_t* code=(uint8_t*)malloc(h.codeSize);char* strings=(char*)malloc(h.stringSize+1);
 if(!code||!strings){if(code)free(code);if(strings)free(strings);f.close();toast("Not enough RAM");return;}
 bool loaded=f.seek(h.codeOffset)&&f.read(code,h.codeSize)==h.codeSize&&f.seek(h.stringOffset)&&f.read((uint8_t*)strings,h.stringSize)==h.stringSize;
 f.close();if(!loaded){free(code);free(strings);toast("App read failed");return;}strings[h.stringSize]=0;
 const uint32_t count=h.codeSize/sizeof(CyaInstruction);uint32_t pc=0,wake=0,lastFrame=millis();int sp=0;bool running=true,downPrev=false;uint32_t holdStart=0;
 memset(cyaVars,0,sizeof(cyaVars));if(cyaAppFileOpen){cyaAppFile.close();cyaAppFileOpen=false;}cyaBytesWritten=0;tft.fillScreen(TFT_BLACK);
 while(running){
  gamepadUpdate();pollBootButton();if(bootHomeRequested){bootHomeRequested=false;running=false;break;}
  int tx=0,ty=0;bool down=false;cyaReadTouch(tx,ty,down);
  if(down&&tx<24&&ty<24){if(!holdStart)holdStart=millis();if(millis()-holdStart>1100)break;}else holdStart=0;
  if(wake){if((int32_t)(millis()-wake)<0){delay(3);continue;}wake=0;}
  bool pressed=down&&!downPrev;downPrev=down;
  cyaVars[0]=tx;cyaVars[1]=ty;cyaVars[2]=down?1:0;cyaVars[3]=pressed?1:0;
  uint32_t frameStart=millis();int budget=(int)instructionBudget;
  bool fastDraw=(appFlags&CYA_FLAG_FASTDRAW)!=0;
  if(fastDraw)tft.startWrite();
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
      c=cyaArithmetic(in.op,a,b);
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
    case CYA_GLYPHTEXT:
      if(!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;
      else if(c>=32&&c<=126)tft.drawChar(a,b,(uint8_t)c,TFT_WHITE,TFT_BLACK,2);break;
    case CYA_FILEOPEN:{
      const char*p=cyaPathAt(strings,h.stringSize,in.imm);bool ok=false;
      if(p&&in.a<=2&&sdReady){
       if(cyaAppFileOpen){cyaAppFile.close();cyaAppFileOpen=false;}
       String path(p);
       if(in.a==0)cyaAppFile=SD.open(path,FILE_READ);
       else if(in.a==1){if(SD.exists(path))SD.remove(path);cyaAppFile=SD.open(path,FILE_WRITE);}
       else cyaAppFile=SD.open(path,FILE_APPEND);
       cyaAppFileOpen=(bool)cyaAppFile;ok=cyaAppFileOpen;
      }
      if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;break;
    }
    case CYA_FILEREAD:{
      int32_t value=-1;if(cyaAppFileOpen&&cyaAppFile&&cyaAppFile.available())value=cyaAppFile.read();
      if(!cyaPush(value,sp,h.stackWords))running=false;break;
    }
    case CYA_FILEWRITE:{
      if(!cyaPop(a,sp)){running=false;break;}
      bool ok=cyaAppFileOpen&&cyaAppFile&&cyaBytesWritten<CYA_WRITE_BUDGET&&cyaAppFile.write((uint8_t)a)==1;
      if(ok)cyaBytesWritten++;
      if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;break;
    }
    case CYA_FILECLOSE:
      if(cyaAppFileOpen){cyaAppFile.flush();cyaAppFile.close();cyaAppFileOpen=false;}break;
    case CYA_FILESIZE:{
      int32_t size=(cyaAppFileOpen&&cyaAppFile)?(int32_t)min((uint32_t)cyaAppFile.size(),(uint32_t)INT32_MAX):-1;
      if(!cyaPush(size,sp,h.stackWords))running=false;break;
    }
    case CYA_FILESEEK:
      if(!cyaPop(a,sp))running=false;
      else if(!cyaPush((cyaAppFileOpen&&cyaAppFile&&a>=0&&cyaAppFile.seek((uint32_t)a,SeekSet))?1:0,sp,h.stackWords))running=false;break;
    case CYA_FILEEXISTS:case CYA_FILEDELETE:case CYA_FILEMKDIR:{
      const char*p=cyaPathAt(strings,h.stringSize,in.imm);bool ok=false;
      if(p&&sdReady){String path(p);
       if(in.op==CYA_FILEEXISTS)ok=SD.exists(path);
       else if(in.op==CYA_FILEDELETE)ok=SD.exists(path)&&SD.remove(path);
       else ok=SD.exists(path)?false:SD.mkdir(path);
      }
      if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;break;
    }
    case CYA_FILEFLUSH:{
      bool ok=cyaAppFileOpen&&cyaAppFile;
      if(ok)cyaAppFile.flush();
      if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;break;
    }
    case CYA_CANVASCLEAR:if(!paintCanvasEnsure())running=false;else paintCanvasClear((uint16_t)in.imm);break;
    case CYA_CANVASLINE:
      if(!cyaPop(e,sp)||!cyaPop(d,sp)||!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;
      else paintCanvasLine(a,b,c,d,(uint16_t)e);break;
    case CYA_CANVASDRAW:if(!paintCanvasEnsure())running=false;else tft.pushImage(0,64,320,176,paintCanvas);break;
    case CYA_BMPSAVE:{
      const char*p=cyaPathAt(strings,h.stringSize,in.imm);
      if(!cyaPush(p&&paintBmpSave(p)?1:0,sp,h.stackWords))running=false;break;
    }
    case CYA_KEYBOARD:{const char*p=cyaPathAt(strings,h.stringSize,in.imm);if(!cyaPush(p&&osKeyboard(p)?1:0,sp,h.stackWords))running=false;break;}
    case CYA_BMPOPEN:{
      const char*p=cyaPathAt(strings,h.stringSize,in.imm);
      bool ok=p&&paintBmpOpen(p);if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;break;
    }
    case CYA_GAMEPAD:{
      int slot=(int)in.a,field=(int)in.b;int32_t value=0;
      ControllerPtr ctl=(slot>=0&&slot<BP32_MAX_GAMEPADS)?gamepadSlots[slot]:nullptr;
      bool connected=ctl&&ctl->isConnected();
      if(field==0)value=connected?1:0;
      else if(connected){
       switch(field){
        case 1:value=ctl->axisX();break;case 2:value=ctl->axisY();break;
        case 3:value=ctl->axisRX();break;case 4:value=ctl->axisRY();break;
        case 5:value=ctl->throttle();break;case 6:value=ctl->brake();break;
        case 7:value=ctl->buttons();break;case 8:value=ctl->dpad();break;
        case 9:value=ctl->miscButtons();break;case 10:value=ctl->battery();break;
        case 11:value=ctl->a();break;case 12:value=ctl->b();break;
        case 13:value=ctl->x();break;case 14:value=ctl->y();break;
        case 15:value=ctl->l1();break;case 16:value=ctl->r1();break;
        case 17:value=ctl->miscStart();break;case 18:value=ctl->miscSelect();break;
        default:value=0;break;
       }
      }
      if(!cyaPush(value,sp,h.stackWords))running=false;break;
    }
    default:running=false;break;
   }
   if(!running)break;
   if(pc>=count)running=false;
   (void)here;
  }
  if(fastDraw)tft.endWrite();
   uint32_t elapsed=millis()-frameStart;
   if(!(appFlags&CYA_FLAG_UNCAPPED)){if(elapsed<16)delay(16-elapsed);}
   else delay(0);
 }
 if(cyaAppFileOpen){cyaAppFile.flush();cyaAppFile.close();cyaAppFileOpen=false;}if(paintCanvas){free(paintCanvas);paintCanvas=nullptr;}noTone(26);tft.fillScreen(TFT_BLACK);free(code);free(strings);home();
}
static void wifiDraw(){
 tft.fillScreen(theme.bg);header("Wi-Fi  [tap title for HOME]");tft.setTextColor(theme.text,theme.bg);tft.drawString(WiFi.status()==WL_CONNECTED?"Connected: "+WiFi.SSID():"Choose a network",8,36,2);
 if(WiFi.status()==WL_CONNECTED){tft.setTextColor(theme.success,theme.bg);tft.drawString(WiFi.localIP().toString(),8,54,1);}
 for(int i=0;i<4&&wifiScroll+i<wifiCount;i++){int n=wifiScroll+i,y=76+i*33;tft.fillRoundRect(6,y,308,29,4,theme.panel);tft.setTextColor(theme.text,theme.panel);String name=wifiSsid[n];if(name.length()>22)name=name.substring(0,21)+"…";tft.drawString(name,12,y+8,2);tft.setTextColor(theme.muted,theme.panel);tft.drawRightString(String(wifiRssi[n])+" dBm",304,y+9,1);}
 tft.fillRect(0,213,320,27,theme.bar);tft.setTextColor(theme.text,theme.bar);tft.drawCentreString(wifiScroll>0?"< PREV":"SCAN",55,220,1);tft.setTextColor(theme.warning,theme.bar);tft.drawCentreString("HOME",160,220,1);tft.setTextColor(theme.text,theme.bar);tft.drawCentreString(wifiScroll+4<wifiCount?"NEXT >":"BACK",265,220,1);
}
static void wifiSettings(){
 WiFi.mode(WIFI_STA);WiFi.setSleep(true);wifiScroll=0;wifiGoHome=false;
 auto scan=[&](){tft.fillScreen(theme.bg);header("Wi-Fi scan");tft.setTextColor(theme.text,theme.bg);tft.drawCentreString("Scanning nearby networks...",160,110,2);WiFi.scanDelete();int found=WiFi.scanNetworks(false,true);wifiCount=0;if(found>0){for(int i=0;i<found&&wifiCount<12;i++){String name=WiFi.SSID(i);if(!name.length())continue;wifiSsid[wifiCount]=name;wifiAuth[wifiCount]=(int)WiFi.encryptionType(i);wifiRssi[wifiCount]=WiFi.RSSI(i);wifiCount++;}}WiFi.scanDelete();wifiDraw();};
 scan();uint32_t started=millis();
 while(true){pollBootButton();if(bootHomeRequested){wifiGoHome=true;return;}int x,y;if(!getTouch(x,y)){delay(10);continue;}started=millis();
  // A tap on the title or the always-visible HOME footer exits immediately.
  if(y<30&&x<115)return;if(y>=213&&x>=105&&x<215){wifiGoHome=true;return;}
  if(y>=213){if(x<105){if(wifiScroll>0){wifiScroll=max(0,wifiScroll-4);wifiDraw();}else scan();}else if(x>=215){if(wifiScroll+4<wifiCount){wifiScroll+=4;wifiDraw();}else return;}continue;}
  if(y>=76&&y<208){int row=(y-76)/33,idx=wifiScroll+row;if(idx<0||idx>=wifiCount)continue;
   String ssid=wifiSsid[idx],password="";
   if(wifiAuth[idx]!=WIFI_AUTH_OPEN){if(sdReady&&SD.exists("/DATA/WIFI.PSK"))SD.remove("/DATA/WIFI.PSK");if(!osKeyboard("/DATA/WIFI.PSK")){wifiDraw();continue;}File pf=SD.open("/DATA/WIFI.PSK",FILE_READ);if(pf){while(pf.available()&&password.length()<120)password+=(char)pf.read();pf.close();}}
   tft.fillScreen(theme.bg);header("Connecting");tft.setTextColor(theme.text,theme.bg);tft.drawCentreString("Connecting to "+ssid,160,92,2);WiFi.disconnect(false,false);delay(100);WiFi.begin(ssid.c_str(),password.c_str());
   uint32_t timeout=millis();while(WiFi.status()!=WL_CONNECTED&&millis()-timeout<15000){tft.fillRect(20,125,280,22,theme.bg);tft.setTextColor(theme.muted,theme.bg);tft.drawCentreString("Please wait...",160,130,2);delay(250);}
   if(WiFi.status()==WL_CONNECTED){prefs.begin("cydos",false);prefs.putString("wssid",ssid);prefs.putString("wpass",password);prefs.end();toast("Wi-Fi connected");}else toast("Wi-Fi connection failed");wifiDraw();
  }
 }
}
static void bluetoothSettings(){
 wifiGoHome=false;BP32.enableNewBluetoothConnections(true);
 auto draw=[&](){
  tft.fillScreen(theme.bg);header("Bluetooth gamepad");
  tft.setTextColor(theme.text,theme.bg);tft.drawString("Pair your Xbox controller:",8,40,2);
  tft.setTextColor(theme.muted,theme.bg);tft.drawString("Hold its Pair button until it flashes.",8,62,1);
  int shown=0;
  for(int i=0;i<BP32_MAX_GAMEPADS;i++){
   ControllerPtr ctl=gamepadSlots[i];
   if(ctl&&ctl->isConnected()){
    tft.fillRoundRect(8,88+shown*30,304,25,4,theme.panel);
    tft.setTextColor(theme.success,theme.panel);
    String label=String(ctl->getModelName())+" CONNECTED";
    tft.drawString(label,14,94+shown*30,2);shown++;
   }
  }
  if(!shown){tft.setTextColor(theme.warning,theme.bg);tft.drawString("No controller connected yet.",8,94,2);tft.setTextColor(theme.muted,theme.bg);tft.drawString("Scanning for Bluetooth gamepads...",8,119,1);}
  tft.fillRoundRect(8,205,142,28,5,theme.accent);tft.setTextColor(TFT_WHITE,theme.accent);tft.drawCentreString("RESCAN",79,212,2);
  tft.fillRoundRect(170,205,142,28,5,theme.panelEdge);tft.setTextColor(TFT_WHITE,theme.panelEdge);tft.drawCentreString("BACK",241,212,2);
 };
 draw();uint32_t lastDraw=millis();
 while(true){
  gamepadUpdate();pollBootButton();if(bootHomeRequested){bootHomeRequested=false;wifiGoHome=true;return;}
  if(millis()-lastDraw>500){draw();lastDraw=millis();}
  int x,y;if(getTouch(x,y)){if(y>=198&&x<160){BP32.enableNewBluetoothConnections(true);draw();lastDraw=millis();}else if(y>=198&&x>=160)return;}
  delay(8);
 }
}
static void settings(){
 tft.fillScreen(theme.bg);header("Settings");
 tft.fillRoundRect(10,38,300,27,5,theme.panel);tft.setTextColor(theme.text,theme.panel);tft.drawString("Theme",20,44,2);tft.setTextColor(theme.accent2,theme.panel);tft.drawRightString("Default (iOS 6)",298,44,2);
 tft.fillRoundRect(10,73,300,32,5,theme.panelEdge);tft.setTextColor(TFT_WHITE,theme.panelEdge);tft.drawCentreString("CALIBRATE TOUCH",160,81,2);
 tft.fillRoundRect(10,113,300,32,5,theme.panel);tft.setTextColor(theme.text,theme.panel);tft.drawString("Wi-Fi",20,121,2);tft.setTextColor(WiFi.status()==WL_CONNECTED?theme.success:theme.muted,theme.panel);tft.drawRightString(WiFi.status()==WL_CONNECTED?WiFi.SSID():"Not connected",298,121,2);
 int connected=0;for(int i=0;i<BP32_MAX_GAMEPADS;i++)if(gamepadSlots[i]&&gamepadSlots[i]->isConnected())connected++;
 tft.fillRoundRect(10,153,300,32,5,theme.panel);tft.setTextColor(theme.text,theme.panel);tft.drawString("Bluetooth gamepad",20,161,2);tft.setTextColor(connected?theme.success:theme.muted,theme.panel);tft.drawRightString(connected?"Connected":"Not connected",298,161,2);
 tft.fillRoundRect(165,199,145,31,5,theme.panelEdge);tft.setTextColor(theme.text,theme.panelEdge);tft.drawCentreString("HOME",237,207,2);
 uint32_t st=millis();while(millis()-st<30000){gamepadUpdate();pollBootButton();if(bootHomeRequested){bootHomeRequested=false;home();return;}int x,y;if(getTouch(x,y)){if(y>=73&&y<108){if(calibrate())toast("Touch saved");else toast("Calibration cancelled");home();return;}if(y>=113&&y<148){wifiSettings();if(wifiGoHome){home();return;}settings();return;}if(y>=153&&y<190){bluetoothSettings();if(wifiGoHome){home();return;}settings();return;}if(y>=199){home();return;}}delay(10);}home();
}
static void ui(){
 int x,y;if(!getTouch(x,y))return;
 if(fileView){
  if(y<52&&x<90){if(currentPath!="/"){int k=currentPath.lastIndexOf('/');currentPath=k<=0?"/":currentPath.substring(0,k);fileScroll=0;files();}else home();return;}
  if(y>=213){File d=SD.open(currentPath);if(!d)return;int total=0;File f=d.openNextFile();while(f){total++;f.close();f=d.openNextFile();}f.close();d.close();if(x<150)fileScroll=max(0,fileScroll-4);else if(x>225)fileScroll=min(max(0,total-4),fileScroll+4);files();return;}
  if(y>=57&&y<210){int row=(y-57)/38,target=fileScroll+row;File d=SD.open(currentPath);if(!d)return;File f=d.openNextFile();for(int i=0;f&&i<target;i++){f.close();f=d.openNextFile();}if(f){String n=f.name();bool dir=f.isDirectory();f.close();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);if(dir){currentPath+=(currentPath=="/"?"":"/")+n;fileScroll=0;files();}else if(n.endsWith(".cya"))runApp(currentPath+(currentPath=="/"?"":"/")+n);else toast("Not an app package");}if(f)f.close();d.close();}return;
 }
 if(y>=92&&y<162){if(x<160){currentPath="/APPS";fileScroll=0;if(!sdReady||!SD.exists("/APPS"))toast("Create /APPS on SD");else files();}else settings();}
}
static bool recvExact(uint8_t*b,size_t n,uint32_t timeout=30000){size_t got=0;uint32_t last=millis();while(got<n&&millis()-last<timeout){int a=Serial.available();if(a>0){size_t take=min((size_t)a,n-got);size_t r=Serial.readBytes((char*)b+got,take);got+=r;last=millis();}else delay(1);}return got==n;}
static void reply(const String&s){Serial.println(s);}
static void serialService(){
 if(!Serial.available())return;String line=Serial.readStringUntil('\n');line.trim();
 if(line=="CYDOS HELLO"){reply("CYDOS/1 READY");return;}if(line=="PING"){reply("PONG");return;}
 if(line=="INFO"){reply("CYDOS/1 SD="+String(sdReady?"1":"0")+" SCREEN=320x240");return;}
 if(line.startsWith("LIST ")){String p=line.substring(5);if(!safePath(p)||!sdReady){reply("ERR PATH_OR_SD");return;}File d=SD.open(p);if(!d||!d.isDirectory()){reply("ERR NOT_DIR");return;}File f=d.openNextFile();while(f){String n=f.name();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);Serial.print(f.isDirectory()?"D\t":"F\t");Serial.print(n);Serial.print("\t");Serial.println((unsigned long)f.size());f.close();f=d.openNextFile();}f.close();d.close();reply(".");return;}
 if(line.startsWith("GET ")){String p=line.substring(4);if(!safePath(p)||!sdReady){reply("ERR PATH_OR_SD");return;}File f=SD.open(p,FILE_READ);if(!f||f.isDirectory()){reply("ERR NOT_FILE");return;}size_t sz=f.size();Serial.print("DATA ");Serial.println((unsigned long)sz);uint8_t b[512];while(f.available()){size_t n=f.read(b,sizeof(b));if(n)Serial.write(b,n);else break;}f.close();Serial.print("DONE\n");return;}
 if(line.startsWith("PUT ")){int k=line.lastIndexOf(' ');if(k<5){reply("ERR SYNTAX");return;}String p=line.substring(4,k);size_t sz=(size_t)line.substring(k+1).toInt();if(!safePath(p)||!sdReady||sz>8*1024*1024){reply("ERR PATH_OR_SIZE");return;}String tmp=p+".part";if(SD.exists(tmp))SD.remove(tmp);File f=SD.open(tmp,FILE_WRITE);if(!f){reply("ERR OPEN");return;}reply("READY");uint8_t b[512];size_t left=sz;bool ok=true;while(left){size_t n=min(left,sizeof(b));if(!recvExact(b,n)){ok=false;break;}if(f.write(b,n)!=n){ok=false;break;}left-=n;}f.flush();f.close();if(ok){if(SD.exists(p))SD.remove(p);reply(SD.rename(tmp,p)?"OK":"ERR RENAME");}else{SD.remove(tmp);reply("ERR TIMEOUT");}return;}
 if(line.startsWith("MKDIR ")){String p=line.substring(6);reply(safePath(p)&&sdReady&&SD.mkdir(p)?"OK":"ERR MKDIR");return;}
 if(line.startsWith("DELETE ")){String p=line.substring(7);reply(safePath(p)&&sdReady&&SD.remove(p)?"OK":"ERR DELETE");return;}
 if(line=="CALIBRATE"){bool ok=calibrate();home();reply(ok?"OK":"ERR CALIBRATION");return;}
 if(line=="HELP"){reply("CYDOS HELLO | INFO | PING | LIST path | GET path | PUT path size | MKDIR path | DELETE path | CALIBRATE");return;}reply("ERR UNKNOWN_COMMAND");
}
void setup(){
 pinMode(0,INPUT_PULLUP);bootWasDown=(digitalRead(0)==LOW);
 Serial.begin(115200);Serial.setTimeout(50);SPI.begin(14,12,13,15);tft.init();tft.setRotation(1);tft.fillScreen(TFT_BLACK);pinMode(27,OUTPUT);digitalWrite(27,HIGH);touch.begin(SPI);touch.setRotation(1);loadCal();BP32.setup(&gamepadConnected,&gamepadDisconnected,true);
 sdSPI.begin(SD_SCK,SD_MISO,SD_MOSI,SD_CS);sdReady=SD.begin(SD_CS,sdSPI,16000000);if(sdReady&&!SD.exists("/APPS"))SD.mkdir("/APPS");WiFi.mode(WIFI_STA);WiFi.setSleep(true);prefs.begin("cydos",true);String savedSsid=prefs.getString("wssid","");String savedPass=prefs.getString("wpass","");prefs.end();if(savedSsid.length())WiFi.begin(savedSsid.c_str(),savedPass.c_str());forceCalibrationForNewVersion();home();
}
void loop(){gamepadUpdate();pollBootButton();if(bootHomeRequested){bootHomeRequested=false;home();}serialService();ui();if(toastUntil&&millis()<toastUntil){tft.fillRoundRect(30,194,260,25,6,TFT_DARKGREY);tft.setTextColor(TFT_WHITE,TFT_DARKGREY);tft.drawCentreString(toastText,160,200,2);}else if(toastUntil){toastUntil=0;home();}delay(8);}
