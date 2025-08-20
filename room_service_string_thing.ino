#include <FastLED.h>
#include <stdio.h>
#include <SPI.h>

#define LED_PIN_DATA 11
#define LED_PIN_CLOCK 13
#define NUM_LEDS 27 // Adjust this to the number of LEDs in your strip
#define BRIGHTNESS 155
#define POT_PIN A0
#define POT_PIN_EMOTION_TYPE A3
#define POT_PIN_COLOR A6
#define LED_TYPE APA102
#define COLOR_ORDER BGR

CRGB leds[NUM_LEDS];

// Define individual color constants
const CRGB LIGHT_BLUE = CRGB(0, 185, 241);
const CRGB ORANGE = CRGB(228, 74, 0);

CRGB colorArray1[] = {CRGB::DeepPink, CRGB::DeepPink, CRGB::DeepPink, CRGB::Black}; // sanity magenta orange[x] yellow green blue
CRGB colorArray2[] = {ORANGE, ORANGE, ORANGE, CRGB::Black};
CRGB colorArray3[] = {CRGB::Yellow, CRGB::Yellow, CRGB::Yellow, CRGB::Black};
CRGB colorArray4[] = {CRGB::Green, CRGB::Green, CRGB::Green, CRGB::Black};
CRGB colorArray5[] = {LIGHT_BLUE, LIGHT_BLUE, LIGHT_BLUE, CRGB::Black};

CRGB colorArray6[] = {CRGB::DeepPink, CRGB::Blue, CRGB::DeepPink, CRGB::Black}; // sanity magenta orange[x] yellow green blue
CRGB colorArray7[] = {CRGB::Orange, CRGB::Green, CRGB::Orange, CRGB::Black};
CRGB colorArray8[] = {CRGB::Yellow, CRGB::Magenta, CRGB::Yellow, CRGB::Black};
CRGB colorArray9[] = {CRGB(255,0,0), CRGB(0,255,0), CRGB(0,0,255), CRGB::Black};
CRGB colorArray10[] = {CRGB::Red, CRGB::Green, CRGB::Blue, CRGB::Black};

// Gradient color pairs - start and end colors for each gradient (high contrast, exciting colors)
CRGB gradientArray1[] = {CRGB::Magenta, CRGB::Cyan};        // Magenta to Cyan - very high contrast
CRGB gradientArray2[] = {CRGB::Red, CRGB::Blue};           // Red to Blue - classic contrast
CRGB gradientArray3[] = {CRGB::Orange, CRGB::Purple};      // Orange to Purple - warm to cool
CRGB gradientArray4[] = {CRGB::Lime, CRGB::DeepPink};      // Lime to Deep Pink - electric contrast
CRGB gradientArray5[] = {CRGB::Gold, CRGB::Navy};          // Gold to Navy - metallic drama

CRGB* pureEmotionsArrays[] = {colorArray6, colorArray7, colorArray8, colorArray9, colorArray10};
CRGB* mixedFeelingsArrays[] = {colorArray1, colorArray2, colorArray3, colorArray4, colorArray5};
CRGB* gradientArrays[] = {gradientArray1, gradientArray2, gradientArray3, gradientArray4, gradientArray5};

// Mode definitions
#define MODE_MIXED_FEELINGS 0
#define MODE_PURE_EMOTIONS 1
#define MODE_GRADIENT_STATIC 2
#define MODE_GRADIENT_CHASER 3

int prevColorIndex  = 0;
int prevBaseType = 7;
int prevBaseInterval = 0;

void setup() {
  delay(1000); // <---- add this line here, you can remove the "//" and beyond
  FastLED.addLeds<LED_TYPE, LED_PIN_DATA, LED_PIN_CLOCK, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(UncorrectedColor);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.setDither(false);
  FastLED.setMaxRefreshRate(0,false);
  FastLED.setCorrection(CRGB(128, 255, 255));
  Serial.begin(9600);  // Initialize serial communication for debugging
}

void loop() {
  pulseColors();
}

void pulseColors() {
  static unsigned long lastChange = 0;
  static int colorIndex = 0;
  unsigned long now = millis();
  
  // read the values
  int potRefreshSpeedValue = analogRead(POT_PIN);
  int potColorValue = analogRead(POT_PIN_COLOR);
  int potColorType = analogRead(POT_PIN_EMOTION_TYPE);
  
  // map the values. Base interval should be between 1 and 6 milliseconds
  int baseInterval = map(potRefreshSpeedValue, 900, 100, 2, 12);
  int colorArrayIndex = map(potColorValue, 0, 900, 0, 4);
  // Expand colorTypeIndex to handle 4 modes instead of 2
  int colorTypeIndex = map(potColorType, 0, 1023, 0, 3);

  if (colorArrayIndex != prevColorIndex) {
    //  Serial.print("potColorValeu: ");
    //  Serial.print(potColorValue); 
    //  Serial.print("  colorArrayIndex: ");
    //  Serial.println(colorArrayIndex); 
    //  prevColorIndex = colorArrayIndex;
  }
  if (baseInterval != prevBaseInterval) {
    // Serial.print("potRefreshSpeedValue: ");
    //  Serial.print(potRefreshSpeedValue); 
    // Serial.print("  baseInterval: ");
    //  Serial.println(baseInterval); 
    //  prevBaseInterval = baseInterval;
  }

  if (colorTypeIndex != prevBaseType) {
    // Serial.print("potColorType: ");
    //  Serial.print(potColorType); 
    // Serial.print("  colorTypeIndex: ");
    //  Serial.println(colorTypeIndex); 
    //  prevBaseType = colorTypeIndex;
  }

  // Handle different modes
  switch(colorTypeIndex) {
    case MODE_MIXED_FEELINGS:
      handleStrobeMode(mixedFeelingsArrays[colorArrayIndex], colorIndex, baseInterval, lastChange, now);
      break;
      
    case MODE_PURE_EMOTIONS:
      handleStrobeMode(pureEmotionsArrays[colorArrayIndex], colorIndex, baseInterval, lastChange, now);
      break;
      
    case MODE_GRADIENT_STATIC:
      handleGradientStatic(gradientArrays[colorArrayIndex], colorIndex, baseInterval, lastChange, now);
      break;
      
    case MODE_GRADIENT_CHASER:
      handleGradientPulse(gradientArrays[colorArrayIndex], colorIndex, baseInterval, lastChange, now);
      break;
  }
}

