# ESP32 Display API

This project creates a web API on ESP32 that displays text on an SSD1306 OLED display.

## Hardware Requirements

- ESP32 development board
- SSD1306 OLED display (128x64, I2C)
- Connection wires

## Wiring

Connect the OLED display to ESP32:

- VCC → 3.3V
- GND → GND
- SCL → GPIO 22 (default I2C clock)
- SDA → GPIO 21 (default I2C data)

## Setup

1. Install PlatformIO in VS Code
2. Copy the example config file and add your WiFi credentials:
   ```bash
   cp include/config.h.example include/config.h
   ```
3. Edit `include/config.h` and set your WiFi credentials:
   ```cpp
   #define WIFI_SSID "your_wifi_name"
   #define WIFI_PASSWORD "your_wifi_password"
   ```
4. Build and upload:
   ```bash
   pio run --target upload
   ```
5. Monitor serial output to get the IP address:
   ```bash
   pio device monitor
   ```

**Note:** The `config.h` file is gitignored to protect your WiFi credentials. Always use `config.h.example` as a template.

## API Usage

### Web Interface

Open `http://<ESP32_IP_ADDRESS>` in your browser to access the web interface with a simple form.

### API Endpoints

#### Display Text (POST)

```bash
curl -X POST http://<ESP32_IP_ADDRESS>/api/display \
  -H "Content-Type: application/json" \
  -d '{"text":"Hello World"}'
```

Response:
```json
{
  "status": "success",
  "text": "Hello World"
}
```

#### Get Current Text (GET)

```bash
curl http://<ESP32_IP_ADDRESS>/api/display
```

Response:
```json
{
  "text": "Hello World"
}
```

## Features

- Automatic WiFi reconnection
- Text wrapping for long messages
- Web interface for easy testing
- RESTful API with JSON
- Serial logging

## Display Behavior

- Text automatically wraps to fit the screen width
- Supports newline characters (`\n`) for manual line breaks
- Maximum display area: 128x64 pixels
- Text that exceeds screen height is truncated

## Example Usage

```python
import requests

url = "http://192.168.1.100/api/display"
data = {"text": "Temperature: 25C\nHumidity: 60%"}

response = requests.post(url, json=data)
print(response.json())
```

```javascript
fetch('http://192.168.1.100/api/display', {
  method: 'POST',
  headers: {'Content-Type': 'application/json'},
  body: JSON.stringify({text: 'Hello from JS!'})
})
.then(r => r.json())
.then(data => console.log(data));
```

## Troubleshooting

- If display shows nothing, check I2C address (default: 0x3C)
- If WiFi doesn't connect, verify credentials in `config.h`
- Ensure display is powered (3.3V, not 5V)
