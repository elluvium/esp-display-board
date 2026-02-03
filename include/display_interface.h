#ifndef DISPLAY_INTERFACE_H
#define DISPLAY_INTERFACE_H

#include <Arduino.h>

class IDisplay {
public:
    virtual ~IDisplay() {}

    virtual bool init() = 0;
    virtual void clear() = 0;
    virtual void setTextSize(uint8_t size) = 0;
    virtual void setTextColor(uint16_t color) = 0;
    virtual void setCursor(int16_t x, int16_t y) = 0;
    virtual void print(const String& text) = 0;
    virtual void println(const String& text) = 0;
    virtual void getTextBounds(const String& text, int16_t x, int16_t y,
                               int16_t* x1, int16_t* y1,
                               uint16_t* w, uint16_t* h) = 0;
    virtual void show() = 0;

    virtual int16_t getWidth() const = 0;
    virtual int16_t getHeight() const = 0;
};

#endif
