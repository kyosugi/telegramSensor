#include "WebConfig.h"

WebConfig::WebConfig(const char* apName)
: server(80), AP_NAME(apName) {}

void WebConfig::startAP() {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_NAME);

    server.on("/", HTTP_GET, std::bind(&WebConfig::handleRoot, this));
    server.on("/submit", HTTP_POST, std::bind(&WebConfig::handleSubmit, this));
    server.begin();
}

void WebConfig::handle() {
    server.handleClient();
}

void WebConfig::handleRoot() {
    String html = R"(
        <!DOCTYPE html>
        <html>
        <head>
          <meta name="viewport" content="width=device-width, initial-scale=1.0">
          <link href="https://fonts.googleapis.com/css2?family=Roboto&display=swap" rel="stylesheet">
          <style>
            body {
              margin: 0;
              padding: 20px;
              font-family: 'Roboto', 'Helvetica Neue', sans-serif;
              background-color: #f4f4f4; /* light gray background */
              color: #333;
            }

            h2 {
              color: #00979d; /* Arduino teal */
              font-size: clamp(24px, 4vw, 32px);
            }

            p, label, input {
              font-size: clamp(14px, 2.5vw, 18px);
            }

            form {
              max-width: 420px;
              margin: auto;
              background-color: #ffffff;
              padding: 24px;
              border-radius: 10px;
              box-shadow: 0 4px 12px rgba(0, 0, 0, 0.1);
              border-left: 6px solid #00979d;
            }

            input[type="text"],
            input[type="password"] {
              width: 100%;
              padding: 10px;
              margin: 10px 0 20px 0;
              box-sizing: border-box;
              border: 1px solid #ccc;
              border-radius: 4px;
            }

            input[type="submit"] {
              background-color: #00979d;
              color: white;
              border: none;
              padding: 12px 20px;
              border-radius: 4px;
              cursor: pointer;
              font-size: 1em;
              transition: background-color 0.3s ease;
            }

            input[type="submit"]:hover {
              background-color: #007b80;
            }

            .footer {
              text-align: center;
              margin-top: 20px;
              font-size: 0.9em;
              color: #666;
            }
          </style>
        </head>
        <body>
          <h2>WiFi Setup</h2>
          <p>Enter your WiFi credentials below!</p>
          <form action="/submit" method="POST">
            <label for="ssid">SSID:</label><br>
            <input name="ssid" type="text"><br>
            <label for="pass">Password:</label><br>
            <input name="pass" type="password"><br>
            <input type="submit" value="Save">
            <div class="footer">
              <p>Contact <a href="mailto:help@pawlevel.com">help@pawlevel.com</a></p>
            </div>
          </form>
        </body>
        </html>
    )";

    server.send(200, "text/html", html);
}

void WebConfig::handleSubmit() {
    newSSID = server.arg("ssid");
    newPASS = server.arg("pass");
    credentialsSubmitted = true;

    const char* html = R"(
        <!DOCTYPE html>
        <html>
        <head>
        <meta charset="UTF-8">
        <meta name="viewport" content="width=device-width, initial-scale=1.0">
        <title>WiFi Saved</title>
        <link href="https://fonts.googleapis.com/css2?family=Roboto&display=swap" rel="stylesheet">
        <style>
            body {
            font-family: 'Roboto', 'Helvetica Neue', sans-serif;
            background: #f4f4f4;
            display: flex;
            justify-content: center;
            align-items: center;
            height: 100vh;
            margin: 0;
            padding: 20px;
            }

            .card {
            background: #ffffff;
            padding: 25px 35px;
            border-radius: 12px;
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.1);
            text-align: center;
            width: 90%;
            max-width: 360px;
            border-left: 6px solid #00979d;
            }

            h2 {
            margin-top: 0;
            color: #00979d;
            font-size: clamp(1.5rem, 4vw, 2rem);
            }

            p {
            color: #555;
            font-size: clamp(0.95rem, 2.5vw, 1.1rem);
            }

            .btn {
            display: inline-block;
            margin-top: 20px;
            padding: 10px 18px;
            background: #00979d;
            color: white;
            text-decoration: none;
            border-radius: 6px;
            font-weight: bold;
            font-size: clamp(0.9rem, 2.5vw, 1rem);
            transition: background-color 0.3s ease;
            }

            .btn:hover {
            background: #007b80;
            }

            .footer {
            margin-top: 15px;
            font-size: clamp(0.75rem, 2vw, 0.9rem);
            color: #777;
            }
        </style>
        </head>
        <body>
        <div class="card">
            <h2>WiFi Saved ✔</h2>
            <p>Your BradFeeder is restarting...</p>
            <a class="btn" href="https://t.me/brad_feeder_bot" target="_blank">Go to BradFeeder Bot</a>
            <p class="footer">Go to Telegram and find <strong>brad_feeder_bot</strong> or simply hit the button above.</p>
        </div>
        </body>
        </html>
    )";

    server.send(200, "text/html", html);
}
