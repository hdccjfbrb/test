# Хост-симуляция GUI (необязательно)

Позволяет посмотреть интерфейс без железа: тот же код LVGL, что и в прошивке,
рендерится обычным `gcc` в кадровый буфер 80×160 и сохраняется в PNG.

```bash
cd firmware/tools/sim
gcc -O2 -w -I. -I../../third_party/lvgl -DLV_CONF_INCLUDE_SIMPLE \
    sim.c $(find ../../third_party/lvgl/src -name '*.c' \
      | grep -v -E 'drivers/(nuttx|sdl|qnx|wayland|x11|fbdev|evdev|libinput|drm|windows|glfw|opengles|eglfs)|examples') \
    -lm -o sim
./sim frame 3 900        # frame0.ppm ... frame2.ppm
python3 ppm2png.py frame0.ppm frame0.png 4
```

`lv_conf.h` здесь — упрощённый (без ST7735-драйвера, без swap байт),
`inc/board.h` — заглушка вместо заголовка платы.
