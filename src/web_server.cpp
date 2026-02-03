#include "web_server.h"
#include "web_page.h"
#include "json_utils.h"

WebServerManager::WebServerManager(AsyncWebServer* srv, Adafruit_SSD1306* disp, String* text, int* scale)
    : server(srv), display(disp), currentText(text), currentScale(scale) {}

void WebServerManager::displayText(const String& text) {
    display->clearDisplay();
    display->setTextSize(*currentScale);
    display->setTextColor(SSD1306_WHITE);
    display->setCursor(0, 0);
    display->println(text);
    display->display();
    *currentText = text;
}

void WebServerManager::begin() {
    setupRoutes();
    server->begin();
    Serial.println("HTTP server started");
}

String WebServerManager::generateScaleOptions() {
    String options = "";

    for (int i = 1; i <= 8; i++) {
        options += "<option value='" + String(i) + "'";
        if (i == *currentScale) {
            options += " selected";
        }
        options += ">" + String(i) + "x</option>";
    }
    return options;
}

String WebServerManager::processTemplate(const String& htmlTemplate) {
    String html = htmlTemplate;
    html.replace("%CURRENT_TEXT%", *currentText);
    html.replace("%CURRENT_SCALE%", String(*currentScale));
    html.replace("%SCALE_OPTIONS%", generateScaleOptions());
    return html;
}

void WebServerManager::setupRoutes() {
    server->on("/", HTTP_GET, [this](AsyncWebServerRequest* request) {
        handleRoot(request);
    });

    server->on("/api/display", HTTP_GET, [this](AsyncWebServerRequest* request) {
        handleGetDisplay(request);
    });

    server->on("/api/display", HTTP_POST,
        [](AsyncWebServerRequest* request) {},
        NULL,
        [this](AsyncWebServerRequest* request, uint8_t* data, size_t len, size_t index, size_t total) {
            handlePostDisplay(request, data, len);
        }
    );

    server->on("/api/scale", HTTP_POST,
        [](AsyncWebServerRequest* request) {},
        NULL,
        [this](AsyncWebServerRequest* request, uint8_t* data, size_t len, size_t index, size_t total) {
            handlePostScale(request, data, len);
        }
    );
}

void WebServerManager::handleRoot(AsyncWebServerRequest* request) {
    String html = processTemplate(HTML_PAGE);
    request->send(200, "text/html", html);
}

void WebServerManager::handleGetDisplay(AsyncWebServerRequest* request) {
    String json = "{\"text\":\"" + *currentText +
                  "\",\"scale\":" + String(*currentScale) + "}";
    request->send(200, "application/json", json);
}

void WebServerManager::handlePostDisplay(AsyncWebServerRequest* request, uint8_t* data, size_t len) {
    String body = "";
    for (size_t i = 0; i < len; i++) {
        body += (char)data[i];
    }

    if (!JSONUtils::hasKey(body, "text")) {
        request->send(400, "application/json",
            "{\"status\":\"error\",\"message\":\"Missing text field\"}");
        return;
    }

    String text = JSONUtils::extractStringValue(body, "text");

    if (JSONUtils::hasKey(body, "scale")) {
        int scale = JSONUtils::extractIntValue(body, "scale");
        if (scale >= 1 && scale <= 8) {
            *currentScale = scale;
        }
    }

    displayText(text);

    Serial.println("Received text: " + text + ", scale: " + String(*currentScale));

    String response = "{\"status\":\"success\",\"text\":\"" + *currentText +
                      "\",\"scale\":" + String(*currentScale) + "}";
    request->send(200, "application/json", response);
}

void WebServerManager::handlePostScale(AsyncWebServerRequest* request, uint8_t* data, size_t len) {
    String body = "";
    for (size_t i = 0; i < len; i++) {
        body += (char)data[i];
    }

    if (!JSONUtils::hasKey(body, "scale")) {
        request->send(400, "application/json",
            "{\"status\":\"error\",\"message\":\"Missing scale field\"}");
        return;
    }

    int scale = JSONUtils::extractIntValue(body, "scale");

    if (scale < 1 || scale > 8) {
        request->send(400, "application/json",
            "{\"status\":\"error\",\"message\":\"Invalid scale value (1-8)\"}");
        return;
    }

    *currentScale = scale;
    displayText(*currentText);

    Serial.println("Updated scale: " + String(scale));

    String response = "{\"status\":\"success\",\"scale\":" + String(*currentScale) + "}";
    request->send(200, "application/json", response);
}
