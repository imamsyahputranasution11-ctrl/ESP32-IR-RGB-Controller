/*
 * ESP32 IR RGB Controller
 *
 * Library : IRremote v3.x / v4.x (uses IrReceiver.decodedIRData API)
 * Board   : ESP32 DevKit
 *
 * Note: GPIO 2 is connected to the onboard LED / strapping pin on many ESP32
 * DevKit boards. If flashing or booting fails with the IR receiver attached,
 * reassign IR_PIN to another suitable GPIO (e.g., GPIO 4 or GPIO 15).
 */

#include <IRremote.h>

#define IR_PIN    2

#define RED_PIN   25
#define GREEN_PIN 26
#define BLUE_PIN  27

const unsigned long AUTO_INTERVAL_MS = 1000;

bool autoMode = false;
unsigned long previousMillis = 0;
int colorIndex = 0;

void showAutoColor(int index) {
  switch (index) {
    case 0:
      setColor(true, false, false);
      break;
    case 1:
      setColor(false, true, false);
      break;
    case 2:
      setColor(false, false, true);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  allOff();
}

void loop() {
  if (IrReceiver.decode()) {
    uint32_t code = IrReceiver.decodedIRData.decodedRawData;

    Serial.print("HEX : ");
    Serial.println(code, HEX);

    // Only change autoMode when a recognized button is received so
    // noise or repeat frames (0x0) do not interrupt auto mode.
    switch (code) {
      case 0xF20DFF00:      // Button 0: Off
        autoMode = false;
        allOff();
        Serial.println("OFF");
        break;

      case 0xF30CFF00:      // Button 1: Red
        autoMode = false;
        setColor(true, false, false);
        Serial.println("RED");
        break;

      case 0xE718FF00:      // Button 2: Green
        autoMode = false;
        setColor(false, true, false);
        Serial.println("GREEN");
        break;

      case 0xA15EFF00:      // Button 3: Blue
        autoMode = false;
        setColor(false, false, true);
        Serial.println("BLUE");
        break;

      case 0xF708FF00:      // Button 4: Auto RGB cycle
        autoMode = true;
        colorIndex = 0;
        previousMillis = millis();
        showAutoColor(colorIndex);
        colorIndex = 1;
        Serial.println("AUTO RGB");
        break;

      default:
        break;
    }

    IrReceiver.resume();
  }

  if (autoMode && (millis() - previousMillis >= AUTO_INTERVAL_MS)) {
    previousMillis = millis();
    showAutoColor(colorIndex);
    colorIndex = (colorIndex + 1) % 3;
  }
}

// Digital on/off control (replace with analogWrite/ledcWrite for PWM dimming)
void setColor(bool r, bool g, bool b) {
  digitalWrite(RED_PIN, r ? HIGH : LOW);
  digitalWrite(GREEN_PIN, g ? HIGH : LOW);
  digitalWrite(BLUE_PIN, b ? HIGH : LOW);
}

void allOff() {
  setColor(false, false, false);
}
