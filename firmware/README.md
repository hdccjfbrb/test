# WeAct MiniSTM32H7xx — «Hello world!» на ST7735 (LVGL 9.3)

Тестовая прошивка под плату
[WeAct Studio MiniSTM32H7xx](https://github.com/WeActStudio/MiniSTM32H7xx)
с микроконтроллером **STM32H743VIT6** (Cortex-M7, 480 МГц, 2 МБ Flash, 1 МБ RAM).

На встроенный экран **0,96" 80×160 IPS, контроллер ST7735S** выводится бегущая
строка **«Hello world!»**. Графика рисуется популярной библиотекой
**[LVGL 9.3](https://github.com/lvgl/lvgl)** через её штатный драйвер
`lv_st7735` (он же `lv_lcd_generic_mipi`), поэтому цвета/пиксели по SPI
формирует сама LVGL, а не самописные `LCD_ShowString`-функции.

```
┌──────────────────────────┐   80 px
│      WeAct Studio        │  ← заголовок в две строки (Montserrat 8)
│     MiniSTM32H7xx        │
│ ┌──────────────────────┐ │
│ │ Hello world! ◄────── │ │  ← бегущая строка (Montserrat 20,
│ └──────────────────────┘ │    сине-фиолетовый градиент)
│          60 fps          │  ← счётчик кадров (доказательство,
└──────────────────────────┘    что GUI живёт)
            160 px
```

Готовая прошивка: **[`release/firmware.hex`](release/firmware.hex)** (Intel HEX,
адрес `0x08000000`) и `release/firmware.bin` (raw binary для DFU).

Как это выглядит (кадры интерфейса, отрисованные тем же кодом LVGL на хосте):
![Кадры GUI](../docs/screen-preview.png)

---

## 1. Железо / распиновка

Данные взяты из официальной схемы платы
(`MiniSTM32H7xx/Hardware/STM32H7xx SchDoc V12.pdf`) и сверены с заводским
примером `SDK/HAL/STM32H743/03-LCD_Test` от WeAct.

| Сигнал экрана | Пин STM32H743 | Режим |
|---|---|---|
| LCD_CS    | PE11 | GPIO, выход, active low |
| LCD_DC/RS | PE13 | GPIO, выход: 0 = команда, 1 = данные |
| SPI4_SCK  | PE12 | AF5 (SPI4) |
| SPI4_MOSI | PE14 | AF5 (SPI4), MISO не нужен |
| LCD_RST   | —    | подключён к NRST МК, сброс только программный (0x01) |
| Подсветка | PE10 | TIM1_CH2N, PWM ~16,7 кГц |
| Кнопка K1 | PC13 | вход, подтяжка вниз |
| Светодиод | PE3  | выход, active low |

Питание платы: 3,3–5,5 В (USB-C). Экран вставляется в разъём на плате
(см. раздел *Install 0.96'' ST7735 TFT* в README платы), отдельной пайки не
требуется.

### Тактирование

| Что | Значение |
|---|---|
| HSE | 25 МГц (кварц на плате) |
| PLL1 | M=5, N=160, P=2 → VCO 800 МГц |
| SYSCLK / CPU | **400 МГц**, VOS0, Flash 2 WS |
| AXI / HCLK | 200 МГц |
| APB1…4 | 100 МГц (таймеры 200 МГц) |
| SPI4 | PCLK2 = 100 МГц / 8 → **12,5 МГц** SCK (ST7735S до ~15 МГц) |
| SysTick | HCLK/8 = 25 МГц → 1 мс |

Частота 400 МГц выбрана сознательно: это гарантированно валидная конфигурация
для H743 (VOS0, 2 WS) и оставляет большой запас по таймингам SPI/экрана.
Для 480 МГц достаточно поменять PLLN на 192 (VCO 960 МГц) в `Core/Src/clock.c`.

---

## 2. Архитектура прошивки

```
firmware/
├── Core/
│   ├── Inc/
│   │   ├── main.h            общие прототипы
│   │   ├── board.h           пины платы, размеры экрана, ориентация
│   │   ├── lcd.h             низкоуровневый ST7735 (команды/пиксели)
│   │   ├── lv_conf.h         конфигурация LVGL 9.3
│   │   ├── stm32h7xx_hal_conf.h
│   │   ├── libc_shim.h       freestanding libc (string/malloc/printf/math)
│   │   └── math.h, string.h, stdlib.h, stdio.h, inttypes.h  → шимы
│   └── Src/
│       ├── startup_stm32h743xx.S  GNU as стартап + таблица векторов (150 IRQ)
│       ├── system_stm32h7xx.c     CMSIS SystemInit
│       ├── clock.c                400 МГц, PLL1
│       ├── systick.c              1 мс тик, HAL_GetTick/Delay
│       ├── gpio.c                 LED PE3, кнопка PC13
│       ├── spi.c                  SPI4 + CS/DC + передача блоков
│       ├── tim.c                  TIM1_CH2N подсветка
│       ├── lcd.c                  команды ST7735, окно, поток пикселей
│       ├── board_lvgl.c           порт LVGL: lv_st7735 + full-frame буфер
│       ├── ui.c                   сама бегущая строка (LVGL animation)
│       ├── libc_shim.c            memset/memcpy/malloc/sqrtf/...
│       ├── mini_printf.c          vsnprintf/snprintf/sprintf
│       ├── syscalls.c             заглушки newlib syscalls
│       ├── error_handler.c        мигание LED при фатальной ошибке
│       └── main.c
├── Drivers/                       ST HAL + CMSIS (STMicroelectronics, BSD-3)
├── third_party/lvgl/              LVGL 9.3 (MIT), только нужные модули
├── linker/STM32H743VITx_FLASH.ld  карта памяти
├── tools/elf2hex.py               ELF → Intel HEX (для Zig-сборки)
├── tools/fetch_zig.py             установка Zig-компилятора из PyPI
├── Makefile
└── release/firmware.hex|.bin      готовые образы
```

### Как устроен вывод на экран

1. `board_lvgl.c` создаёт дисплей через `lv_st7735_create()` — это официальный
   драйвер LVGL (`src/drivers/display/st7735`), который через
   `lv_lcd_generic_mipi` сам шлёт команды ST7735S (sleep out, MADCTL, COLMOD,
   gamma, display on) и умеет рисовать только изменённые области.
   Штатная таблица `lv_st7735` — от модуля BuyDisplay ER-TFTM018-3; для панели
   WeAct она перекрывается вендорской (`weact_init_cmd_list` в
   `board_lvgl.c`, значения из `SDK/HAL/STM32H743/03-LCD_Test`).
2. Ориентация: GUI рисуется в портрете **80×160**. Контроллер адресует
   память кадра 132 (столбцы) × 162 (строки), видимое окно панели лежит в
   строках 1…160 и столбцах 26…105, поэтому в `board.h` задано
   `LCD_GAP_X = 26`, `LCD_GAP_Y = 1`, а `lv_lcd_generic_mipi_set_address_mode()`
   выставляет `MADCTL = MY|MX|BGR = 0xC8` — ровно то, что делает
   вендорский BSP WeAct для `ORIENTATION_PORTRAIT`. Инверсия панели
   (HannStar) включается `lv_st7735_set_invert(disp, true)`.
   Если картинка окажется перевёрнутой/зеркальной — поменяйте
   `LCD_MIRROR_X/Y` в `Core/Inc/board.h`; для альбомной ориентации 160×80
   есть готовый набор: `LCD_SWAP_XY 1`, `LCD_MIRROR_X/Y 1`, `LCD_GAP_X 1`,
   `LCD_GAP_Y 26` (плюс обмен `LCD_WIDTH`/`LCD_HEIGHT`).
3. Кадровый буфер — один полный кадр 80×160×2 = 25,6 КБ в **AXI SRAM
   (0x24000000, D1)**. Эта память не кэшируется (кэш не включаем), поэтому
   DMA не нужен: после отрисовки LVGL отдаёт буфер в `flush_cb`, а тот гонит
   его по SPI4 одним куском (`RAMWR` + 25 600 байт ≈ 16 мс на 12,5 МГц).
4. Порядок байт: ST7735 ждёт пиксель big-endian, поэтому в `lv_conf.h`
   включён `LV_COLOR_16_SWAP` — LVGL сам быстро (32-битным циклом) меняет
   байты местами прямо перед `flush_cb`.
5. Бегущая строка сделана штатной анимацией LVGL
   (`lv_anim_*` + `lv_obj_set_x`), а не `HAL_Delay`-циклом: GUI остаётся
   отзывчивым, а текст плавно едет по градиентной полосе.

### Память

| Раздел | Адрес | Что там |
|---|---|---|
| FLASH | `0x0800_0000` | векторы, код, rodata (~321 КБ) |
| DTCM | `0x2000_0000` | стек 16 КБ (конец DTCM = `0x2000_4000`) |
| AXI SRAM | `0x2400_0000` | .data/.bss, куча LVGL 128 КБ, кадровый буфер 25,6 КБ |

Итого: **≈321 КБ Flash**, **≈170 КБ RAM** (включая стек 16 КБ) — с огромным запасом для H743VIT6.

---

## 3. Сборка

### Вариант A — обычный ARM GCC (рекомендуется)

Нужен `arm-none-eabi-gcc` с newlib (для Ubuntu/Debian:
`sudo apt install gcc-arm-none-eabi`, либо официальный
[xPack GNU Arm Embedded GCC](https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases)):

```bash
cd firmware
make TOOLCHAIN=arm -j8
# → build/firmware.hex, build/firmware.bin, build/firmware.elf, build/firmware.map
```

### Вариант B — Zig как C-компилятор (без root, всё из PyPI)

```bash
cd firmware
python3 tools/fetch_zig.py          # ставит Zig в tools/zig/ (~300 МБ)
export PATH="$PWD/tools/zig/bin:$PATH"
make TOOLCHAIN=zig -j8
```

Именно этой сборкой (`Zig 0.17.1`, `zig cc -target thumb-freestanding-eabihf
-mcpu=cortex_m7 -mfpu=fpv5-d16`) собран приложенный
[`release/firmware.hex`](release/firmware.hex).

Прошивка собирается **без libc** (`-ffreestanding -nostdlib`): LVGL работает
на своём встроенном mini-libc (`LV_STDLIB_BUILTIN`), а `memcpy/memset/malloc/
snprintf/sqrtf` даёт `Core/Src/libc_shim.c`. Поэтому бинарник воспроизводим
любым компилятором C11 для ARM, и не тянет newlib.

Флаги обеих сборок одинаковые по смыслу: `-O2 -Wall -Wextra`,
`-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard`,
`-ffunction-sections -fdata-sections -Wl,--gc-sections`.

---

## 4. Прошивка

### ST-LINK / SWD (STM32CubeProgrammer)

```bash
STM32_Programmer_CLI -c port=SWD -w firmware/release/firmware.hex -v -rst
# или просто: make flash
```

### DFU по USB-C (без ST-LINK)

1. Зажать BOOT0, нажать и отпустить NRST, отпустить BOOT0 — плата уйдёт в
   DFU-загрузчик.
2. Залить `release/firmware.bin` на адрес `0x08000000`:

```bash
STM32_Programmer_CLI -c port=USB1 -w firmware/release/firmware.bin 0x08000000 -v
```

Подойдёт и **WeAct Studio Download Tool** / STM32CubeIDE («External loader»
не нужен — пишем во внутренний Flash).

### UART (PA9/PA10, BOOT0 = 1)

`STM32_Programmer_CLI -c port=COM3 -w firmware.bin 0x08000000`

После прошивки: на экране появляется заголовок, разгорается подсветка и
едет «Hello world!», светодиод PE3 мигает с частотой 1 Гц.

---

## 5. Настройка под себя

| Что | Где |
|---|---|
| Текст бегущей строки, шрифт, скорость | `Core/Src/ui.c` (`MARQUEE_TEXT`, `lv_font_montserrat_20`, `MARQUEE_STEP_MS`) |
| Ориентация экрана / зеркала | `Core/Inc/board.h` (`LCD_SWAP_XY`, `LCD_MIRROR_X/Y`, `LCD_GAP_X/Y`) |
| Яркость подсветки | `Core/Src/main.c` (fade-in), `board_backlight_set()` 0…999 |
| Частота CPU | `Core/Src/clock.c` (PLLN 160 → 400 МГц, 192 → 480 МГц) |
| Частота SPI | `Core/Src/spi.c` (`SPI_BAUDRATEPRESCALER_8` → 12,5 МГц, _4_ → 25 МГц если экран держит) |
| Модули/шрифты LVGL | `Core/Inc/lv_conf.h` |

Экран 0,96" от WeAct бывает на панелях HannStar и BOE — они отличаются
инверсией и смещением. Сейчас включён вариант HannStar (`LCD_INVERT 1` в
`board.h`); если цвета «негативом» — поставьте `LCD_INVERT 0`; если картинка
сдвинута на 1–2 пикселя — поправьте `LCD_GAP_X/Y` в `board.h`.

---

## 6. Лицензии и источники

* ST HAL / CMSIS Device — BSD-3-Clause, © STMicroelectronics
  (`Drivers/.../LICENSE.md`); CMSIS Core — Apache-2.0 (ARM).
* LVGL 9.3 — MIT, © LVGL Kft (`third_party/lvgl/LICENCE.txt`).
* Пины и параметры панели сверены с официальным репозиторием
  [WeActStudio/MiniSTM32H7xx](https://github.com/WeActStudio/MiniSTM32H7xx)
  (GPL-3.0) — код оттуда не копировался, использованы только факты о железе.
* Код прошивки (`Core/`, `Makefile`, `tools/`) — можно использовать свободно.

---

## 7. Диагностика (если экран чёрный)

Поведение светодиода PE3 — это встроенный «код ошибки»:

| Что видно | Что означает |
|---|---|
| LED мигает **1 Гц** (0,5 с вкл / 0,5 с выкл), подсветка плавно разгорается за ~1,6 с | прошивка жива, LVGL и SPI работают — смотрите подсветку и панель |
| LED мигает **~8 Гц** (быстро) | сработал `ERROR_HANDLER()`: отказал HAL (SPI/таймер/клоки) |
| LED **не мигает вообще** | зависание до `main` (клоки, HSE, `SystemInit`) или плата в DFU/BOOT0 |

Известные причины чёрного экрана, которые уже исправлены в этой версии:

1. **SysTick был в 8 раз быстрее.** `SysTick_Config()` включает тактирование
   от ядра (CLKSOURCE = 1), а в коде делилось на 8. Из-за этого все паузы
   ST7735 (120 мс после reset, 300 мс после sleep-out) фактически длились
   15 и 37 мс — панель не успевала выйти из сна и оставалась тёмной при
   включённой подсветке.
2. **`.bss` не обнулялась.** Цикл в `startup_stm32h743xx.S` писал в память
   значение смещения (0, 4, 8, …) вместо нулей. Мусор попадал в `hspi4.Lock`,
   `HAL_SPI_Transmit()` возвращал `HAL_BUSY`, и `ERROR_HANDLER()` мигал LED.
3. **PE10 (подсветка) висел в воздухе** между `gpio_init()` и `tim1_pwm_init()`;
   теперь он сразу прижат к «выключено» (P-канал: высокий уровень).

Если и после этого темно, проверьте по порядку:

* **Подсветка.** При включении питания экран должен оставаться тёмным, а
  затем плавно разгореться. Если разгорается, но нет картинки — проблема в
  SPI/панели, а не в подсветке.
* **Панель.** У 0,96" модулей WeAct встречаются HannStar и BOE; они
  отличаются инверсией. Поставьте `LCD_INVERT 0` в `board.h`, если цвета
  выглядят «негативом».
* **Ориентация.** Перевёрнутая картинка — `LCD_MIRROR_X/Y`; повёрнутая на
  90° — набор для альбома из раздела 5.
* **Питание.** Если плата запитана от 3,3 В через SWD-программатор без
  USB, убедитесь, что стабилизатор держит ток подсветки (пиковый ток
  подсветки заметно выше тока ядра).
