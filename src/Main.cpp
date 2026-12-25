#include <M5Unified.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

// Проверь/уточни пин ИК-передатчика для своей ревизии M5StickS3 в документации M5Stack
constexpr uint16_t IR_TX_PIN = 46;

IRsend irsend(IR_TX_PIN);

enum CommandId {
  CMD_VOL_UP = 0,
  CMD_VOL_DOWN,
  CMD_POWER,
  CMD_COUNT
};

struct TvCmd {
  const char* label;
  uint64_t code;
  uint16_t bits;
};

// Примеры кодов NEC (подставь реальные коды своего ТВ)
TvCmd commands[CMD_COUNT] = {
  {"VOL +",  0x20DF40BFULL, 32},
  {"VOL -",  0x20DFC03FULL, 32},
  {"POWER",  0x20DF10EFULL, 32}
};

int selected = 0;
String statusMsg = "A: выбор  B: отправка";

void drawMenu() {
  M5.Display.fillScreen(BLACK);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(8, 8);
  M5.Display.setTextColor(CYAN, BLACK);
  M5.Display.println("TV IR REMOTE");

  for (int i = 0; i < CMD_COUNT; i++) {
    int y = 42 + i * 36;
    bool active = (i == selected);

    if (active) {
      M5.Display.fillRoundRect(6, y - 4, 228, 30, 6, TFT_BLUE);
      M5.Display.setTextColor(WHITE, TFT_BLUE);
    } else {
      M5.Display.setTextColor(LIGHTGREY, BLACK);
    }

    M5.Display.setCursor(14, y + 2);
    M5.Display.printf("%s %s", active ? ">" : " ", commands[i].label);
  }

  M5.Display.setTextSize(1);
  M5.Display.setCursor(8, 160);
  M5.Display.setTextColor(YELLOW, BLACK);
  M5.Display.println(statusMsg);
}

void sendSelectedCommand() {
  // Перед отправкой/приёмом ИК на StickS3 при необходимости отключай усилитель звука,
  // чтобы не было помех и лишнего потребления.
  M5.Speaker.end();

  const TvCmd& cmd = commands[selected];
  irsend.sendNEC(cmd.code, cmd.bits);

  statusMsg = String("Sent: ") + cmd.label;
  drawMenu();
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  irsend.begin();

  M5.Display.setRotation(1);
  drawMenu();
}

void loop() {
  M5.update();

  if (M5.BtnA.wasPressed()) {
    selected = (selected + 1) % CMD_COUNT;
    statusMsg = "Выбрано: " + String(commands[selected].label);
    drawMenu();
  }

  if (M5.BtnB.wasPressed()) {
    sendSelectedCommand();
  }

  delay(20);
}