void handleStrobeMode(CRGB* currentColors, int& colorIndex, int baseInterval, unsigned long& lastChange, unsigned long now) {
  unsigned long interval = baseInterval;
  
  // if the color is "black" show it 3 times as long!
  if (currentColors[colorIndex] == CRGB::Black) {
    interval = baseInterval * 3; // Black color takes longer, e.g., 3 times the base interval
  }

  if (now - lastChange >= interval) {
    lastChange = now;
    colorIndex = (colorIndex + 1) % 4;  // Cycle through colors 
    for (int i = 0; i < NUM_LEDS; i++) {
      leds[i] = currentColors[colorIndex];
    }
    FastLED.show();
  }
}

void handleGradientStatic(CRGB* gradientColors, int& colorIndex, int baseInterval, unsigned long& lastChange, unsigned long now) {
  unsigned long interval = baseInterval;
  
  // Black intervals take only 1.5x as long (reduced from 3x for better persistence of vision)
  if (colorIndex == 1) { // Black phase
    interval = baseInterval * 1.5;
  }

  if (now - lastChange >= interval) {
    lastChange = now;
    colorIndex = (colorIndex + 1) % 2; // Toggle between gradient (0) and black (1)
    
    if (colorIndex == 0) {
      // Show gradient
      for (int i = 0; i < NUM_LEDS; i++) {
        // Calculate position along the strip (0.0 to 1.0)
        float position = (float)i / (float)(NUM_LEDS - 1);
        // Blend between start and end colors
        leds[i] = blend(gradientColors[0], gradientColors[1], position * 255);
      }
    } else {
      // Show black (strobe off)
      for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CRGB::Black;
      }
    }
    FastLED.show();
  }
}

void handleGradientPulse(CRGB* gradientColors, int& colorIndex, int baseInterval, unsigned long& lastChange, unsigned long now) {
  static float pulsePhase = 0;
  static int maskPosition = 0;
  static int maskWidth = NUM_LEDS / 2; // Larger mask covers about 1/2 of the strip
  static int chaseCounter = 0;
  unsigned long interval = baseInterval;
  
  // Black intervals take only 1.5x as long (same as mode 3)
  if (colorIndex == 1) { // Black phase
    interval = baseInterval * 1.5;
  }
  
  if (now - lastChange >= interval) {
    lastChange = now;
    colorIndex = (colorIndex + 1) % 2; // Toggle between gradient (0) and black (1)
    
    if (colorIndex == 0) {
      // Show gradient with traveling mask
      
      // Slow down the mask movement - only move every 3rd cycle
      chaseCounter++;
      if (chaseCounter >= 3) {
        maskPosition = (maskPosition + 1) % (NUM_LEDS + maskWidth);
        chaseCounter = 0;
      }
      
      // Update pulse phase for gradient animation
      pulsePhase += 0.1;
      if (pulsePhase >= 2 * PI) pulsePhase = 0;
      
      // Create a pulsing gradient effect
      float pulseValue = (sin(pulsePhase) + 1.0) / 2.0; // Normalize to 0-1
      
      for (int i = 0; i < NUM_LEDS; i++) {
        // Check if this LED is under the black mask
        bool underMask = (i >= maskPosition - maskWidth && i < maskPosition);
        
        if (underMask) {
          // LED is under the traveling black mask
          leds[i] = CRGB::Black;
        } else {
          // LED shows the gradient with pulse effect
          float position = (float)i / (float)(NUM_LEDS - 1);
          
          // Add wave effect to the gradient
          float wavePosition = position + sin(pulsePhase + position * 4) * 0.3;
          wavePosition = constrain(wavePosition, 0.0, 1.0);
          
          // Blend between start and end colors with wave effect
          leds[i] = blend(gradientColors[0], gradientColors[1], wavePosition * 255);
          
          // Apply overall pulse brightness
          leds[i].fadeToBlackBy(255 - (pulseValue * 255));
        }
      }
    } else {
      // Show black (strobe off) - same as modes 2 and 3
      for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CRGB::Black;
      }
    }
    
    FastLED.show();
  }
}