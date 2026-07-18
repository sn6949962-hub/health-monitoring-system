#include <PulseSensorPlayground.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pin Definitions
const int PulseWire = 15;      // Pulse Sensor Signal Pin
const int LED_PIN = 2;          // LED
const int BUZZER_PIN = 4;      // Buzzer

PulseSensorPlayground pulseSensor;

int Threshold = 550;

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Failed");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("Heart");
  display.println("Monitor");
  display.display();

  pulseSensor.analogInput(PulseWire);
  pulseSensor.setThreshold(Threshold);

  if (pulseSensor.begin()) {
    Serial.println("Pulse Sensor Started");
  }
}

void loop() {

  int BPM = pulseSensor.getBeatsPerMinute();

  if (pulseSensor.sawStartOfBeat()) {

    Serial.print("BPM: ");
    Serial.println(BPM);

    digitalWrite(LED_PIN, HIGH);
    delay(50);
    digitalWrite(LED_PIN, LOW);

    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(0,0);
    display.print("BPM");

    display.setTextSize(3);
    display.setCursor(20,30);
    display.print(BPM);
    display.display();

    if (BPM > 120 || BPM < 50) {

      digitalWrite(BUZZER_PIN, HIGH);
      delay(500);
      digitalWrite(BUZZER_PIN, LOW);

    }

  }

  delay(20);
}