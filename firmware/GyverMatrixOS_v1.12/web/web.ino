#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid     = "ИмяWIFI";
const char* password = "ПарольОтWIFI";

ESP8266WebServer server(80);

int currentMode = -1;

void sendToMega(const String& cmd) {
  Serial.println(cmd);
}

// ---------- Главная страница ----------
void handleRoot() {
  String html = F(
    "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>🎄 Новогодняя матрица</title>"
    "<style>"
    "body{font-family:'Segoe UI',sans-serif;background:radial-gradient(circle at top,#123d12,#061406 70%);"
    "color:#e8f5e8;padding:16px;margin:0;min-height:100vh;overflow-x:hidden}"
    "h1{color:#ff4444;text-shadow:0 0 10px #ff0000,0 0 20px #ff6600;text-align:center;margin:8px 0 4px;font-size:28px}"
    "h2{color:#ffd700;font-size:18px;margin:18px 0 8px;text-shadow:0 0 6px #ffd700}"
    ".row{margin:10px 0;text-align:center}"
    "button{margin:4px;padding:10px 16px;font-size:16px;border:0;border-radius:8px;"
    "background:#1e3d1e;color:#e8f5e8;cursor:pointer;transition:.2s;box-shadow:0 2px 6px #0006}"
    "button:hover{background:#2e5d2e;transform:scale(1.05)}"
    "button.active{background:#c62828;color:#fff;font-weight:bold;box-shadow:0 0 12px #ff4444}"
    ".nav{display:flex;justify-content:center;gap:12px;margin:14px 0}"
    ".nav button{font-size:18px;padding:12px 22px}"
    ".link{display:block;text-align:center;margin:14px 0;color:#ffd700;text-decoration:none;font-size:16px}"
    ".link:hover{text-decoration:underline}"
    "</style></head><body>");

  // Статичные снежинки
  for (int i = 0; i < 12; i++) {
    html += "<div style='position:fixed;top:-20px;left:" + String(random(0, 100)) +
            "%;font-size:" + String(random(14, 26)) +
            "px;color:#fff;opacity:.8;pointer-events:none;"
            "animation:fall linear infinite;animation-duration:" + String(random(6, 14)) +
            "s;animation-delay:" + String(random(0, 8)) + "s'>❄</div>";
  }

  html += F(
    "<style>@keyframes fall{to{transform:translateY(110vh) rotate(360deg)}}</style>"
    "<h1>🎄 Управление матрицей 🎆</h1>"
    "<div class='nav'>"
    "<button onclick=\"fetch('/prev')\">◀ Предыдущий</button>"
    "<button onclick=\"fetch('/next')\">Следующий ▶</button>"
    "</div>"
    "<div class='row'>"
    "<button onclick=\"fetch('/random')\">🎲 Случайный режим</button>"
    "</div>"
    "<h2>Режимы (ручной выбор):</h2><div class='row'>");

  for (int i = 0; i < 21; i++) {
    html += "<button class='" + String(i == currentMode ? "active" : "") +
            "' onclick=\"setMode(" + String(i) + ")\">" + String(i) + "</button>";
  }

  html += F(
    "</div>"
    "<div class='row'>"
    "<button onclick=\"fetch('/auto?on=1')\">Автоплей ON</button>"
    "<button onclick=\"fetch('/auto?on=0')\">Автоплей OFF</button>"
    "</div>"
    "<div class='row'>"
    "<button onclick=\"fetch('/speed?d=fast')\">Быстрее</button>"
    "<button onclick=\"fetch('/speed?d=slow')\">Медленнее</button>"
    "</div>"
    "<a class='link' href='/info'>📖 Описание режимов</a>"
    "<script>"
    "function setMode(n){fetch('/mode?n='+n).then(()=>location.reload())}"
    "for(let i=0;i<25;i++){"
    "let s=document.createElement('div');"
    "s.textContent='❄';"
    "s.style.position='fixed';"
    "s.style.top='-20px';"
    "s.style.left=Math.random()*100+'vw';"
    "s.style.fontSize=(10+Math.random()*16)+'px';"
    "s.style.color='#fff';"
    "s.style.opacity=0.5+Math.random()*0.5;"
    "s.style.pointerEvents='none';"
    "s.style.animation='fall '+(6+Math.random()*10)+'s linear infinite';"
    "s.style.animationDelay=(-Math.random()*10)+'s';"
    "document.body.appendChild(s);"
    "}"
    "</script>"
    "</body></html>");

  server.send(200, "text/html; charset=utf-8", html);
}

