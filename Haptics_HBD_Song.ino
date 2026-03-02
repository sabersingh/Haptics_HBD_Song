#include <Wire.h>
#include "Adafruit_DRV2605.h"

Adafruit_DRV2605 drv;

// Set the tempo (Beats Per Minute)
int bpm = 120; 

// Note durations in milliseconds
int q = 60000 / bpm;       // Quarter note (standard beat)
int e = q / 2;             // Eighth note (fast beat)
int h = q * 2;             // Half note (long held beat)

void setup() {
  Serial.begin(9600);
  
  if (!drv.begin()) {
    Serial.println("Could not find DRV2605L");
    while (1);
  }
  
  drv.selectLibrary(1);
  drv.setMode(DRV2605_MODE_INTTRIG); 
}


void playBeat(int beatType) {
  // These are the 3 beats that can be played using this function:
  // 1 - Short Sharp, 2 - Rattling Texture, 3 - Gradual Fade out

  drv.stop();
  
  if (beatType == 1) {
    drv.setWaveform(0, 4);   // Effect 4: Sharp Click
  } 
  else if (beatType == 2) {
    drv.setWaveform(0, 12);  // Effect 12: Triple Click Strong
  } 
  else if (beatType == 3) {
    drv.setWaveform(0, 114); // Effect 114: Transition Ramp Down Long (Swell and fade)
  }
  else
    Serial.println("Not a valid beat type passed.");
  
  drv.setWaveform(1, 0);
  drv.go();
}

void loop() {
  playBeat(1); delay(e); // Hap
  playBeat(1); delay(e); // py
  playBeat(2); delay(q); // Birth
  playBeat(2); delay(q); // day
  playBeat(2); delay(q); // to
  playBeat(3); delay(h); // You!
  
  delay(q); // short pause
  
  playBeat(1); delay(e); // Hap
  playBeat(1); delay(e); // py
  playBeat(2); delay(q); // Birth
  playBeat(2); delay(q); // day
  playBeat(2); delay(q); // to
  playBeat(3); delay(h); // You!
  
  delay(q); // short pause
  
  playBeat(1); delay(e); // Hap
  playBeat(1); delay(e); // py
  playBeat(2); delay(q); // Birth
  playBeat(2); delay(q); // day
  playBeat(2); delay(q); // dear
  playBeat(2); delay(q); // some-
  playBeat(3); delay(q); // one
  
  delay(q); // short pause
  delay(h); // additional pause
  
  playBeat(1); delay(e); // Hap
  playBeat(1); delay(e); // py
  playBeat(2); delay(q); // Birth
  playBeat(2); delay(q); // day
  playBeat(2); delay(q); // to
  playBeat(3); delay(h); // You!

  delay(3000);
}