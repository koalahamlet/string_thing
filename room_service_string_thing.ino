#include <FastLED.h>
#include <stdio.h>
#include <SPI.h>

#define LED_PIN_DATA 11
#define LED_PIN_CLOCK 13
#define NUM_LEDS 128 // Adjust this to the number of LEDs in your strip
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

CRGB* pureEmotionsArrays[] = {colorArray6, colorArray7, colorArray8, colorArray9, colorArray10};
CRGB* mixedFeelingsArrays[] = {colorArray1, colorArray2, colorArray3, colorArray4, colorArray5};

int prevColorIndex  = 0;
int prevBaseType = 7;
int prevBaseInterval = 0;

  // leds[0] = CRGB(128, 0, 255);             // Custom purple color for the first LED
  // leds[1] = CRGB(0, 255, 128);             // Custom teal color for the second LED
  // leds[2] = CRGB(255, 128, 0);             // Custom orange color for the third LED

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
  int colorTypeIndex = map(potColorType, 0, 600, 0, 1);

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

  unsigned long interval = baseInterval;
  CRGB* currentColors;
  
  if (colorTypeIndex >= 1) {
    currentColors = pureEmotionsArrays[colorArrayIndex];
  } else  {
    currentColors = mixedFeelingsArrays[colorArrayIndex];
  }
  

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