// ---------- Страница описаний ----------
void handleInfo() {
  String html = F(
    "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>📖 Описание режимов</title>"
    "<style>"
    "body{font-family:'Segoe UI',sans-serif;background:radial-gradient(circle at top,#123d12,#061406 70%);"
    "color:#e8f5e8;padding:16px;margin:0;min-height:100vh}"
    "h1{color:#ff4444;text-shadow:0 0 10px #ff0000;text-align:center}"
    "h2{color:#ffd700;font-size:16px;margin:16px 0 6px}"
    "ul{padding-left:20px;line-height:1.7}"
    "li{margin:4px 0}"
    "a{color:#ffd700}"
    "</style></head><body>"
    "<h1>📖 Описание режимов</h1>"
    "<p><a href='/'>← Назад</a></p>");

  html += F("<h2>Основные</h2><ul>"
            "<li><b>0</b> — КРАСНЫЙ: бегущая строка</li>"
            "<li><b>1</b> — Madness noise: цветной шум</li>"
            "<li><b>2</b> — Cloud noise: облака</li>"
            "<li><b>3</b> — Lava noise: лава</li>"
            "<li><b>4</b> — Plasma noise: плазма</li>"
            "<li><b>5</b> — Rainbow noise: радужные переливы</li>"
            "<li><b>6</b> — Rainbow stripe noise: полосатые переливы</li>"
            "<li><b>7</b> — Zebra noise: зебра</li>"
            "<li><b>8</b> — Forest noise: шумящий лес</li>"
            "<li><b>9</b> — Ocean noise: морская вода</li>"
            "</ul>");

  html += F("<h2>Эффекты</h2><ul>"
            "<li><b>10</b> — Snow: снег</li>"
            "<li><b>11</b> — Sparkles: случайные вспышки</li>"
            "<li><b>12</b> — Matrix: матрица</li>"
            "<li><b>13</b> — Starfall: звездопад</li>"
            "<li><b>14</b> — Ball: квадратик</li>"
            "<li><b>15</b> — Balls: шарики</li>"
            "<li><b>16</b> — Rainbow: радуга горизонтальная</li>"
            "<li><b>17</b> — Rainbow diagonal: радуга диагональная</li>"
            "<li><b>18</b> — Fire: огонь</li>"
            "</ul>");

  html += F("<h2>Игры</h2><ul>"
            "<li><b>19</b> — Snake: змейка</li>"
            "<li><b>20</b> — Arkanoid: арканоид</li>"
            "</ul>");

  html += F("</body></html>");
  server.send(200, "text/html; charset=utf-8", html);
}

// ---------- Обработчики ----------
void handleMode() {
  int n = server.arg("n").toInt();
  currentMode = n;
  sendToMega("MODE:" + String(n));
  server.send(200, "text/plain", "OK");
}
void handleNext() { sendToMega("NEXT"); server.send(200, "text/plain", "OK"); }
void handlePrev() { sendToMega("PREV"); server.send(200, "text/plain", "OK"); }
void handleRandom() { sendToMega("RANDOM"); server.send(200, "text/plain", "OK"); }
void handleAuto() {
  int on = server.arg("on").toInt();
  sendToMega(on ? "AUTO:1" : "AUTO:0");
  server.send(200, "text/plain", "OK");
}
void handleSpeed() {
  String d = server.arg("d");
  sendToMega(d == "fast" ? "SPEED:+2" : "SPEED:-2");
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== Matrix ESP8266 ===");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print("."); tries++;
    if (tries > 80) break;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("\nIP: "); Serial.println(WiFi.localIP());
    server.on("/", handleRoot);
    server.on("/info", handleInfo);
    server.on("/mode", handleMode);
    server.on("/next", handleNext);
    server.on("/prev", handlePrev);
    server.on("/random", handleRandom);
    server.on("/auto", handleAuto);
    server.on("/speed", handleSpeed);
    server.begin();
    Serial.println("Web server started");
  } else {
    Serial.println("\nWiFi FAILED");
  }
}

void loop() {
  server.handleClient();
}
