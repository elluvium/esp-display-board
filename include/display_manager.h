#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include "display_interface.h"

class DisplayManager {
private:
    IDisplay* display;
    String currentText;
    int textScale;

    void renderText();

public:
    DisplayManager(IDisplay* disp);

    bool begin();
    void setText(const String& text);
    void setScale(int scale);
    void update();

    String getText() const { return currentText; }
    int getScale() const { return textScale; }
};

#endif
