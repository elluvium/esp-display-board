#include "display_manager.h"

DisplayManager::DisplayManager(IDisplay* disp)
    : display(disp), currentText("Ready"), textScale(1) {}

bool DisplayManager::begin() {
    return display->init();
}

void DisplayManager::setText(const String& text) {
    currentText = text;
    update();
}

void DisplayManager::setScale(int scale) {
    if (scale >= 1 && scale <= 8) {
        textScale = scale;
        update();
    }
}

void DisplayManager::update() {
    renderText();
}

void DisplayManager::renderText() {
    display->clear();
    display->setTextSize(textScale);
    display->setTextColor(0xFFFF);
    display->setCursor(0, 0);

    const int lineHeight = 8 * textScale;
    const int screenWidth = display->getWidth();
    const int screenHeight = display->getHeight();
    int y = 0;
    String line = "";

    for (size_t i = 0; i < currentText.length(); i++) {
        char c = currentText[i];

        if (c == '\n') {
            display->setCursor(0, y);
            display->println(line);
            y += lineHeight;
            line = "";
            continue;
        }

        line += c;
        int16_t x1, y1;
        uint16_t w, h;
        display->getTextBounds(line, 0, 0, &x1, &y1, &w, &h);

        if (w > screenWidth) {
            line.remove(line.length() - 1);
            display->setCursor(0, y);
            display->println(line);
            y += lineHeight;
            line = String(c);
        }

        if (y >= screenHeight) break;
    }

    if (line.length() > 0 && y < screenHeight) {
        display->setCursor(0, y);
        display->println(line);
    }

    display->show();
}
