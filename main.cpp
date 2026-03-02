#include <avr/io.h>
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>
#include <SPI.h>

#define BUTTON 2

enum DisplayConfig {
    TFT_CS  = 10,
    TFT_DC  = 9,
    TFT_RST = 8
};

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

void refresh_screen() {
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(0, 0);
}

void setup() {
    Serial.begin(115200);
    pinMode(BUTTON, INPUT_PULLUP);
    
    tft.initR(INITR_144GREENTAB);
    refresh_screen();

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);
}

void loop() {
    if (digitalRead(BUTTON) == HIGH) {
        refresh_screen();
        Serial.write('\0');
        delay(500);
    }
    
    if (Serial.available() > 0) {
        tft.print((char)Serial.read());
    }
}
