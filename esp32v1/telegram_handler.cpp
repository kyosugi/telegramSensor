
#include "telegram_handler.h"
#include "telegram_config.h"

UniversalTelegramBot* botPtr = nullptr;
int LED_PIN_local = -1;

void initTelegramHandler(UniversalTelegramBot* b, int ledPin) {
  botPtr = b;
  LED_PIN_local = ledPin;
}


// Process each Telegram message safely
void processMessage(int idx) {

  // Safety checks
  if (botPtr == nullptr) return;
  if (idx < 0) return;
  if (idx >= botPtr->messages.size()) return;

  // Extract safely
  String chat_id = botPtr->messages[idx].chat_id;
  String text    = botPtr->messages[idx].text;
  String name    = botPtr->messages[idx].from_name;

  Serial.println("---- New Telegram Message ----");
  Serial.println("From: " + name);
  Serial.println("Chat ID: " + chat_id);
  Serial.println("Text: " + text);
  Serial.println("-------------------------------");

  // Block unknown users
  if (chat_id != CHAT_ID) {
    botPtr->sendMessage(chat_id, "Unauthorized user.", "");
    return;
  }

  // /start
  if (text == "/start") {
    botPtr->sendMessage(CHAT_ID,
      "Commands:\n"
      "/kedip  - blink LED\n",
      ""
    );
    return;
  }

  // /kedip command
  if (text == "/kedip") {
    botPtr->sendMessage(CHAT_ID, "Blinking LED!", "");

    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_PIN_local, HIGH);
      delay(300);
      digitalWrite(LED_PIN_local, LOW);
      delay(300);
    }
    return;
  }
}


void handleTelegramUpdates() {

  if (botPtr == nullptr) return;

  // Get messages
  int numNewMessages = botPtr->getUpdates(botPtr->last_message_received + 1);

  if (numNewMessages < 0) return;   // safety
  if (numNewMessages == 0) return;  // nothing to process

  Serial.print("Messages received: ");
  Serial.println(numNewMessages);

  for (int i = 0; i < numNewMessages; i++) {
    processMessage(i);
  }
}


// list of commands:
/*
start - shows command list
kedip - blink the led
weight - read current capacity
status - report bot system health
reset - reboot the bot
resetWifi - reset wifi settings and start new one
tare - set your BradFeeder to zero
*/

