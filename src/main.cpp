#include <Arduino.h>
#include <string.h>
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <Preferences.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

static constexpr int TOUCH_CS=33, TOUCH_IRQ=36, SD_CS=5;
static constexpr int SD_SCK=18, SD_MISO=19, SD_MOSI=23;
static constexpr int W=320, H=240;
TFT_eSPI tft;
XPT2046_Touchscreen touch(TOUCH_CS,TOUCH_IRQ);
SPIClass sdSPI(HSPI);
Preferences prefs;
struct Palette { uint16_t bg,panel,panelEdge,bar,text,muted,accent,accent2,tile,success,warning; };
static Palette theme={0xC618,0xEF7D,0x8410,0x001F,0x0000,0x4208,0x001F,0x5D7F,0xFFFF,0x07E0,0xFBE0};
bool sdReady=false, calibrated=false, fileView=false;
String currentPath="/", toastText;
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
static void tile(int x,int y,const char*g,const char*l,uint16_t c){tft.fillRoundRect(x,y,88,70,9,theme.tile);tft.drawRoundRect(x,y,88,70,9,theme.panelEdge);tft.fillRoundRect(x+27,y+7,34,32,7,c);tft.setTextColor(TFT_WHITE,c);tft.drawCentreString(g,x+44,y+14,2);tft.setTextColor(theme.text,theme.tile);tft.drawCentreString(l,x+44,y+47,2);}
static void home(){fileView=false;tft.fillScreen(theme.bg);header("Personal");tft.setTextColor(theme.muted,theme.bg);tft.drawString("Your pocket computer",10,38,2);
 tile(65,92,"APP","Apps",0x780F);tile(167,92,"SET","Settings",0x7BEF);
 tft.setTextColor(theme.muted,theme.bg);tft.drawCentreString("Apps are loaded from the SD card",160,178,2);tft.drawCentreString("Transfer packages with the PC tool",160,198,1);
 tft.fillRect(0,226,320,14,theme.bar);tft.setTextColor(sdReady?theme.success:theme.warning,theme.bar);tft.drawString(sdReady?"SD READY":"NO SD CARD",8,227,1);tft.setTextColor(theme.muted,theme.bar);tft.drawRightString("USB SERIAL 115200",312,227,1);}
