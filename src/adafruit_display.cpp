#include "adafruit_display.h"

AdafruitDisplay::AdafruitDisplay(Adafruit_SSD1306* disp, int16_t w, int16_t h,
                                 uint8_t vcc, uint8_t addr)
    : display(disp), width(w), height(h), vccState(vcc), address(addr) {}

bool AdafruitDisplay::init() {
    return display->begin(vccState, address);
}

void AdafruitDisplay::clear() {
    display->clearDisplay();
}

void AdafruitDisplay::setTextSize(uint8_t size) {
    display->setTextSize(size);
}

void AdafruitDisplay::setTextColor(uint16_t color) {
    display->setTextColor(color);
}

void AdafruitDisplay::setCursor(int16_t x, int16_t y) {
    display->setCursor(x, y);
}

void AdafruitDisplay::print(const String& text) {
    display->print(text);
}

void AdafruitDisplay::println(const String& text) {
    display->println(text);
}

void AdafruitDisplay::getTextBounds(const String& text, int16_t x, int16_t y,
                                   int16_t* x1, int16_t* y1,
                                   uint16_t* w, uint16_t* h) {
    display->getTextBounds(text, x, y, x1, y1, w, h);
}

void AdafruitDisplay::show() {
    display->display();
}
