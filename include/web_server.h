#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include <ESPAsyncWebServer.h>
#include <Adafruit_SSD1306.h>

class WebServerManager {
private:
    AsyncWebServer* server;
    Adafruit_SSD1306* display;
    String* currentText;
    int* currentScale;

    String generateScaleOptions();
    String processTemplate(const String& htmlTemplate);
    void setupRoutes();
    void displayText(const String& text);

    void handleRoot(AsyncWebServerRequest* request);
    void handleGetDisplay(AsyncWebServerRequest* request);
    void handlePostDisplay(AsyncWebServerRequest* request, uint8_t* data, size_t len);
    void handlePostScale(AsyncWebServerRequest* request, uint8_t* data, size_t len);

public:
    WebServerManager(AsyncWebServer* srv, Adafruit_SSD1306* disp, String* text, int* scale);
    void begin();
};

#endif
