#include <Adafruit_NeoPixel.h>
#include <Encoder.h>

#define LED_COUNT 300
#define START_FROM 68 // don't show pixels below this
#define END_AT 300 // don't show pixels above this

#define LED_PIN 2

// Rot.Enc |  Color   | Arduino |  Pin
// --------+----------+---------+----------
// Gnd     |  Blue    |  Gnd    |  Gnd
// +       |  Red     |  3V3    |  3.3V
// SW      |  Black   |  D7     |  GPIO13
// DT      |  Yellow  |  D6     |  GPIO12
// CLK     |  Orange  |  D5     |  GPIO14

#define SW_PIN 13
#define DT_PIN 12
#define CLK_PIN 14

#define DEGREES (65536 / 360) // Because who wants to measure with a 65k pie?

Encoder myEnc(DT_PIN, CLK_PIN);
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// setup() function -- runs once at startup --------------------------------

void setup() {
  pinMode(SW_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  strip.begin();      // INITIALIZE NeoPixel strip object (REQUIRED)
  strip.show();       // Turn OFF all pixels ASAP
  strip.setBrightness(255); // Can maybe remove
}

uint8_t colors[] = {
  1, 1, 1, // white
  1, 0, 0, // red
  0, 1, 0, // green
  0, 0, 1, // blue
  1, 1, 0, // yellow
  0, 1, 1, // cyan
  1, 0, 1  // magenta
};
typedef enum : uint8_t {
	MODE_PUMPKINS,
	MODE_RAINBOW,
	MODE_FIRE,
	MODE_SNOWFIRE,
	MODE_PEPPERMINT,
	MODE_TECHCONNECTIONS,
  NUM_MODES
} Mode;
int mode = MODE_PUMPKINS;

int stripSize = END_AT - START_FROM;

void modeToggle () {
  mode = (mode + 1) % NUM_MODES;
  String message = "Mode Toggle: ";
  message += mode;
  Serial.println(message);
}

int rainbowDuration = 30000;
void meRainbow(uint8_t brightness = 255) {
  float mill = millis() % rainbowDuration;
  float phase = mill / rainbowDuration;
  float hueStep = 1.0 / stripSize;
  for (long i = START_FROM; i < END_AT; i += 1) {
      int hue = 65536 * (phase + hueStep * i);
      int color = strip.ColorHSV(hue, 255, brightness);
      strip.setPixelColor(i, strip.gamma32(color));
  }
  // old version:

  // int interval = 282;
  // for (long firstPixelHue = 0; firstPixelHue < 65536; firstPixelHue += interval) {
  //   for (long i = 0; i < stripSize; i) {
  //     int color = strip.ColorHSV(firstPixelHue + interval * i, 255, brightness);
  //     strip.setPixelColor(i, color);
  //   }
  // }
}

void fire(uint8_t brightness = 255) {
  for (int i = START_FROM; i < END_AT; i += 1) {
    if (random(50) == 0) { // 20% of the time the pixel will change
      uint32_t color = strip.ColorHSV(
        DEGREES * random(8, 18), // orange range?
        255, // max saturation
        random(brightness/8, brightness) // random brightness between 12.5% and 100%
      );
      strip.setPixelColor(i, color);
    }
  }
}
void snowFire(uint8_t brightness = 255) {
  for (int i = START_FROM; i < END_AT; i += 1) {
    if (random(50) == 0) { // 20% of the time the pixel will change
      // default color is straight blue
      uint32_t color = strip.ColorHSV(
        DEGREES * 240, // straight blue
        220, // max saturation
        brightness // max brightness/value
      );
      // but 50% of the time it'll be something else instead
      if (random(2) == 0) {
        // but 50% will are instead a random saturation from blue to white
        if (random(2) == 0) {
          color = strip.ColorHSV(
            DEGREES * 240, // straight blue
            random(0,220), // random blue-to-whiteness
            brightness // max brightness/value
          );
        } else {
          color = strip.Color(0,0,0);
        }
      }
      strip.setPixelColor(i, color);
    }
  }
}

void marchShapes(uint32_t shape[], int shapeLength, int delay = 0, uint8_t brightness = 255, uint8_t stripeWidth = 1) {
  int totalStripesSize = stripeWidth * shapeLength;
  int count = delay == 0 ? 0 : (millis()/delay) % totalStripesSize;
  for (int i = START_FROM; i < END_AT; i += 1) {
    int which = count / stripeWidth;
    strip.setPixelColor(i, shape[which]);
    count = (count + 1) % totalStripesSize;
  }
}

void peppermint(uint8_t brightness = 255) {
  int width = 12;
  int delay = 400;
  int shapeLength = 4;
  uint32_t shape[] = {
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(0, 255, brightness)),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(0, 0, brightness)),
  };
  marchShapes(shape, shapeLength, delay, brightness, width);
}

