#pragma once
//TA2CAY factory presets for slots M0..M9. Only written into EMPTY slots.
//Fixed, long-standing frequencies only: broadcast schedules change every season.
//Include after globals.h (needs the band and mode enums).

//Each entry is a shortwave frequency in kHz; the top bit selects LSB (else USB).
#define PRESET_LSB_BIT 0x8000
#define PRESET_USB(khz) uint16_t(khz)
#define PRESET_LSB(khz) uint16_t((khz) | PRESET_LSB_BIT)

const uint16_t g_presets[MEMORY_SLOTS] PROGMEM =
{
    PRESET_USB(3573),  //M0 FT8 80m
    PRESET_USB(7074),  //M1 FT8 40m
    PRESET_USB(14074), //M2 FT8 20m
    PRESET_LSB(3700),  //M3 80m voice
    PRESET_LSB(7100),  //M4 40m voice
    PRESET_USB(14200), //M5 20m voice
    PRESET_USB(14230), //M6 SSTV pictures
    PRESET_USB(5505),  //M7 Shannon VOLMET (aviation weather)
    PRESET_USB(9996),  //M8 RWM Moscow time signal
    PRESET_USB(27555), //M9 11m calling
};
