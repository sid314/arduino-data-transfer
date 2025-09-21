#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TX_DATA PC13
#define TX_CLOCK PC14
// transmit rate in bits per second
#define TX_RATE 5

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


void transmitMessage(const char *message) {


  //wait for pi to start up
  delay(1000);


  for (int byte_idx = 0; byte_idx < strlen(message); byte_idx++) {

    char tx_byte = message[byte_idx];
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(message);
    display.setCursor(byte_idx * 6, 5);
    display.println("_");
    display.display();

    //0x80 = 128 in decimal = 10000000 in binary

    for (int bit_idx = 0; bit_idx < 8; bit_idx++) {
      bool tx_bit = tx_byte & (0x80 >> bit_idx);

      // sending data bit
      digitalWrite(TX_DATA, tx_bit);
      delayMicroseconds((1000000 / TX_RATE) / 2);

      //updating the display
      display.setCursor(bit_idx * 6, 14);
      display.println(tx_bit ? "1" : "0");
      display.display();

      //pulsing the clock
      digitalWrite(TX_CLOCK, HIGH);
      delayMicroseconds((1000000 / TX_RATE) / 2);
      digitalWrite(TX_CLOCK, LOW);
    }
  }
  digitalWrite(TX_DATA, LOW);
}

void setup() {

  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(0.5);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.display();
  pinMode(TX_DATA, OUTPUT);
  pinMode(TX_CLOCK, OUTPUT);
  transmitMessage("Hello, world!");
}

void loop() {

  //  delay(1000);
  //  transmitMessage("Bye, world!");
  //  delay(1000);
}
