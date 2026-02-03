#ifndef ADAFRUIT_DISPLAY_H
#define ADAFRUIT_DISPLAY_H

#include "display_interface.h"
#include <Adafruit_SSD1306.h>
#include <Wire.h>

class AdafruitDisplay : public IDisplay {
private:
    Adafruit_SSD1306* display;
    int16_t width;
    int16_t height;
    uint8_t vccState;
    uint8_t address;

public:
    AdafruitDisplay(Adafruit_SSD1306* disp, int16_t w, int16_t h,
                    uint8_t vcc, uint8_t addr);

    bool init() override;
    void clear() override;
    void setTextSize(uint8_t size) override;
    void setTextColor(uint16_t color) override;
    void setCursor(int16_t x, int16_t y) override;
    void print(const String& text) override;
    void println(const String& text) override;
    void getTextBounds(const String& text, int16_t x, int16_t y,
                      int16_t* x1, int16_t* y1,
                      uint16_t* w, uint16_t* h) override;
    void show() override;

    int16_t getWidth() const override { return width; }
    int16_t getHeight() const override { return height; }
};

#endif
