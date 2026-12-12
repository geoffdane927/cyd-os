#pragma once
// CYD-OS native application SDK (ESP32-024 / CYD-2432S024R).
// Native apps are compiled C++ firmware images and installed as separate
// Launcher-managed app slots. This is NOT an SD-card executable loader.
#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

extern TFT_eSPI tft;
extern XPT2046_Touchscreen touch;
extern bool sdReady;

namespace Cyd {
struct TouchPoint {
  bool down = false;
  int16_t rawX = 0;
  int16_t rawY = 0;
  int16_t x = 0;
  int16_t y = 0;
};
bool cydMapTouch(int16_t rawX,int16_t rawY,int16_t& x,int16_t& y);

inline TFT_eSPI& display() { return tft; }
inline uint32_t millisNow() { return ::millis(); }
inline uint32_t microsNow() { return ::micros(); }
inline void delayMs(uint32_t ms) { ::delay(ms); }
inline bool hasStorage() { return sdReady; }
inline File open(const char* path, const char* mode = FILE_READ) {
  if (!sdReady || !path || path[0] != '/') return File();
  return SD.open(path, mode);
}
inline bool touchRead(TouchPoint& out) {
  out.down = touch.touched();
  if (!out.down) return false;
  TS_Point p = touch.getPoint();
  out.rawX = p.x;
  out.rawY = p.y;
  cydMapTouch(out.rawX,out.rawY,out.x,out.y);
  return true;
}
// Tone output is deliberately pin-selectable: this CYD clone has no
// guaranteed onboard speaker. Connect a passive piezo/buzzer to a safe GPIO.
inline void toneOut(uint8_t pin, uint16_t hz, uint32_t durationMs = 0) {
  if (hz == 0) ::noTone(pin);
  else ::tone(pin, hz, durationMs);
}
inline void silence(uint8_t pin) { ::noTone(pin); }
inline void dacOut(uint8_t dacPin, uint8_t sample) {
  ::dacWrite(dacPin, sample); // ESP32 DAC pins are GPIO25 and GPIO26.
}
inline void clear(uint16_t color = TFT_BLACK) { tft.fillScreen(color); }
inline void pixel(int16_t x, int16_t y, uint16_t color) { tft.drawPixel(x,y,color); }
inline void line(int16_t x0,int16_t y0,int16_t x1,int16_t y1,uint16_t c) {
  tft.drawLine(x0,y0,x1,y1,c);
}
inline void rect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t c) {
  tft.drawRect(x,y,w,h,c);
}
inline void fillRect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t c) {
  tft.fillRect(x,y,w,h,c);
}
inline void circle(int16_t x,int16_t y,int16_t r,uint16_t c) {
  tft.drawCircle(x,y,r,c);
}
inline void fillCircle(int16_t x,int16_t y,int16_t r,uint16_t c) {
  tft.fillCircle(x,y,r,c);
}
inline void text(const String& value,int16_t x,int16_t y,uint8_t font=2,
                 uint16_t fg=TFT_WHITE,uint16_t bg=TFT_BLACK) {
  tft.setTextColor(fg,bg);
  tft.drawString(value,x,y,font);
}
} // namespace Cyd

// Implement this small lifecycle in a native app. Keep update() non-blocking;
// dtSeconds is elapsed wall time, not a guaranteed fixed timestep.
class CydApp {
public:
  virtual ~CydApp() = default;
  virtual const char* name() const = 0;
  virtual void begin() = 0;
  virtual void update(float dtSeconds) = 0;
  virtual void render() = 0;
  virtual void end() {}
};