static void files(){
 fileView=true;tft.fillScreen(theme.bg);header(currentPath=="/APPS"?"Apps":"SD Card");tft.setTextColor(theme.accent2,theme.bg);tft.drawString(currentPath,8,36,2);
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
 CYA_TEXT=22,CYA_TOUCH=23,CYA_WAIT=24,CYA_TONE=25,CYA_RANDOM=26,CYA_TIME=27,CYA_INKCLEAR=28,CYA_INKMARK=29,CYA_INKSAVE=30,CYA_INKMATCH=31,CYA_INKRENDER=32,CYA_GLYPHTEXT=33,CYA_INKCOUNT=34,CYA_FILEOPEN=35,CYA_FILEREAD=36,CYA_FILEWRITE=37,CYA_FILECLOSE=38,CYA_FILESIZE=39,CYA_FILESEEK=40,CYA_FILEEXISTS=41,CYA_FILEDELETE=42,CYA_FILEMKDIR=43,CYA_FILEFLUSH=44,CYA_CANVASCLEAR=45,CYA_CANVASLINE=46,CYA_CANVASDRAW=47,CYA_BMPSAVE=48,CYA_BMPOPEN=49,CYA_WORDCLEAR=50,CYA_WORDMARK=51,CYA_WORDRENDER=52,CYA_WORDMATCH=53,CYA_WORDTEXT=54,CYA_NOTEPAD=55,CYA_WORDCANDIDATE=56,CYA_WORDPICK=57,CYA_FASTMARK=58,CYA_FASTRENDER=59,CYA_FASTADD=60,CYA_FASTPICK=61,CYA_FASTSPACE=62,CYA_FASTBACK=63,CYA_FASTSAVE=64,CYA_FASTTEXT=65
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

// Shared handwriting template service. HWR1 stores 16x16 one-bit glyph records
// (ASCII label + 32 bitmap bytes) on SD, independently of any app package.
static uint8_t handwritingBits[32];
static int handwritingPrevX=0,handwritingPrevY=0;
static bool handwritingPrevDown=false;
static const char* HANDWRITING_FILE="/DATA/HANDWRITING.HWR";
static uint8_t handwritingWordBits[1280];
static int handwritingWordPrevX=0,handwritingWordPrevY=0;
static bool handwritingWordPrevDown=false;
static String handwritingWord;
static String handwritingFastText;
static uint16_t notepadPage=0;
static bool notepadReadActive=false;
static bool handwritingPrepare(){
 if(!sdReady)return false;
 if(!SD.exists("/DATA")&&!SD.mkdir("/DATA"))return false;
 if(!SD.exists(HANDWRITING_FILE)){
  File f=SD.open(HANDWRITING_FILE,FILE_WRITE);if(!f)return false;
  const uint8_t h[8]={'H','W','R','1',16,16,33,1};
  bool ok=f.write(h,8)==8;f.flush();f.close();if(!ok)return false;
 }
 File f=SD.open(HANDWRITING_FILE,FILE_READ);if(!f)return false;
 uint8_t h[8];bool ok=f.read(h,8)==8&&memcmp(h,"HWR1",4)==0&&h[4]==16&&h[5]==16&&h[6]==33&&h[7]==1&&f.size()>=8&&((f.size()-8)%33)==0&&(f.size()-8)/33<=512;
 f.close();return ok;
}
static void handwritingStamp(int gx,int gy){
 if(gx<0||gx>=16||gy<0||gy>=16)return;
 unsigned bit=(unsigned)gy*16u+(unsigned)gx;
 handwritingBits[bit>>3]|=(uint8_t)(1u<<(bit&7));
}
static void handwritingMark(int x,int y,bool down){
 if(!down){handwritingPrevDown=false;return;}
 if(x<12||x>216||y<58||y>226){handwritingPrevDown=false;return;}
 int gx=(x-12)*15/204,gy=(y-58)*15/168;
 if(!handwritingPrevDown)handwritingStamp(gx,gy);
 else{
  int x0=(handwritingPrevX-12)*15/204,y0=(handwritingPrevY-58)*15/168;
  int dx=abs(gx-x0),sx=x0<gx?1:-1,dy=-abs(gy-y0),sy=y0<gy?1:-1,err=dx+dy;
  for(;;){handwritingStamp(x0,y0);if(x0==gx&&y0==gy)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}
 }
 handwritingPrevX=x;handwritingPrevY=y;handwritingPrevDown=true;
}
static void handwritingNormalize(uint8_t bits[32]);
static void handwritingVariants(const uint8_t*src,uint8_t out[9][32]);
static int handwritingDistance(const uint8_t variants[9][32],const uint8_t*b);
static uint8_t handwritingCount(uint8_t label){
 if(label<32||label>126||!handwritingPrepare())return 0;
 File f=SD.open(HANDWRITING_FILE,FILE_READ);if(!f)return 0;
 if(!f.seek(8)){f.close();return 0;}uint8_t found=0,l,b[32];
 while(f.available()>=33){if(f.read(&l,1)!=1||f.read(b,32)!=32)break;if(l==label&&found<255)found++;}
 f.close();return found;
}
static bool handwritingSave(uint8_t label){
 if(label<32||label>126||!handwritingPrepare())return false;
 handwritingNormalize(handwritingBits);
 File check=SD.open(HANDWRITING_FILE,FILE_READ);if(!check)return false;
 uint32_t records=(check.size()-8)/33;check.close();if(records>=512)return false;
 File f=SD.open(HANDWRITING_FILE,FILE_APPEND);if(!f)return false;
 bool ok=f.write(&label,1)==1&&f.write(handwritingBits,32)==32;
 f.flush();f.close();return ok;
}
// Optional quantized neural classifier, stored separately on the SD card.
// HNN1 layout is generated by tools/train_emnist_cyd.py.
#pragma pack(push,1)
struct HandwritingNNHeader { char magic[4]; uint16_t inputs,hidden,outputs; float scale1,scale2; };
#pragma pack(pop)
static bool handwritingNNLoaded=false;
static int handwritingNNState=0;
static HandwritingNNHeader handwritingNNHeader;
static float handwritingNNBias1[64],handwritingNNBias2[26];
static int8_t handwritingNNWeights1[256*64],handwritingNNWeights2[64*26];
static bool handwritingNNLoad(){
 if(handwritingNNLoaded)return true;
 if(handwritingNNState<0||!sdReady||!SD.exists("/DATA/HANDWRITING.NN"))return false;
 File f=SD.open("/DATA/HANDWRITING.NN",FILE_READ);if(!f)return false;
 bool ok=f.read((uint8_t*)&handwritingNNHeader,sizeof(handwritingNNHeader))==sizeof(handwritingNNHeader);
 ok=ok&&memcmp(handwritingNNHeader.magic,"HNN1",4)==0&&handwritingNNHeader.inputs==256&&handwritingNNHeader.hidden==64&&handwritingNNHeader.outputs==26&&handwritingNNHeader.scale1>0.0f&&handwritingNNHeader.scale2>0.0f;
 if(ok)ok=f.read((uint8_t*)handwritingNNBias1,sizeof(handwritingNNBias1))==sizeof(handwritingNNBias1);
 if(ok)ok=f.read((uint8_t*)handwritingNNBias2,sizeof(handwritingNNBias2))==sizeof(handwritingNNBias2);
 if(ok)ok=f.read((uint8_t*)handwritingNNWeights1,sizeof(handwritingNNWeights1))==sizeof(handwritingNNWeights1);
 if(ok)ok=f.read((uint8_t*)handwritingNNWeights2,sizeof(handwritingNNWeights2))==sizeof(handwritingNNWeights2);
 ok=ok&&f.available()==0;f.close();
 if(!ok){handwritingNNState=-1;return false;}
 handwritingNNLoaded=true;handwritingNNState=1;return true;
}
static int handwritingNNClassify(const uint8_t*source){
 if(!handwritingNNLoad())return -1;
 uint8_t query[32];memcpy(query,source,32);handwritingNormalize(query);
 float hidden[64];
 for(int h=0;h<64;h++){
  float sum=handwritingNNBias1[h];
  for(int i=0;i<256;i++)if(query[i>>3]&(1u<<(i&7)))sum+=(float)handwritingNNWeights1[i*64+h]*handwritingNNHeader.scale1;
  hidden[h]=sum>0.0f?sum:0.0f;
 }
 int best=0;float bestScore=-3.4e38f;
 for(int c=0;c<26;c++){
  float score=handwritingNNBias2[c];
  for(int h=0;h<64;h++)score+=hidden[h]*(float)handwritingNNWeights2[h*26+c]*handwritingNNHeader.scale2;
  if(score>bestScore){bestScore=score;best=c;}
 }
 return 'a'+best;
}

// Whole-word CTC network (HNW1), trained from word-image datasets on a PC.
// It reads the complete 160x64 bitmap and does not segment individual letters.
#pragma pack(push,1)
struct HandwritingWordNNHeader { char magic[4]; uint16_t width,height,classes; };
#pragma pack(pop)
static bool handwritingWordNNLoaded=false;
static int handwritingWordNNState=0;
static HandwritingWordNNHeader handwritingWordNNHeader;
static float wordNNConv1W[72],wordNNConv1B[8],wordNNConv2W[1152],wordNNConv2B[16];
static float wordNNTemporalW[2560],wordNNTemporalB[32],wordNNOutputW[864],wordNNOutputB[27];
static float wordNNConv1[8*32*80],wordNNSequence[16*80],wordNNTemporal[32*80],wordNNInput[64*160];
static bool handwritingWordNNLoad(){
 if(handwritingWordNNLoaded)return true;
 if(handwritingWordNNState<0||!sdReady||!SD.exists("/DATA/HANDWRITING.WN"))return false;
 File f=SD.open("/DATA/HANDWRITING.WN",FILE_READ);if(!f)return false;
 bool ok=f.read((uint8_t*)&handwritingWordNNHeader,sizeof(handwritingWordNNHeader))==sizeof(handwritingWordNNHeader);
 ok=ok&&memcmp(handwritingWordNNHeader.magic,"HNW1",4)==0&&handwritingWordNNHeader.width==160&&handwritingWordNNHeader.height==64&&handwritingWordNNHeader.classes==27;
 if(ok)ok=f.read((uint8_t*)wordNNConv1W,sizeof(wordNNConv1W))==sizeof(wordNNConv1W);
 if(ok)ok=f.read((uint8_t*)wordNNConv1B,sizeof(wordNNConv1B))==sizeof(wordNNConv1B);
 if(ok)ok=f.read((uint8_t*)wordNNConv2W,sizeof(wordNNConv2W))==sizeof(wordNNConv2W);
 if(ok)ok=f.read((uint8_t*)wordNNConv2B,sizeof(wordNNConv2B))==sizeof(wordNNConv2B);
 if(ok)ok=f.read((uint8_t*)wordNNTemporalW,sizeof(wordNNTemporalW))==sizeof(wordNNTemporalW);
 if(ok)ok=f.read((uint8_t*)wordNNTemporalB,sizeof(wordNNTemporalB))==sizeof(wordNNTemporalB);
 if(ok)ok=f.read((uint8_t*)wordNNOutputW,sizeof(wordNNOutputW))==sizeof(wordNNOutputW);
 if(ok)ok=f.read((uint8_t*)wordNNOutputB,sizeof(wordNNOutputB))==sizeof(wordNNOutputB);
 ok=ok&&f.available()==0;f.close();
 if(!ok){handwritingWordNNState=-1;return false;}
 handwritingWordNNLoaded=true;handwritingWordNNState=1;return true;
}
static bool handwritingWordNNRecognize(String&result){
 if(!handwritingWordNNLoad())return false;
 int minX=160,minY=64,maxX=-1,maxY=-1;
 for(int y=0;y<64;y++)for(int x=0;x<160;x++){unsigned k=(unsigned)y*160u+(unsigned)x;if(handwritingWordBits[k>>3]&(1u<<(k&7))){if(x<minX)minX=x;if(x>maxX)maxX=x;if(y<minY)minY=y;if(y>maxY)maxY=y;}}
 if(maxX<minX||maxY<minY)return false;
 memset(wordNNInput,0,sizeof(wordNNInput));
 int bw=maxX-minX+1,bh=maxY-minY+1;
 float scale=min(156.0f/(float)bw,56.0f/(float)bh);
 int tw=max(1,(int)(bw*scale)),th=max(1,(int)(bh*scale));
 int ox=(160-tw)/2,oy=(64-th)/2;
 for(int y=0;y<th;y++)for(int x=0;x<tw;x++){
  int sx=minX+(x*bw)/tw,sy=minY+(y*bh)/th;unsigned k=(unsigned)sy*160u+(unsigned)sx;
  if(handwritingWordBits[k>>3]&(1u<<(k&7)))wordNNInput[(oy+y)*160+ox+x]=1.0f;
 }
 for(int oc=0;oc<8;oc++)for(int y=0;y<32;y++)for(int x=0;x<80;x++){
  float sum=wordNNConv1B[oc];
  for(int ky=0;ky<3;ky++)for(int kx=0;kx<3;kx++){int iy=y*2+ky-1,ix=x*2+kx-1;if(iy>=0&&iy<64&&ix>=0&&ix<160)sum+=wordNNInput[iy*160+ix]*wordNNConv1W[oc*9+ky*3+kx];}
  wordNNConv1[(oc*32+y)*80+x]=sum>0.0f?sum:0.0f;
 }
 for(int oc=0;oc<16;oc++)for(int x=0;x<80;x++){
  float total=0.0f;
  for(int y=0;y<16;y++){
   float sum=wordNNConv2B[oc];
   for(int ic=0;ic<8;ic++)for(int ky=0;ky<3;ky++)for(int kx=0;kx<3;kx++){
    int iy=y*2+ky-1,ix=x+kx-1;
    if(iy>=0&&iy<32&&ix>=0&&ix<80)sum+=wordNNConv1[(ic*32+iy)*80+ix]*wordNNConv2W[((oc*8+ic)*3+ky)*3+kx];
   }
   total+=(sum>0.0f?sum:0.0f);
  }
  wordNNSequence[oc*80+x]=total/16.0f;
 }
 for(int oc=0;oc<32;oc++)for(int x=0;x<80;x++){
  float sum=wordNNTemporalB[oc];
  for(int ic=0;ic<16;ic++)for(int k=0;k<5;k++){int ix=x+k-2;if(ix>=0&&ix<80)sum+=wordNNSequence[ic*80+ix]*wordNNTemporalW[(oc*16+ic)*5+k];}
  wordNNTemporal[oc*80+x]=sum>0.0f?sum:0.0f;
 }
 result="";int previous=0;
 for(int x=0;x<80;x++){
  int best=0;float bestScore=-3.4e38f;
  for(int c=0;c<27;c++){float score=wordNNOutputB[c];for(int h=0;h<32;h++)score+=wordNNTemporal[h*80+x]*wordNNOutputW[c*32+h];if(score>bestScore){bestScore=score;best=c;}}
  if(best&&best!=previous&&result.length()<24)result+=(char)('a'+best-1);
  previous=best;
 }
 return result.length()>0;
}

static int handwritingMatchBits(const uint8_t*source){
 int neural=handwritingNNClassify(source);
 if(neural>=0)return neural;
 if(!handwritingPrepare())return -1;
 uint8_t query[32],variants[9][32];memcpy(query,source,32);handwritingNormalize(query);handwritingVariants(query,variants);
 File f=SD.open(HANDWRITING_FILE,FILE_READ);if(!f)return -1;
 if(!f.seek(8)){f.close();return -1;}
 int best=257,result=-1;uint8_t label,record[32];
 while(f.available()>=33){
  if(f.read(&label,1)!=1||f.read(record,32)!=32)break;
  handwritingNormalize(record);
  int distance=handwritingDistance(variants,record);
  if(distance<best){best=distance;result=label;}
 }
 f.close();return best<=96?result:-1;
}
static int32_t handwritingMatch(){return handwritingMatchBits(handwritingBits);}
static void handwritingNormalize(uint8_t bits[32]){
 int minX=16,minY=16,maxX=-1,maxY=-1;
 for(int y=0;y<16;y++)for(int x=0;x<16;x++){unsigned k=(unsigned)y*16u+(unsigned)x;if(bits[k>>3]&(1u<<(k&7))){if(x<minX)minX=x;if(x>maxX)maxX=x;if(y<minY)minY=y;if(y>maxY)maxY=y;}}
 if(maxX<minX||maxY<minY)return;
 uint8_t src[32];memcpy(src,bits,32);memset(bits,0,32);
 int bw=maxX-minX+1,bh=maxY-minY+1;
 int tw=max(1,(bw*14)/max(bw,bh)),th=max(1,(bh*14)/max(bw,bh));
 int ox=(16-tw)/2,oy=(16-th)/2;
 for(int y=minY;y<=maxY;y++)for(int x=minX;x<=maxX;x++){unsigned k=(unsigned)y*16u+(unsigned)x;if(src[k>>3]&(1u<<(k&7))){int dx=ox+((x-minX)*tw)/bw,dy=oy+((y-minY)*th)/bh;unsigned q=(unsigned)dy*16u+(unsigned)dx;bits[q>>3]|=(uint8_t)(1u<<(q&7));}}
}
static void handwritingVariants(const uint8_t*src,uint8_t out[9][32]){
 int n=0;for(int sy=-1;sy<=1;sy++)for(int sx=-1;sx<=1;sx++,n++){memset(out[n],0,32);
  for(int y=0;y<16;y++)for(int x=0;x<16;x++){unsigned k=(unsigned)y*16u+(unsigned)x;if(!(src[k>>3]&(1u<<(k&7))))continue;int dx=x+sx,dy=y+sy;if(dx>=0&&dx<16&&dy>=0&&dy<16){unsigned q=(unsigned)dy*16u+(unsigned)dx;out[n][q>>3]|=(uint8_t)(1u<<(q&7));}}
 }
}
static int handwritingDistance(const uint8_t variants[9][32],const uint8_t*b){
 int best=257;for(int s=0;s<9;s++){int d=0;for(int i=0;i<32;i++){d+=__builtin_popcount((unsigned)(variants[s][i]^b[i]));if(d>=best)break;}if(d<best)best=d;}return best;
}
static void handwritingRender(){
 for(int gy=0;gy<16;gy++){int gx=0;while(gx<16){unsigned bit=(unsigned)gy*16u+(unsigned)gx;if(!(handwritingBits[bit>>3]&(1u<<(bit&7)))){gx++;continue;}int start=gx;while(gx<16){bit=(unsigned)gy*16u+(unsigned)gx;if(!(handwritingBits[bit>>3]&(1u<<(bit&7))))break;gx++;}tft.fillRect(12+start*13,58+gy*10,(gx-start)*13-2,9,TFT_WHITE);}}
}

// Whole-word handwriting canvas. It is deliberately separate from the legacy
// 16x16 training glyph buffer so existing HWR1 samples remain compatible.
static void handwritingWordClear(){
 memset(handwritingWordBits,0,sizeof(handwritingWordBits));
 handwritingWordPrevDown=false;
}
static void handwritingWordStamp(int x,int y){
 if(x<0||x>=160||y<0||y>=64)return;
 unsigned bit=(unsigned)y*160u+(unsigned)x;
 handwritingWordBits[bit>>3]|=(uint8_t)(1u<<(bit&7));
}
static void handwritingWordMark(int x,int y,bool down){
 if(!down){handwritingWordPrevDown=false;return;}
 if(x<12||x>216||y<58||y>226){handwritingWordPrevDown=false;return;}
 int gx=(x-12)*159/204,gy=(y-58)*63/168;
 if(!handwritingWordPrevDown)handwritingWordStamp(gx,gy);
 else{
  int x0=handwritingWordPrevX,y0=handwritingWordPrevY;
  int dx=abs(gx-x0),sx=x0<gx?1:-1,dy=-abs(gy-y0),sy=y0<gy?1:-1,err=dx+dy;
  for(;;){handwritingWordStamp(x0,y0);if(x0==gx&&y0==gy)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}
 }
 handwritingWordPrevX=gx;handwritingWordPrevY=gy;handwritingWordPrevDown=true;
}
static void handwritingWordRender(){
 for(int y=0;y<64;y++){
  int x=0;
  while(x<160){
   unsigned bit=(unsigned)y*160u+(unsigned)x;
   if(!(handwritingWordBits[bit>>3]&(1u<<(bit&7)))){x++;continue;}
   int start=x++;
   while(x<160){bit=(unsigned)y*160u+(unsigned)x;if(!(handwritingWordBits[bit>>3]&(1u<<(bit&7))))break;x++;}
   int left=12+start*204/160,right=12+x*204/160;
   int top=58+y*168/64,bottom=58+(y+1)*168/64;
   tft.fillRect(left,top,max(1,right-left),max(1,bottom-top),TFT_WHITE);
  }
 }
}

static int handwritingWordRecognizeLetters(){
 handwritingWord="";
 int x=0,segments=0;
 while(x<160&&handwritingWord.length()<24){
  bool ink=false;for(int y=0;y<64;y++){unsigned k=(unsigned)y*160u+(unsigned)x;if(handwritingWordBits[k>>3]&(1u<<(k&7))){ink=true;break;}}
  if(!ink){x++;continue;}
  int start=x,lastInk=x;
  while(x<160){
   bool col=false;for(int y=0;y<64;y++){unsigned k=(unsigned)y*160u+(unsigned)x;if(handwritingWordBits[k>>3]&(1u<<(k&7))){col=true;break;}}
   if(col){lastInk=x;x++;continue;}
   int gap=x;while(gap<160){bool next=false;for(int y=0;y<64;y++){unsigned k=(unsigned)y*160u+(unsigned)gap;if(handwritingWordBits[k>>3]&(1u<<(k&7))){next=true;break;}}if(next)break;gap++;}
   if(gap-lastInk-1<=1){x=gap;continue;}
   break;
  }
  int end=lastInk,minY=64,maxY=-1;
  for(int xx=start;xx<=end;xx++)for(int y=0;y<64;y++){unsigned k=(unsigned)y*160u+(unsigned)xx;if(handwritingWordBits[k>>3]&(1u<<(k&7))){if(y<minY)minY=y;if(y>maxY)maxY=y;}}
  if(maxY>=minY&&end-start>=0){
   uint8_t glyph[32]={0};int bw=end-start+1,bh=maxY-minY+1;
   // Preserve the character's aspect ratio, matching the EMNIST trainer and
   // the 16x16 template normalization used by the handwriting service.
   int tw=max(1,(bw*14)/max(bw,bh)),th=max(1,(bh*14)/max(bw,bh));
   int ox=(16-tw)/2,oy=(16-th)/2;
   for(int yy=minY;yy<=maxY;yy++)for(int xx=start;xx<=end;xx++){
    unsigned src=(unsigned)yy*160u+(unsigned)xx;
    if(handwritingWordBits[src>>3]&(1u<<(src&7))){
     int gx=ox+((xx-start)*tw)/bw,gy=oy+((yy-minY)*th)/bh;
     unsigned dst=(unsigned)gy*16u+(unsigned)gx;glyph[dst>>3]|=(uint8_t)(1u<<(dst&7));
    }
   }
   int ch=handwritingMatchBits(glyph);handwritingWord+=(char)(ch>=32&&ch<=126?ch:'?');segments++;
  }
  while(x<160){bool ink=false;for(int y=0;y<64;y++){unsigned k=(unsigned)y*160u+(unsigned)x;if(handwritingWordBits[k>>3]&(1u<<(k&7))){ink=true;break;}}if(ink)break;x++;}
 }
 if(segments>0&&handwritingWord.length()){}
 return segments?(int)handwritingWord.length():-1;
}

static int handwritingWordRecognize(){
 String wholeWord;
 if(handwritingWordNNRecognize(wholeWord)){handwritingWord=wholeWord;return (int)handwritingWord.length();}
 return handwritingWordRecognizeLetters();
}

static String handwritingCandidates[3];
static int handwritingCandidateCount=0;
static int handwritingBuildCandidates(const String&raw){
 for(int i=0;i<3;i++)handwritingCandidates[i]="";
 handwritingCandidateCount=0;
 const char*path="/DATA/WORDS.TXT";
 if(!sdReady||!SD.exists(path)){handwritingCandidates[0]=raw;handwritingCandidateCount=raw.length()?1:0;return handwritingCandidateCount;}
 File f=SD.open(path,FILE_READ);if(!f){handwritingCandidates[0]=raw;handwritingCandidateCount=raw.length()?1:0;return handwritingCandidateCount;}
 char input[25]={0};int inputLen=min((int)raw.length(),24),knownLetters=0;
 for(int i=0;i<inputLen;i++){char c=raw[i];input[i]=(c>='A'&&c<='Z')?(char)(c+32):c;if(input[i]>='a'&&input[i]<='z')knownLetters++;}
 if(inputLen==0||knownLetters==0){f.close();return 0;}
 int scores[3]={INT_MAX,INT_MAX,INT_MAX};
 // Accept common frequency-list formats: "word", "word 1234", "1234 word",
 // comma/tab-separated files, and UTF-8 BOMs. Use the first alphabetic token.
 while(f.available()){
  char line[128]={0};int n=0;
  while(f.available()){
   int v=f.read();if(v=='\\n')break;if(v=='\\r')continue;
   if(n<(int)sizeof(line)-1)line[n++]=(char)v;
  }
  int pos=0;
  if(n>=3&&(uint8_t)line[0]==0xEF&&(uint8_t)line[1]==0xBB&&(uint8_t)line[2]==0xBF)pos=3;
  char candidate[25]={0};int len=0;bool tokenStarted=false;
  for(int j=pos;j<=n;j++){
   char c=j<n?line[j]:' ';
   bool alpha=(c>='A'&&c<='Z')||(c>='a'&&c<='z');
   if(alpha){
    if(len<24){candidate[len++]=(c>='A'&&c<='Z')?(char)(c+32):c;tokenStarted=true;}
    else {len=0;tokenStarted=false;break;}
   }else if(tokenStarted)break;
  }
  if(!tokenStarted||len==0)continue;
  bool duplicate=false;for(int k=0;k<handwritingCandidateCount;k++)if(handwritingCandidates[k]==candidate)duplicate=true;
  if(duplicate)continue;
  uint8_t previous[25],current[25];
  for(int j=0;j<=len;j++)previous[j]=(uint8_t)j;
  for(int i=1;i<=inputLen;i++){
   current[0]=(uint8_t)i;
   for(int j=1;j<=len;j++){
    uint8_t cost=(input[i-1]==candidate[j-1])?0:(input[i-1]=='?'?2:1);
    uint8_t sub=(uint8_t)(previous[j-1]+cost),del=(uint8_t)(previous[j]+1),ins=(uint8_t)(current[j-1]+1);
    current[j]=min(sub,min(del,ins));
   }
   memcpy(previous,current,sizeof(previous));
  }
  int distance=previous[len];int maxDistance=max(1,inputLen/3);if(distance>maxDistance)continue;int slot=-1;
  for(int k=0;k<3;k++)if(distance<scores[k]){slot=k;break;}
  if(slot<0)continue;
  for(int k=2;k>slot;k--){scores[k]=scores[k-1];handwritingCandidates[k]=handwritingCandidates[k-1];}
  scores[slot]=distance;handwritingCandidates[slot]=candidate;
  if(handwritingCandidateCount<3)handwritingCandidateCount++;
 }
 f.close();
 if(handwritingCandidateCount==0&&knownLetters>0){handwritingCandidates[0]=raw;handwritingCandidateCount=1;}
 return handwritingCandidateCount;
}

static bool handwritingNotepadAction(int mode);
static String handwritingFastToken(){int cut=handwritingFastText.lastIndexOf(' ');return cut<0?handwritingFastText:handwritingFastText.substring(cut+1);}
static int handwritingBuildPrefixCandidates(const String&prefix){
 for(int i=0;i<3;i++)handwritingCandidates[i]="";handwritingCandidateCount=0;
 if(!prefix.length()||!sdReady||!SD.exists("/DATA/WORDS.TXT"))return 0;
 File f=SD.open("/DATA/WORDS.TXT",FILE_READ);if(!f)return 0;
 while(f.available()&&handwritingCandidateCount<3){
  char line[128]={0};int n=0;while(f.available()){int v=f.read();if(v=='\\n')break;if(v=='\\r')continue;if(n<127)line[n++]=(char)v;}
  int pos=(n>=3&&(uint8_t)line[0]==0xEF&&(uint8_t)line[1]==0xBB&&(uint8_t)line[2]==0xBF)?3:0;
  char word[25]={0};int len=0;bool started=false;
  for(int j=pos;j<=n;j++){char c=j<n?line[j]:' ';bool alpha=(c>='A'&&c<='Z')||(c>='a'&&c<='z');if(alpha){if(len<24){word[len++]=(c>='A'&&c<='Z')?(char)(c+32):c;started=true;}else{len=0;started=false;break;}}else if(started)break;}
  if(!started||len<(int)prefix.length())continue;
  String candidate(word);if(!candidate.startsWith(prefix))continue;
  bool duplicate=false;for(int k=0;k<handwritingCandidateCount;k++)if(handwritingCandidates[k]==candidate)duplicate=true;
  if(!duplicate)handwritingCandidates[handwritingCandidateCount++]=candidate;
 }
 f.close();return handwritingCandidateCount;
}
static bool handwritingFastAdd(){
 int recognized=handwritingWordRecognize();if(recognized!=1||handwritingWord.length()!=1)return false;
 char c=handwritingWord[0];if(c>='A'&&c<='Z')c=(char)(c+32);
 if(c<'a'||c>'z'||handwritingFastText.length()>=120)return false;
 handwritingFastText+=c;handwritingWordClear();handwritingBuildPrefixCandidates(handwritingFastToken());return true;
}
static bool handwritingFastPick(int index){
 if(index<0||index>=handwritingCandidateCount)return false;
 int cut=handwritingFastText.lastIndexOf(' ');
 if(cut<0)handwritingFastText="";else handwritingFastText=handwritingFastText.substring(0,cut+1);
 handwritingFastText+=handwritingCandidates[index];if(handwritingFastText.length()<120)handwritingFastText+=' ';
 for(int i=0;i<3;i++)handwritingCandidates[i]="";handwritingCandidateCount=0;return true;
}
static void handwritingFastSpace(){if(handwritingFastText.length()<120)handwritingFastText+=' ';for(int i=0;i<3;i++)handwritingCandidates[i]="";handwritingCandidateCount=0;}
static void handwritingFastBack(){if(handwritingFastText.length())handwritingFastText.remove(handwritingFastText.length()-1);handwritingBuildPrefixCandidates(handwritingFastToken());}
static bool handwritingFastSave(){handwritingFastText.trim();if(!handwritingFastText.length())return false;handwritingWord=handwritingFastText;bool ok=handwritingNotepadAction(0);if(ok){handwritingFastText="";for(int i=0;i<3;i++)handwritingCandidates[i]="";handwritingCandidateCount=0;}return ok;}
static void handwritingFastMark(int x,int y,bool down){
 if(!down){handwritingWordPrevDown=false;return;}if(x<12||x>308||y<44||y>144){handwritingWordPrevDown=false;return;}
 int gx=(x-12)*159/296,gy=(y-44)*63/100;
 if(!handwritingWordPrevDown)handwritingWordStamp(gx,gy);else{int x0=handwritingWordPrevX,y0=handwritingWordPrevY,dx=abs(gx-x0),sx=x0<gx?1:-1,dy=-abs(gy-y0),sy=y0<gy?1:-1,err=dx+dy;for(;;){handwritingWordStamp(x0,y0);if(x0==gx&&y0==gy)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}}
 handwritingWordPrevX=gx;handwritingWordPrevY=gy;handwritingWordPrevDown=true;
}
static void handwritingFastRender(){
 for(int y=0;y<64;y++){int x=0;while(x<160){unsigned bit=(unsigned)y*160u+(unsigned)x;if(!(handwritingWordBits[bit>>3]&(1u<<(bit&7)))){x++;continue;}int start=x++;while(x<160){bit=(unsigned)y*160u+(unsigned)x;if(!(handwritingWordBits[bit>>3]&(1u<<(bit&7))))break;x++;}int left=12+start*296/160,right=12+x*296/160,top=44+y*100/64,bottom=44+(y+1)*100/64;tft.fillRect(left,top,max(1,right-left),max(1,bottom-top),TFT_WHITE);}}
}

static bool handwritingNotepadAction(int mode){
 const char*path="/DATA/NOTEPAD.TXT";
 if(!sdReady)return false;
 if(!SD.exists("/DATA")&&!SD.mkdir("/DATA"))return false;
 if(mode==0){
  if(!handwritingWord.length()||handwritingWord.indexOf('?')>=0)return false;
  File f=SD.open(path,FILE_APPEND);if(!f)return false;
  if(f.size()+handwritingWord.length()+1>8192){f.close();return false;}
  bool ok=f.write((const uint8_t*)handwritingWord.c_str(),handwritingWord.length())==handwritingWord.length();
  ok=ok&&f.write((uint8_t)'\n')==1;f.flush();f.close();notepadReadActive=false;return ok;
 }
 if(mode==1){
  if(!SD.exists(path))return false;
  File f=SD.open(path,FILE_READ);if(!f)return false;
  String data;while(f.available()&&data.length()<8192)data+=(char)f.read();f.close();
  while(data.endsWith("\n")||data.endsWith("\r"))data.remove(data.length()-1);
  int cut=data.lastIndexOf('\n');if(cut>=0)data.remove(cut);else data="";
  if(SD.exists(path))SD.remove(path);
  if(!data.length()){notepadReadActive=false;return true;}
  File out=SD.open(path,FILE_WRITE);if(!out)return false;
  bool ok=out.write((const uint8_t*)data.c_str(),data.length())==data.length();
  if(ok)ok=out.write((uint8_t)'\n')==1;out.flush();out.close();notepadReadActive=false;return ok;
 }
 if(mode==2){
  bool entering=!notepadReadActive;
  if(entering){notepadPage=0;notepadReadActive=true;}
  String data;File f=SD.open(path,FILE_READ);if(f){while(f.available()&&data.length()<8192)data+=(char)f.read();f.close();}
  if(!entering&&cyaVars[3]&&cyaVars[0]<100&&cyaVars[1]<48){notepadReadActive=false;return true;}
  if(!entering&&cyaVars[3]&&cyaVars[0]>=160){notepadPage++;}
  tft.fillRect(0,36,320,204,TFT_BLACK);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawString("SAVED WORDS",8,8,2);
  tft.drawString("Tap top-left to return",8,25,1);
  int line=0,row=0;String current;
  for(unsigned i=0;i<=data.length();i++){
   char c=i<data.length()?data[i]:'\n';
   if(c=='\r')continue;
   if(c=='\n'||current.length()>=30){
    if(row>=(int)notepadPage*9&&row<(int)notepadPage*9+9){tft.drawString(current,8,52+line*20,2);line++;}
    row++;current="";
   }else current+=c;
  }
  int pages=max(1,(row+8)/9);if(notepadPage>=pages)notepadPage=0;
  tft.drawString(String(notepadPage+1)+"/"+String(pages)+"  Tap right side for next page",8,222,1);
  return false;
 }
 return false;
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

static const char* cyaPathAt(const char* strings,uint32_t size,int32_t offset){
 if(offset<0||(uint32_t)offset>=size)return nullptr;const char*p=strings+offset;size_t remain=size-(uint32_t)offset;if(!memchr(p,0,remain))return nullptr;String path(p);if(!safePath(path)||path=="/")return nullptr;return p;
}
static void runApp(const String&path){
 handwritingFastText="";handwritingCandidateCount=0;
 if(!sdReady){toast("SD unavailable");return;}
 if(!safePath(path)||!path.endsWith(".cya")){toast("Invalid app path");return;}
 File f=SD.open(path,FILE_READ);if(!f){toast("Cannot open app");return;}
 CyaHeader h;
 if(f.read((uint8_t*)&h,sizeof(h))!=sizeof(h)||memcmp(h.magic,"CYA2",4)||h.version!=2||h.headerSize!=sizeof(h)||
    !h.codeSize||h.codeSize>32768||h.codeSize%sizeof(CyaInstruction)||h.stringSize>8192||
    h.stackWords<8||h.stackWords>128||h.codeOffset<sizeof(h)||
    (uint64_t)h.codeOffset+h.codeSize>(uint64_t)f.size()||h.stringOffset<(uint64_t)h.codeOffset+h.codeSize||(uint64_t)h.stringOffset+h.stringSize>(uint64_t)f.size()){
   f.close();toast("Bad CYA2 package");return;
 }
 uint8_t* code=(uint8_t*)malloc(h.codeSize);char* strings=(char*)malloc(h.stringSize+1);
 if(!code||!strings){if(code)free(code);if(strings)free(strings);f.close();toast("Not enough RAM");return;}
 bool loaded=f.seek(h.codeOffset)&&f.read(code,h.codeSize)==h.codeSize&&f.seek(h.stringOffset)&&f.read((uint8_t*)strings,h.stringSize)==h.stringSize;
 f.close();if(!loaded){free(code);free(strings);toast("App read failed");return;}strings[h.stringSize]=0;
 const uint32_t count=h.codeSize/sizeof(CyaInstruction);uint32_t pc=0,wake=0,lastFrame=millis();int sp=0;bool running=true,downPrev=false;uint32_t holdStart=0;
 memset(cyaVars,0,sizeof(cyaVars));memset(handwritingBits,0,sizeof(handwritingBits));handwritingPrevDown=false;if(cyaAppFileOpen){cyaAppFile.close();cyaAppFileOpen=false;}cyaBytesWritten=0;tft.fillScreen(TFT_BLACK);
 while(running){
  int tx=0,ty=0;bool down=false;cyaReadTouch(tx,ty,down);
  if(down&&tx<24&&ty<24){if(!holdStart)holdStart=millis();if(millis()-holdStart>1100)break;}else holdStart=0;
  if(wake){if((int32_t)(millis()-wake)<0){delay(3);continue;}wake=0;}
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
    case CYA_INKCLEAR:memset(handwritingBits,0,sizeof(handwritingBits));handwritingPrevDown=false;break;
    case CYA_INKMARK:handwritingMark(cyaVars[0],cyaVars[1],cyaVars[2]!=0);break;
    case CYA_INKSAVE:
      if(!cyaPop(a,sp)||!cyaPush((a>=32&&a<=126&&handwritingSave((uint8_t)a))?1:0,sp,h.stackWords))running=false;break;
    case CYA_INKMATCH:if(!cyaPush(handwritingMatch(),sp,h.stackWords))running=false;break;
    case CYA_INKRENDER:handwritingRender();break;
    case CYA_GLYPHTEXT:
      if(!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;
      else if(c>=32&&c<=126)tft.drawChar(a,b,(uint8_t)c,TFT_WHITE,TFT_BLACK,2);break;
    case CYA_INKCOUNT:
      if(!cyaPop(a,sp)||!cyaPush(handwritingCount((uint8_t)a),sp,h.stackWords))running=false;break;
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
    case CYA_WORDCLEAR:handwritingWordClear();handwritingWord="";handwritingCandidateCount=0;for(int k=0;k<3;k++)handwritingCandidates[k]="";tft.fillRect(8,54,212,166,TFT_BLACK);break;
    case CYA_WORDMARK:handwritingWordMark(cyaVars[0],cyaVars[1],cyaVars[2]!=0);break;
    case CYA_WORDRENDER:handwritingWordRender();break;
    case CYA_WORDMATCH:{
      int recognized=handwritingWordRecognize();
      int count=recognized>0?handwritingBuildCandidates(handwritingWord):0;
      if(!cyaPush(count,sp,h.stackWords))running=false;break;
    }
    case CYA_WORDCANDIDATE:{
      if(!cyaPop(c,sp)||!cyaPop(b,sp)||!cyaPop(a,sp))running=false;
      else if(a>=0&&a<handwritingCandidateCount){tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawString(handwritingCandidates[a],b,c,2);}
      break;
    }
    case CYA_WORDPICK:{
      if(!cyaPop(a,sp))running=false;
      else {bool ok=a>=0&&a<handwritingCandidateCount;if(ok)handwritingWord=handwritingCandidates[a];if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;}
      break;
    }
    case CYA_FASTMARK:handwritingFastMark(cyaVars[0],cyaVars[1],cyaVars[2]!=0);break;
    case CYA_FASTRENDER:handwritingFastRender();break;
    case CYA_FASTADD:if(!cyaPush(handwritingFastAdd()?1:0,sp,h.stackWords))running=false;break;
    case CYA_FASTPICK:if(!cyaPop(a,sp)||!cyaPush(handwritingFastPick(a)?1:0,sp,h.stackWords))running=false;break;
    case CYA_FASTSPACE:handwritingFastSpace();break;
    case CYA_FASTBACK:handwritingFastBack();break;
    case CYA_FASTSAVE:if(!cyaPush(handwritingFastSave()?1:0,sp,h.stackWords))running=false;break;
    case CYA_FASTTEXT:if(!cyaPop(b,sp)||!cyaPop(a,sp))running=false;else{tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawString(handwritingFastText,a,b,2);}break;
    case CYA_WORDTEXT:
      if(!cyaPop(b,sp)||!cyaPop(a,sp))running=false;
      else {tft.setTextColor(TFT_WHITE,TFT_BLACK);tft.drawString(handwritingWord,a,b,2);}break;
    case CYA_NOTEPAD:
      if(!cyaPop(a,sp)||!cyaPush(handwritingNotepadAction(a)?1:0,sp,h.stackWords))running=false;break;
    case CYA_BMPOPEN:{
      const char*p=cyaPathAt(strings,h.stringSize,in.imm);
      bool ok=p&&paintBmpOpen(p);if(!cyaPush(ok?1:0,sp,h.stackWords))running=false;break;
    }
    default:running=false;break;
   }
   if(!running)break;
   if(pc>=count)running=false;
   (void)here;
  }
  uint32_t elapsed=millis()-frameStart;if(elapsed<16)delay(16-elapsed);
 }
 if(cyaAppFileOpen){cyaAppFile.flush();cyaAppFile.close();cyaAppFileOpen=false;}if(paintCanvas){free(paintCanvas);paintCanvas=nullptr;}noTone(26);tft.fillScreen(TFT_BLACK);free(code);free(strings);home();
}
static void settings(){
 tft.fillScreen(theme.bg);header("Settings");
 tft.setTextColor(theme.text,theme.bg);tft.drawString("Appearance",12,43,2);
 tft.fillRoundRect(10,66,300,42,6,theme.panel);tft.setTextColor(theme.text,theme.panel);tft.drawString("Theme",20,79,2);tft.setTextColor(theme.accent2,theme.panel);tft.drawRightString("Default (iOS 6)",298,79,2);
 tft.fillRoundRect(10,116,300,34,6,theme.panelEdge);tft.setTextColor(TFT_WHITE,theme.panelEdge);tft.drawCentreString("CALIBRATE TOUCH",160,126,2);
 tft.setTextColor(theme.muted,theme.bg);tft.drawString(String("SD card: ")+(sdReady?"Ready":"Not found"),12,166,2);
 tft.fillRoundRect(165,190,145,34,6,theme.panelEdge);tft.setTextColor(theme.text,theme.panelEdge);tft.drawCentreString("HOME",237,200,2);
 uint32_t st=millis();while(millis()-st<30000){int x,y;if(getTouch(x,y)){if(y>=116&&y<155){if(calibrate())toast("Touch saved");else toast("Calibration cancelled");home();return;}if(y>=185){home();return;}}delay(10);}home();
}
static void ui(){
 int x,y;if(!getTouch(x,y))return;
 if(fileView){if(y<52&&x<90){if(currentPath!="/"){int k=currentPath.lastIndexOf('/');currentPath=k<=0?"/":currentPath.substring(0,k);files();}else home();return;}
  if(y>=60&&y<220){int row=(y-60)/35;File d=SD.open(currentPath);if(!d)return;File f=d.openNextFile();for(int i=0;f&&i<row;i++){f.close();f=d.openNextFile();}if(f){String n=f.name();bool dir=f.isDirectory();f.close();int k=n.lastIndexOf('/');if(k>=0)n=n.substring(k+1);if(dir){currentPath+=(currentPath=="/"?"":"/")+n;files();}else if(n.endsWith(".cya"))runApp(currentPath+(currentPath=="/"?"":"/")+n);else toast("Not an app package");}d.close();}return;}
 if(y>=92&&y<162){if(x<160){currentPath="/APPS";if(!sdReady||!SD.exists("/APPS"))toast("Create /APPS on SD");else files();}else settings();}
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
 Serial.begin(115200);Serial.setTimeout(50);SPI.begin(14,12,13,15);tft.init();tft.setRotation(3);tft.fillScreen(TFT_BLACK);pinMode(27,OUTPUT);digitalWrite(27,HIGH);touch.begin(SPI);touch.setRotation(3);loadCal();
 sdSPI.begin(SD_SCK,SD_MISO,SD_MOSI,SD_CS);sdReady=SD.begin(SD_CS,sdSPI,16000000);if(sdReady&&!SD.exists("/APPS"))SD.mkdir("/APPS");home();if(!calibrated)toast("Open Setup to calibrate touch");
}
void loop(){serialService();ui();if(toastUntil&&millis()<toastUntil){tft.fillRoundRect(30,194,260,25,6,TFT_DARKGREY);tft.setTextColor(TFT_WHITE,TFT_DARKGREY);tft.drawCentreString(toastText,160,200,2);}else if(toastUntil){toastUntil=0;home();}delay(8);}
