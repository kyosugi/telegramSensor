#include "BotHandler.h"
#include "Storage.h"


BotHandler::BotHandler(const String& token)
: BOT_TOKEN(token), lastTimeCheck(0)
{
    client.setInsecure();
}

// BotHandler::BotHandler(const String& token, const String& ssid, const String& pass, uint8_t ledPin)
// : BOT_TOKEN(token), WIFI_SSID(ssid), WIFI_PASS(pass), PIN_LED(ledPin), lastTimeCheck(0)
// {
//     client.setInsecure();
// }

void BotHandler::init() {
    PIN_LED = 2;
    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);
    Serial.println("botInit");
    // WiFi.begin(readSSID(),readPASS())
    // //WiFi.begin(WIFI_SSID, WIFI_PASS);
    // while (WiFi.status() != WL_CONNECTED) {
    //     delay(500);
    // }

    bot = new UniversalTelegramBot(BOT_TOKEN, client);
}

void BotHandler::run() {
    if (millis() - lastTimeCheck > checkInterval) {
        lastTimeCheck = millis();

        int numMessages = bot->getUpdates(bot->last_message_received + 1);

        for (int i = 0; i < numMessages; i++) {
            handleNewMessage(i);
        }
    }
}

void BotHandler::handleNewMessage(int index) {
    String chat_id = bot->messages[index].chat_id;
    String text    = bot->messages[index].text;

    if (text == "/start") {
        bot->sendMessage(chat_id, "Hi, I'm Pawlevel.\n type /help to see the command list and getting started.");
        return;
    }

    if (text == "/help") {
      bot->sendMessage(chat_id, "Hi, I'm here to help.\n sdfsdf\n sss");
      return;
    }

    if (text == "/kedip") {
        digitalWrite(PIN_LED, !digitalRead(PIN_LED));
        bot->sendMessage(chat_id, "LED toggled.");
        return;
    }

    if (text == "/weight") {
        float grams = scale.getUnits(10);
        Serial.printf("Weight: %.3f g\n", grams);
        bot->sendMessage(chat_id, "weigh.");
        return;
    }

    if (text == "/status") {
        bot->sendMessage(chat_id, "status.");
        return;
    }

    if (text == "/tare") {
        bot->sendMessage(chat_id, "tare.");
        return;
    }


    
}

// list of commands:
/*
start - shows command list
help - shows command list
kedip - blink the led
weight - read current capacity
status - report bot system health
reset - reboot the bot
resetWifi - reset wifi settings and start new one
tare - set your BradFeeder to zero
*/
