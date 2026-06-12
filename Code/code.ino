// =====================================================
// INFINITY LED CUBE – FINAL STABLE VERSION
// Data Pin = 3
// Smooth • Continuous • 10 Animations • FastLED
// =====================================================

#include <FastLED.h>

#define DATA_PIN 3   // <<< changed to pin 3
#define LED_TYPE WS2812B
#define COLOR_ORDER GRB

#define LEDS_PER_SEGMENT 5
#define SEGMENTS 12
#define NUM_LEDS (LEDS_PER_SEGMENT * SEGMENTS)
#define SAFE_PIXEL NUM_LEDS

#define BRIGHTNESS 110

CRGB leds[NUM_LEDS + 1];

uint8_t mode = 0;


// =====================================================
// XYZ → INDEX
// =====================================================

uint8_t xyz(uint8_t x, uint8_t y, uint8_t z) {

  uint8_t lps = LEDS_PER_SEGMENT;

  if ((x==0||x==lps+1)&&(y==0||y==lps+1)&&(z==0||z==lps+1)) return SAFE_PIXEL;

  if (y==0 && z==0) return x-1;
  if (x==lps+1 && z==0) return lps+y-1;
  if (y==lps+1 && z==0) return 3*lps-x;
  if (x==0 && z==0) return 4*lps-y;

  if (x==0 && y==0) return 4*lps+z-1;
  if (x==lps+1 && y==0) return 5*lps+z-1;
  if (x==lps+1 && y==lps+1) return 6*lps+z-1;
  if (x==0 && y==lps+1) return 7*lps+z-1;

  if (y==lps+1 && z==lps+1) return 8*lps+x-1;
  if (x==lps+1 && z==lps+1) return 9*lps+(lps-y);
  if (y==0 && z==lps+1) return 10*lps+(lps-x);
  if (x==0 && z==lps+1) return 11*lps+y-1;

  return SAFE_PIXEL;
}


// =====================================================
// SETUP
// =====================================================

void setup() {
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS+1);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 2000);
}


// =====================================================
// ANIMATIONS
// =====================================================

void lineFollow() {
  static uint16_t p=0;
  fadeToBlackBy(leds,NUM_LEDS,50);
  leds[p]=CHSV(millis()/4,255,255);
  p=(p+1)%NUM_LEDS;
}

void triLineFollow() {
  static uint16_t p=0;
  fadeToBlackBy(leds,NUM_LEDS,40);
  leds[p]=CRGB::Red;
  leds[(p+20)%NUM_LEDS]=CRGB::Green;
  leds[(p+40)%NUM_LEDS]=CRGB::Blue;
  p=(p+1)%NUM_LEDS;
}

void lineBounce() {
  static int p=0,dir=1;
  fadeToBlackBy(leds,NUM_LEDS,60);
  leds[p]=CRGB::Cyan;
  p+=dir;
  if(p<=0||p>=NUM_LEDS-1) dir=-dir;
}

void edgeColorWipe() {
  static uint8_t hue=0;
  for(int i=0;i<NUM_LEDS;i++)
    leds[i]=CHSV(hue+(i/LEDS_PER_SEGMENT)*30,255,255);
  hue++;
}

void hyperPlane() {
  fadeToBlackBy(leds,NUM_LEDS,35);
  uint8_t z=beatsin8(30,1,5);
  for(uint8_t x=1;x<=5;x++)
    for(uint8_t y=1;y<=5;y++){
      uint8_t i=xyz(x,y,z);
      if(i!=SAFE_PIXEL) leds[i]=CRGB::Aqua;
    }
}

void hyperDiagonal() {
  uint16_t t=millis()/6;
  for(uint8_t x=1;x<=5;x++)
    for(uint8_t y=1;y<=5;y++)
      for(uint8_t z=1;z<=5;z++){
        uint8_t i=xyz(x,y,z);
        if(i!=SAFE_PIXEL)
          leds[i]=CHSV(96,255,sin8((x+y+z)*35+t));
      }
}

void cornerPulse() {
  uint16_t t=millis()/5;
  for(uint8_t x=1;x<=5;x++)
    for(uint8_t y=1;y<=5;y++)
      for(uint8_t z=1;z<=5;z++){
        uint8_t i=xyz(x,y,z);
        if(i!=SAFE_PIXEL){
          uint8_t d=x+y+z;
          leds[i]=CHSV(0,255,sin8(d*30+t));
        }
      }
}

void cyberSpark() {
  fadeToBlackBy(leds,NUM_LEDS,35);
  for(int k=0;k<4;k++)
    leds[random16(NUM_LEDS)]=CHSV(random8(),255,255);
}

void dna() {
  uint16_t t=millis()/5;
  for(int i=0;i<NUM_LEDS;i++){
    uint8_t v=sin8(i*12+t);
    leds[i]=CHSV(i*5,255,v);
  }
}

void strobe() {
  static bool on=false;
  if(millis()%120<20) on=!on;
  fill_solid(leds,NUM_LEDS,on?CRGB::White:CRGB::Black);
}


// =====================================================
// LOOP – continuous switching
// =====================================================

void loop() {

  static unsigned long lastChange=0;

  if(millis()-lastChange>3000){
    lastChange=millis();
    mode++;
    if(mode>=10) mode=0;
  }

  switch(mode){
    case 0: lineFollow(); break;
    case 1: triLineFollow(); break;
    case 2: lineBounce(); break;
    case 3: edgeColorWipe(); break;
    case 4: hyperPlane(); break;
    case 5: hyperDiagonal(); break;
    case 6: cornerPulse(); break;
    case 7: cyberSpark(); break;
    case 8: dna(); break;
    case 9: strobe(); break;
  }

  FastLED.show();
  FastLED.delay(8);
}