void pumpkins(uint8_t brightness = 255) {
  int width = 8;
  int delay = 500;
  int shapeLength = 20;
  uint32_t shape[] = {
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(25 *DEGREES, 255, brightness)), // orange
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(45 *DEGREES, 255, brightness)), // yellow
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(25 *DEGREES, 255, brightness)), // orange
    strip.gamma32(strip.ColorHSV(25 *DEGREES, 255, brightness)), // orange
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(45 *DEGREES, 255, brightness)), // yellow
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(25 *DEGREES, 255, brightness)), // orange
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(330 *DEGREES, 255, brightness*0.3)), // mauve
    strip.gamma32(strip.ColorHSV(330 *DEGREES, 255, brightness*0.3)), // mauve
  };
  marchShapes(shape, shapeLength, delay, brightness, width);
}

void techConnections(uint8_t brightness = 255) {
  int width = 5;
  int delay = 0;
  int shapeLength = 24;
  uint32_t shape[] = {
    strip.gamma32(strip.ColorHSV(5 *DEGREES, 255, brightness)), // red
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(214 *DEGREES, 88 *255/100, 70 *brightness/100)), // blue
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(45 *DEGREES, 255, brightness)), // yellow
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.gamma32(strip.ColorHSV(100 *DEGREES, 255, 85 *brightness/100)), // green
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
    strip.Color(0,0,0),
  };
  marchShapes(shape, shapeLength, delay, brightness, width);
}

// void peppermintOrig(uint8_t brightness = 255, uint8_t stripeSize = 1) {
//   int doubleStripeSize = stripeSize * 2;
//   int mill = (millis()/peppermintDelay) % doubleStripeSize;
//   uint32_t red = strip.ColorHSV(0, 255, brightness);
//   uint32_t gammaRed = strip.gamma32(red);
//   uint32_t white = strip.ColorHSV(0, 0, brightness);
//   uint32_t gammaWhite = strip.gamma32(white);
//   int count = mill; // or start at 0 to never move
//   for (int i = START_FROM; i < END_AT; i += 1) {
//     if (count % stripeSize == count) {
//       strip.setPixelColor(i, gammaRed);
//     } else {
//       strip.setPixelColor(i, gammaWhite);
//     }
//     count = (count + 1) % doubleStripeSize;
//   }
// }

long oldPosition = 0;
bool lastSwitchState = false;
uint8_t dialBrightness = 255;

// loop() function -- runs repeatedly as long as board is on ---------------
void loop() {
  String message = "STARTUP";
  // Serial.println(message);

  // detect dial turns
  int diff = 0;
  long newPosition = myEnc.read();
  if (newPosition != oldPosition) {
    message = "Rotary Value: ";
    message += newPosition;
    Serial.println(message);

    // get the dial change
    diff = newPosition - oldPosition;
    oldPosition = newPosition;
  }
  dialBrightness = dialBrightness + diff * 4;

  // detect button presses
  bool newSwitchState = digitalRead(SW_PIN);
  if(newSwitchState != lastSwitchState) {
    if (newSwitchState == 0) { // button is pressed down
      modeToggle();
    }
    lastSwitchState = newSwitchState;
  }

  // which colors?
  if (mode == MODE_RAINBOW) {
    meRainbow(dialBrightness);
  } else if (mode == MODE_FIRE) {
    fire(dialBrightness);
  } else if (mode == MODE_SNOWFIRE) {
    snowFire(dialBrightness);
  } else if (mode == MODE_PEPPERMINT) {
    peppermint(dialBrightness);
  } else if (mode == MODE_PUMPKINS) {
    pumpkins(dialBrightness);
  } else if (mode == MODE_TECHCONNECTIONS) {
    techConnections(dialBrightness);
  }
  strip.show();
}