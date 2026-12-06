# Тестовая прошивка для WeAct MiniSTM32H7xx (STM32H743VIT6)

Бегущая строка **«Hello world!»** на встроенном экране 0,96" ST7735S,
графика — **LVGL 9.3** (штатный драйвер `lv_st7735`).

* **Готовая прошивка:** [`firmware/release/firmware.hex`](firmware/release/firmware.hex)
  (Intel HEX, `0x08000000`) и [`firmware/release/firmware.bin`](firmware/release/firmware.bin) (DFU).
* **Как это выглядит:** [`docs/screen-preview.png`](docs/screen-preview.png)
  (кадр GUI, отрисованный тем же кодом LVGL на хосте).
* **Исходники и документация:** [`firmware/README.md`](firmware/README.md)
* **Сборка:** `cd firmware && make TOOLCHAIN=arm -j8`
  (или `make TOOLCHAIN=zig -j8` после `python3 tools/fetch_zig.py`).

Кратко о железе: STM32H743VIT6 @ 400 МГц, экран по SPI4
(CS=PE11, DC=PE13, SCK=PE12, MOSI=PE14), подсветка — TIM1_CH2N на PE10,
LED — PE3, кнопка K1 — PC13.
