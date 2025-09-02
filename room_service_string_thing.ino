#include <FastLED.h>
#include <stdio.h>
#include <SPI.h>

#define LED_PIN_DATA 11
#define LED_PIN_CLOCK 13
#define NUM_LEDS 27 // Adjust this to the number of LEDs in your strip
#define BRIGHTNESS 155
#define POT_PIN A0
#define POT_PIN_COLOR A3
#define POT_PIN_MODE A6
#define POT_PIN_FOURTH A5
#define LED_TYPE APA102
#define COLOR_ORDER BGR

CRGB leds[NUM_LEDS];

// Define individual color constants
const CRGB LIGHT_BLUE = CRGB(0, 185, 241);
const CRGB ORANGE = CRGB(228, 74, 0);

CRGB colorArray1[] = {CRGB::DeepPink, CRGB::DeepPink, CRGB::DeepPink, CRGB::Black};
CRGB colorArray2[] = {ORANGE, ORANGE, ORANGE, CRGB::Black};
CRGB colorArray3[] = {CRGB::Yellow, CRGB::Yellow, CRGB::Yellow, CRGB::Black};
CRGB colorArray4[] = {CRGB::Green, CRGB::Green, CRGB::Green, CRGB::Black};
CRGB colorArray5[] = {LIGHT_BLUE, LIGHT_BLUE, LIGHT_BLUE, CRGB::Black};

CRGB colorArray6[] = {CRGB::DeepPink, CRGB::Blue, CRGB::DeepPink, CRGB::Black};
CRGB colorArray7[] = {CRGB::Orange, CRGB::Green, CRGB::Orange, CRGB::Black};
CRGB colorArray8[] = {CRGB::Yellow, CRGB::Magenta, CRGB::Yellow, CRGB::Black};
CRGB colorArray9[] = {CRGB(255,0,0), CRGB(0,255,0), CRGB(0,0,255), CRGB::Black};
CRGB colorArray10[] = {CRGB::Red, CRGB::Green, CRGB::Blue, CRGB::Black};

// Gradient color pairs - start and end colors for each gradient (high contrast, exciting colors)
CRGB gradientArray1[] = {CRGB::Magenta, CRGB::Cyan};        // Magenta to Cyan - very high contrast
CRGB gradientArray2[] = {CRGB::Red, CRGB::Blue};           // Red to Blue - classic contrast
CRGB gradientArray3[] = {CRGB::Orange, CRGB::Purple};      // Orange to Purple - warm to cool
CRGB gradientArray4[] = {CRGB::Lime, CRGB::DeepPink};      // Lime to Deep Pink - electric contrast
CRGB gradientArray5[] = {CRGB::Red, CRGB::Red};            // Rainbow - special case (will be handled differently)

CRGB* pureEmotionsArrays[] = {colorArray6, colorArray7, colorArray8, colorArray9, colorArray10};
CRGB* mixedFeelingsArrays[] = {colorArray1, colorArray2, colorArray3, colorArray4, colorArray5};
CRGB* gradientArrays[] = {gradientArray1, gradientArray2, gradientArray3, gradientArray4, gradientArray5};

// Mode definitions
#define MODE_MIXED_FEELINGS 0
#define MODE_PURE_EMOTIONS 1
#define MODE_GRADIENT_STATIC 2
#define MODE_GRADIENT_TRAVELING 3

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
  int potColorValue = analogRead(POT_PIN_COLOR);         // Second knob now controls color
  int potColorType = analogRead(POT_PIN_MODE);           // Third knob now controls mode
  int potFourthValue = analogRead(POT_PIN_FOURTH);       // Fourth knob - not used yet
  
  // map the values. Base interval should be between 1 and 6 milliseconds
  int baseInterval = map(potRefreshSpeedValue, 900, 100, 2, 12);
  int colorArrayIndex = map(potColorValue, 0, 900, 0, 4);
  // Expand colorTypeIndex to handle 4 modes
  int colorTypeIndex = map(potColorType, 0, 1023, 0, 3);
  // Map animation speed - better range for visual control
  float animationSpeed = map(potFourthValue, 0, 1023, 1, 100) / 1000.0; // Range: 0.001 to 0.1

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
      
    case MODE_GRADIENT_TRAVELING:
      handleGradientTraveling(gradientArrays[colorArrayIndex], colorIndex, baseInterval, lastChange, now, animationSpeed);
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
        
        // Check if this is the rainbow gradient (gradientArray5)
        if (gradientColors == gradientArray5) {
          // Create rainbow using HSV color space
          uint8_t hue = position * 255; // Full hue range across the strip
          leds[i] = CHSV(hue, 255, 255); // Full saturation and brightness
        } else {
          // Regular two-color blend
          leds[i] = blend(gradientColors[0], gradientColors[1], position * 255);
        }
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

void handleGradientTraveling(CRGB* gradientColors, int& colorIndex, int baseInterval, unsigned long& lastChange, unsigned long now, float animationSpeed) {
  static float gradientOffset = 0;
  static unsigned long lastAnimationUpdate = 0;
  unsigned long interval = baseInterval;
  
  // Black intervals take only 1.5x as long (same as static gradient mode)
  if (colorIndex == 1) { // Black phase
    interval = baseInterval * 1.5;
  }

  // Update animation independently of strobe timing
  if (now - lastAnimationUpdate >= 10) { // Update animation every 10ms for smooth movement
    lastAnimationUpdate = now;
    gradientOffset += animationSpeed; // Only controlled by 4th knob
    if (gradientOffset >= 2.0) gradientOffset = 0; // Reset when it completes a cycle
  }

  if (now - lastChange >= interval) {
    lastChange = now;
    colorIndex = (colorIndex + 1) % 2; // Toggle between gradient (0) and black (1)
    
    if (colorIndex == 0) {
      // Show traveling gradient
      
      for (int i = 0; i < NUM_LEDS; i++) {
        // Calculate position along the strip with traveling offset
        float position = ((float)i / (float)(NUM_LEDS - 1)) + gradientOffset;
        
        // Create repeating gradient pattern
        position = fmod(position, 1.0); // Keep position between 0.0 and 1.0
        
        // Check if this is the rainbow gradient (gradientArray5)
        if (gradientColors == gradientArray5) {
          // Create traveling rainbow using HSV color space
          uint8_t hue = position * 255; // Full hue range with traveling offset
          leds[i] = CHSV(hue, 255, 255); // Full saturation and brightness
        } else {
          // Regular two-color blend with traveling effect
          leds[i] = blend(gradientColors[0], gradientColors[1], position * 255);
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