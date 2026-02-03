#ifndef WEB_PAGE_H
#define WEB_PAGE_H

#include <Arduino.h>

const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Display</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            min-height: 100vh;
            margin: 0;
            background: #f5f5f5;
        }
        .container {
            background: white;
            padding: 30px;
            border-radius: 10px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
            text-align: center;
            max-width: 500px;
        }
        h1 {
            color: #333;
            margin-bottom: 20px;
        }
        .info {
            color: #666;
            margin: 10px 0;
        }
        .api-section {
            margin: 20px 0;
            padding: 15px;
            background: #f9f9f9;
            border-radius: 5px;
        }
        .api-section h2 {
            font-size: 18px;
            color: #555;
            margin-bottom: 10px;
        }
        .api-section ul {
            text-align: left;
            padding-left: 20px;
        }
        .api-section li {
            margin: 5px 0;
            color: #666;
            font-size: 14px;
        }
        form {
            margin-top: 20px;
        }
        label {
            display: block;
            font-weight: bold;
            margin-bottom: 5px;
            color: #555;
        }
        textarea {
            width: 100%;
            max-width: 400px;
            height: 150px;
            font-size: 14px;
            padding: 10px;
            border: 2px solid #ddd;
            border-radius: 5px;
            box-sizing: border-box;
            resize: vertical;
        }
        textarea:focus {
            outline: none;
            border-color: #4CAF50;
        }
        .form-row {
            margin: 15px 0;
        }
        select {
            padding: 8px 12px;
            font-size: 14px;
            border: 2px solid #ddd;
            border-radius: 5px;
            cursor: pointer;
        }
        select:focus {
            outline: none;
            border-color: #4CAF50;
        }
        button {
            padding: 12px 30px;
            font-size: 16px;
            background: #4CAF50;
            color: white;
            border: none;
            border-radius: 5px;
            cursor: pointer;
            transition: background 0.3s;
        }
        button:hover {
            background: #45a049;
        }
        button:active {
            transform: scale(0.98);
        }
        .success-msg {
            color: #4CAF50;
            margin-top: 10px;
            display: none;
        }
    </style>
</head>
<body>
    <div class='container'>
        <h1>ESP32 Display</h1>
        <div class='info'>Current text: <strong>%CURRENT_TEXT%</strong></div>
        <div class='info'>Current scale: <strong>%CURRENT_SCALE%x</strong></div>
        <form id='textForm'>
            <div class='form-row'>
                <label>Text:</label>
                <textarea id='textInput' placeholder='Enter text (use Enter for new lines)'></textarea>
            </div>
            <div class='form-row'>
                <label>Text Scale:</label>
                <select id='scaleSelect'>
                    %SCALE_OPTIONS%
                </select>
            </div>
            <button type='submit'>Send to Display</button>
            <div id='successMsg' class='success-msg'>Text sent successfully!</div>
        </form>
        <div class='api-section'>
            <h2>API Endpoints</h2>
            <ul>
                <li>POST /api/display - {"text": "message", "scale": 1-8}</li>
                <li>GET /api/display - Get current text and scale</li>
                <li>POST /api/scale - {"scale": 1-8}</li>
            </ul>
        </div>
    </div>
    <script>
        document.getElementById('textForm').onsubmit = async (e) => {
            e.preventDefault();
            const text = document.getElementById('textInput').value;
            const scale = parseInt(document.getElementById('scaleSelect').value);
            await fetch('/api/display', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({text: text, scale: scale})
            });
            const msg = document.getElementById('successMsg');
            msg.style.display = 'block';
            setTimeout(() => {
                msg.style.display = 'none';
            }, 1500);
        };
    </script>
</body>
</html>
)rawliteral";

#endif
