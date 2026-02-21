#include <avr/io.h>
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>
#include <SPI.h>

enum DisplayConfig {
    TFT_CS  = 10,
    TFT_DC  = 9,
    TFT_RST = 8
};

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
    Serial.begin(115200);
    
    tft.initR(INITR_144GREENTAB);
    tft.fillScreen(ST77XX_BLACK);

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(1);
    tft.setCursor(0, 0);
}

void loop() {
    if (Serial.available() > 0) {
        String data = Serial.readStringUntil('\n');
        tft.println(data);
    }
}
