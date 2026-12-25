// ============================================================
//  Тестовый скетч Mega: проверка Mega + приём от ESP
//  DIP при прошивке: 3,4 = ON (USB <-> Mega)
//  DIP при проверке: 1,2,3,4 = ON (USB <-> Mega <-> ESP)
//  Скользящий переключатель: RXD3/TXD3
//  Монитор: COM Mega, 115200
// ============================================================

uint32_t lastTick = 0;

void setup() {
  Serial.begin(115200);    // USB
  Serial3.begin(115200);   // ESP (пины 14/15)
  Serial3.setTimeout(50);

  Serial.println();
  Serial.println("=== Mega test started ===");
  Serial.println("Listening Serial3 (RX=15, TX=14)");
  Serial.println("Tick every 1s. Send from web UI to see ESP data.");
}

void loop() {
  // 1. Тик каждую секунду — подтверждает, что Mega жива
  if (millis() - lastTick >= 1000) {
    lastTick = millis();
    Serial.print("tick ");
    Serial.println(millis());
  }

  // 2. Всё, что пришло от ESP через Serial3
  if (Serial3.available()) {
    String s = Serial3.readStringUntil('\n');
    s.trim();
    if (s.length()) {
      Serial.print("ESP->Mega: ");
      Serial.println(s);
    }
  }
}
