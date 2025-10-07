#include <Arduino.h>
#include <FastLED.h>
#include <M5_PbHub.h>


CRGB pixelAtom;
//CRGB keyPixel;
M5_PbHub myPbHub;
#define BROCHE_ATOM_FIL_BLANC 32
#define MA_BROCHE_BOUTON 39
#define BROCHE_ATOM_FIL_JAUNE 26
#define CANAL_KEY_UNIT 0

void setup() {
  Serial.begin(115200);
 // FastLED.addLeds< WS2812, BROCHE_ATOM_FIL_JAUNE , GRB >(&keyPixel, 1);
  pinMode( MA_BROCHE_BOUTON , INPUT ); 
  FastLED.addLeds< WS2812, 27, GRB >(&pixelAtom, 1); 
  pinMode( BROCHE_ATOM_FIL_BLANC , INPUT_PULLUP );

  Wire.begin();
  myPbHub.begin();
  
  myPbHub.setPixelCount( CANAL_KEY_UNIT, 1);
}

void loop() {
  
  //int maLectureKey= digitalRead( BROCHE_ATOM_FIL_BLANC );
  int maLectureKey = myPbHub.digitalRead(CANAL_KEY_UNIT);
  if(maLectureKey == 0) {
    int rouge = random(0, 151);
    int vert = random(0, 121);
    //keyPixel = CRGB(rouge, vert,0);
    myPbHub.setPixelColor(CANAL_KEY_UNIT, 0, rouge, vert, 0);

  }else {
    
    //keyPixel =CRGB(0, 0,0);
    myPbHub.setPixelColor(CANAL_KEY_UNIT, 0, 0, 0, 0);

  }
  FastLED.show();
  int maLectureBouton = digitalRead( MA_BROCHE_BOUTON );
  if(maLectureBouton == 0) {
    pixelAtom = CRGB(255, 225,0);

  }else {

    pixelAtom =CRGB(0, 0,0);

  }
  FastLED.show();
  delay(20);
}