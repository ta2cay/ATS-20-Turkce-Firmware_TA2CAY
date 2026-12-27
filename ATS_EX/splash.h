#pragma once
// TA2CAY acilis ekrani. Yanan piksel az tutulur: parlak ekrandan cikis hoparlorde tik yapiyor.
#define SPLASH_LOGO_X   47      // (128 - LOGO_W) / 2
#define SPLASH_TR_X     20      // "TURKCE v1.7" satiri
#define SPLASH_TR_PAGE  6
// Yazi tipinde 'q' = U-umlaut, 'j' = C-cedilla
#define SPLASH_TURKCE   "TqRKjE v1.7"
#ifndef SPLASH_VARIANT
#define SPLASH_VARIANT  2
#endif
#if SPLASH_VARIANT != 3
#include "splash_logo.h"
#endif

#if SPLASH_VARIANT == 3
// Kadran: ibre soldan saga gecer
#define SWEEP_PAGE      4
#define SWEEP_STEP_MS   6
uint8_t scaleColumn(uint8_t x)
{
    if (!(x & 31)) return 0xF8;
    if (!(x & 7))  return 0xE0;
    return 0x80;
}

void splashColumns(uint8_t x, uint8_t bits)
{
    oled.setCursor(x, SWEEP_PAGE);
    oled.startData();
    oled.sendData(bits);
    oled.sendData(bits);
    oled.endData();
}
#endif

void showSplash()
{
#if SPLASH_VARIANT != 3
    const uint8_t* src = g_logo;
    for (uint8_t p = 0; p < LOGO_PAGES; p++)
    {
        oled.setCursor(SPLASH_LOGO_X, p + 1);
        oled.startData();
        for (uint8_t i = 0; i < LOGO_W; i++)
            oled.sendData(pgm_read_byte(src++));
        oled.endData();
    }
    oledPrint("TA2CAY", 40, 4, DEFAULT_FONT);
    oledPrint(SPLASH_TURKCE, SPLASH_TR_X, SPLASH_TR_PAGE);
#else
    oledPrint("TA2CAY ATS-20", 12, 1, DEFAULT_FONT);
    oledPrint(SPLASH_TURKCE, SPLASH_TR_X, SPLASH_TR_PAGE);
    for (uint8_t x = 0; x < 127; x++)
        splashColumns(x, scaleColumn(x));
    for (uint8_t x = 0; x < 126; x += 2)
    {
        splashColumns(x, 0xFF);
        delay(SWEEP_STEP_MS);
        if (x < 124)
        {
            splashColumns(x, scaleColumn(x));
        }
    }
#endif
}
