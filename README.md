# GyverMatrixBT — форк с веб-интерфейсом (Mega 2560 + ESP8266)

Форк проекта [AlexGyver/GyverMatrixBT](https://github.com/AlexGyver/GyverMatrixBT)
(автор: AlexGyver Technologies, 2018).

Адаптирован под плату **Arduino Mega 2560 + ESP8266 (Mega+WiFi R3)** с управлением
режимами через **веб-интерфейс** по локальной сети.

## Что изменено по сравнению с оригиналом

- Управление режимами через **веб-интерфейс** (ESP8266 + WiFi 2.4 ГГц).
- Связь Mega ↔ ESP8266 по **Serial3** (пины 14/15), скорость 115200.
- **Порядковый перебор** режимов (NEXT/PREV), а не случайный.
- **21 режим** вместо 25: убраны игры flappy, runner, maze, tetris;
  оставлены змейка и арканоид.
- Новогоднее оформление веб-интерфейса (снежинки, ёлочный фон).
- Страница `/info` с описанием всех режимов.
- Исправлен баг с `fadeBrightness` (первый фейдер стартовал с 0 → «чёрные 30 минут»).
- Отключены Bluetooth (`BT_MODE 0`) и физические кнопки (`USE_BUTTONS 0`).

## Структура репозитория

- `firmware/GyverMatrixOS_v1.12` — основной скетч для **Arduino Mega 2560** + файл режимов.
- `firmware/GyverMatrixOS_v1.12/web` — скетч для **ESP8266** (веб-сервер).

Ссылки:
- [firmware/GyverMatrixOS_v1.12](https://github.com/Pavelv15/GyverMatrixBT/tree/master/firmware/GyverMatrixOS_v1.12)
- [firmware/GyverMatrixOS_v1.12/web](https://github.com/Pavelv15/GyverMatrixBT/tree/master/firmware/GyverMatrixOS_v1.12/web)

## Аппаратная часть

- Плата: **Arduino Mega 2560 + ESP8266 (Mega+WiFi R3)**
- Матрица/гирлянда: адресная RGB-лента, 100 светодиодов (10 м), 5V
- Пин данных: **6**
- Питание ленты: **от 5V-пина Arduino (USB)**; в прошивке установлен
  `CURRENT_LIMIT 2000` (ограничение тока 2A), чтобы не перегрузить USB/плату.
  При нехватке питания (мигание, перезагрузки) — снизить `CURRENT_LIMIT`
  или запитать ленту от отдельного 5V-блока с общим GND.
- WiFi: **2.4 ГГц** (ESP8266 не поддерживает 5 ГГц)

## Настройки

### Размер матрицы

Задаётся в основном скетче Mega — `firmware/GyverMatrixOS_v1.12/GyverMatrixOS_v1.12.ino`,
в начале файла:

    #define WIDTH 11           // ширина матрицы
    #define HEIGHT 13          // высота матрицы
    #define SEGMENTS 1         // диодов в одном "пикселе"

Меняйте `WIDTH` и `HEIGHT` под свою матрицу/ленту. `SEGMENTS` обычно `1`.
При изменении размера также проверьте параметры раскладки:

    #define MATRIX_TYPE 0         // 0 - зигзаг, 1 - параллельная
    #define CONNECTION_ANGLE 0    // угол подключения: 0 - левый нижний и т.д.
    #define STRIP_DIRECTION 1     // направление ленты из угла

`NUM_LEDS = WIDTH * HEIGHT * SEGMENTS`. Для 100-диодной гирлянды
произведение должно быть 100 (например, 10×10, 20×5, 25×4, 50×2, 100×1).
Если оставить 11×13 = 143, FastLED будет считать, что диодов 143.

### Название сети и пароль WiFi

Задаются в скетче ESP8266 — `web.ino` в папке `firmware/GyverMatrixOS_v1.12/web`,
в начале файла:

    const char* ssid     = "ВАШ_WIFI";
    const char* password = "ВАШ_ПАРОЛЬ";

Требования к WiFi:
- **2.4 ГГц** (ESP8266 не поддерживает 5 ГГц);
- пароль без кириллицы;
- после прошивки IP-адрес ESP виден в Serial Monitor на скорости 115200
  (`IP: 192.168.x.x`) — по нему открывается веб-интерфейс.

## DIP-переключатели

| Режим | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| Прошивка ESP8266 | OFF | OFF | OFF | OFF | ON | ON | ON | OFF |
| Прошивка Mega | OFF | OFF | ON | ON | OFF | OFF | OFF | OFF |
| Работа (Mega ↔ ESP) | ON | ON | ON | ON | OFF | OFF | OFF | OFF |

Переключатель **8 не используется**, оставить в положении OFF.
Скользящий переключатель: **RXD3/TXD3**.

Все переключения DIP — **только при выключенном питании**.

## Порядок прошивки

1. DIP → 5,6,7 = ON. Прошить ESP8266
   (плата `Generic ESP8266 Module`, MMU `16KB cache + 48KB IRAM`).
2. DIP → 3,4 = ON. Прошить Mega (`Arduino Mega or Mega 2560`).
3. DIP → 1,2,3,4 = ON, RXD3/TXD3.
4. Включить, открыть в браузере `http://<IP_ESP>`
   (IP виден в Serial Monitor ESP на 115200).

## Режимы (21)

| № | Режим |
|---|---|
| 0 | КРАСНЫЙ (бегущая строка) |
| 1–9 | Шумовые эффекты (madness, cloud, lava, plasma, rainbow, rainbowStripe, zebra, forest, ocean) |
| 10–18 | Эффекты (snow, sparkles, matrix, starfall, ball, balls, rainbow, rainbowDiagonal, fire) |
| 19 | Змейка |
| 20 | Арканоид |

## Оригинал

- Проект: [GyverMatrixBT](https://github.com/AlexGyver/GyverMatrixBT)
- Описание прошивки: https://alexgyver.ru/gyvermatrixos-guide/
- Гайд по матрице: https://alexgyver.ru/matrix_guide/

Права на оригинальный код принадлежат автору репозитория
[GyverString](https://github.com/AlexGyver/GyverString).
Этот репозиторий — форк с изменениями под Mega + ESP8266.