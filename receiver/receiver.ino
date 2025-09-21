#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define RX_DATA D16
#define RX_CLOCK D17
// transmit rate in bits per second
// #define RX_RATE 5

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

char message[16];
volatile byte rx_byte = 0;
volatile int bit_postion = 0;
volatile int cursor_position = 0;
volatile bool update_lcd = true;
volatile bool clear_display = false;

void setup() {

  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.display();
  pinMode(RX_DATA, INPUT);
  strcpy(message, "");
  attachInterrupt(digitalPinToInterrupt(RX_CLOCK), onClockPulse, RISING);
}

void onClockPulse() {

  bool rx_bit = digitalRead(RX_DATA);

  if (bit_postion == 8) {
    clear_display = true;
    rx_byte = 0;
    bit_postion = 0;
  }

  if (rx_bit) {
    rx_byte |= (0x80 >> bit_postion);
  }

  bit_postion += 1;

  if (bit_postion == 8) {
    strncat(message, (const char *)&rx_byte, 1);
    cursor_position++;
  }
  update_lcd = true;
}

void loop() {
  if (clear_display) {
    clear_display = false;
    display.clearDisplay();
  }
  if (update_lcd) {

    update_lcd = false;
    display.setCursor(0, 0);
    display.println(message);
    display.setCursor(cursor_position * 6, 5);
    display.println("_");

    for (int i = 0; i < 8; i++) {
      display.setCursor(i * 6, 14);
      if (i < bit_postion) {
        display.println(rx_byte & (0x80 >> i) ? "1" : "0");
      } else {

        display.println(" ");
      }
      display.display();
    }
  }
}
