#include <IRremote.h>

#define IR_PIN    2

#define RED_PIN   25
#define GREEN_PIN 26
#define BLUE_PIN  27

bool autoMode = false;
unsigned long previousMillis = 0;
int colorIndex = 0;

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

    autoMode = false;

    switch (code) {

      case 0xF20DFF00:      // Tombol 0
        allOff();
        Serial.println("OFF");
        break;

      case 0xF30CFF00:      // Tombol 1
        setColor(255,0,0);
        Serial.println("RED");
        break;

      case 0xE718FF00:      // Tombol 2
        setColor(0,255,0);
        Serial.println("GREEN");
        break;

      case 0xA15EFF00:      // Tombol 3
        setColor(0,0,255);
        Serial.println("BLUE");
        break;

      case 0xF708FF00:      // Tombol 4
        autoMode = true;
        Serial.println("AUTO RGB");
        break;
    }

    IrReceiver.resume();
  }

  if (autoMode) {

    if (millis() - previousMillis >= 1000) {

      previousMillis = millis();

      switch (colorIndex) {

        case 0:
          setColor(255,0,0);
          break;

        case 1:
          setColor(0,255,0);
          break;

        case 2:
          setColor(0,0,255);
          break;
      }

      colorIndex++;

      if (colorIndex > 2)
        colorIndex = 0;
    }
  }

}

void setColor(int r, int g, int b) {

  digitalWrite(RED_PIN, r > 0);
  digitalWrite(GREEN_PIN, g > 0);
  digitalWrite(BLUE_PIN, b > 0);

}

void allOff() {

  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);

}
