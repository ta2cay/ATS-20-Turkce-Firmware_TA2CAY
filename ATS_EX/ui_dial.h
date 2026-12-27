#pragma once
// TA2CAY ana ekran: sinyal olceri (satir 2) ve bant kadrani (satir 6-7).
// Cizimler dogrudan sutun bayti olarak gonderilir: ek buyuk font gerekmez.
#include <avr/pgmspace.h>

#define SCREEN_W          128
#define METER_PAGE        2
#define DIAL_PAGE         6
#define LABEL_PAGE        7
#define GLYPH_W           5
#define CHAR_W            (GLYPH_W + 1)
#define METER_W           54      // cubuk genisligi (piksel = dBuV)
#define METER_TEXT_X      57
#define TAG_X             80      // olcerin saginda dalga etiketi
#define TAG_CHARS         8       // "HAM 160m"
#define S9_DBUV           34      // HF'de S9 = -73 dBm = 34 dBuV (50 ohm)
#define DB_PER_S          6
#define METER_PERIOD_MS   250     // I2C trafigini (olasi ses tikirtisini) sinirlar
#define SW_WINDOW_KHZ     100     // bant disinda kadranin gosterdigi aralik
#define DIAL_DIRTY        0xFFFF
#define METER_DIRTY       0xFF
#define LIST_ADDR         64      // EEPROM: [sihir][harf sayisi][glifler][kayitlar][0]
#define LIST_MAGIC        0x5A
#define NAME_PERIOD_MS    3000    // ayni frekanstaki adlar arasi gecis
#define RASTER_KHZ        9       // UD/OD kanal araligi
#define DIAL_LIFT         2       // cizgi ile alttaki yazi arasi bosluk: U noktalari degmesin

struct DialBand { uint16_t lo, hi; uint8_t metre; uint8_t ham; }; // metre 0 = CB

const DialBand g_dialBands[] PROGMEM =
{
    { 1810,  2000, 160, 1}, { 2300,  2495, 120, 0}, { 3200,  3400,  90, 0},
    { 3500,  3800,  80, 1}, { 3900,  4000,  75, 0}, { 4750,  5060,  60, 0},
    { 5900,  6200,  49, 0}, { 7000,  7200,  40, 1}, { 7200,  7450,  41, 0},
    { 9400,  9900,  31, 0}, {10100, 10150,  30, 1}, {11600, 12100,  25, 0},
    {13570, 13870,  22, 0}, {14000, 14350,  20, 1}, {15100, 15830,  19, 0},
    {17480, 17900,  16, 0}, {18068, 18168,  17, 1}, {18900, 19020,  15, 0},
    {21000, 21450,  15, 1}, {21450, 21850,  13, 0}, {24890, 24990,  12, 1},
    {25670, 26100,  11, 0}, {26965, 27405,   0, 0}, {28000, 29700,  10, 1},
};


bool isSSB();
bool lowerLineBusy();

// Kutuphane cagrisi tek yerde acilsin (flash tasarrufu)
__attribute__((noinline)) void readSignal()
{
    g_si4735.getCurrentReceivedSignalQuality();
}

uint16_t g_dialShownLo = DIAL_DIRTY;
uint8_t g_meterShown = METER_DIRTY;

// EEPROM okuma tek yerde: her cagri yerinde satir ici acilmasin (flash tasarrufu)
#include "sw_data.h"

__attribute__((noinline)) uint8_t eeRead(uint16_t a)
{
    return EEPROM.read(a);
}

// Harf sirasi stations.py ile ayni: rakamlar, m, +, A..Z, ...
uint8_t glyphOf(char c)
{
    if (c >= 'A')
        return c == 'm' ? 11 : c - 'A' + 13;
    if (c >= '0')
        return c - '0' + 1;
    return c == '+' ? 12 : 0;
}

// startData/endData arasinda cagrilir; idx 0 = bosluk
void emitGlyph(uint8_t idx, uint8_t mask)
{
    uint16_t a = LIST_ADDR + 2 - GLYPH_W + idx * GLYPH_W;
    for (uint8_t i = 0; i < CHAR_W; i++)
        oled.sendData((idx && i < GLYPH_W ? eeRead(a + i) : 0) ^ mask);
}

void printSmall(uint8_t x, uint8_t page, const char* s, bool invert = false)
{
    oled.setCursor(x, page);
    oled.startData();
    while (*s)
        emitGlyph(glyphOf(*s++), invert ? 0xFF : 0x00);
    oled.endData();
}

void blankPage(uint8_t page)
{
    oled.setCursor(0, page);
    oled.startData();
    oled.repeatData(0, SCREEN_W);
    oled.endData();
}

char* appendNumber(char* out, uint16_t v)
{
    uint8_t len = ilen(v);
    convertToChar(out, v, len);
    return out + len;
}

// key = frekans/9. want. eslesmenin adres'ini name'e yazar, toplam eslesmeyi dondurur.
// Kayit: [n][n adet frekans/9][harf indisleri, sonuncusu |0x80]
uint8_t findStation(uint8_t key, uint8_t want, uint16_t& name)
{
    uint16_t a = LIST_ADDR + 2 + eeRead(LIST_ADDR + 1) * GLYPH_W;
    uint8_t matches = 0, n;
    while ((n = eeRead(a++)) && n < 0x80) // 0 = son, 0xFF = bos EEPROM
    {
        bool hit = false;
        while (n--)
            hit |= eeRead(a++) == key;
        if (hit && matches++ == want)
            name = a;
        while (!(eeRead(a++) & 0x80));
    }
    return matches;
}

// Kisa dalga kaydinin kimligi: SW_ID | sira<<1 | sayfa (0 ad, 1 saat)
#define SW_ID           0x8000
#define LINE_CHARS      21
#define DOT_GLYPH       39      // '.' harf sirasi: stations.py
#define ZERO_GLYPH      1

// Kisa dalgada ayni frekanstaki her kayit icin once ad, sonra yayin saati doner
uint16_t swStationAt(uint16_t f)
{
    uint8_t total = 0;
    for (uint8_t i = 0; i < SW_COUNT; i++)
        total += pgm_read_word(&g_sw[i].khz) == f;
    if (!total)
        return 0;

    uint8_t slot = (millis() / NAME_PERIOD_MS) % (total * 2);
    uint8_t i = 0, skip = slot / 2;
    while (pgm_read_word(&g_sw[i].khz) != f || skip--)
        i++;
    return SW_ID | (i << 1) | (slot & 1);
}

// Gosterilecek adin kimligi (orta/uzun dalgada EEPROM adresi); yoksa 0
uint16_t stationAt(uint16_t f)
{
    if (g_bandIndex > SW_BAND_TYPE || eeRead(LIST_ADDR) != LIST_MAGIC)
        return 0;
    if (g_bandIndex == SW_BAND_TYPE)
        return swStationAt(f);
    if (f % RASTER_KHZ)
        return 0;

    uint16_t name = 0;
    uint8_t total = findStation(f / RASTER_KHZ, 0, name);
    if (total > 1)
        findStation(f / RASTER_KHZ, (millis() / NAME_PERIOD_MS) % total, name);
    return name;
}

uint8_t* appendText(uint8_t* out, uint8_t index)
{
    const uint8_t* p = g_swText;
    while (index)
        if (pgm_read_byte(p++) & 0x80)
            index--;
    uint8_t c;
    do
    {
        c = pgm_read_byte(p++);
        *out++ = c & 0x7F;
    } while (!(c & 0x80));
    return out;
}

uint8_t* appendTime(uint8_t* out, uint8_t tenMinutes)
{
    uint8_t hour = tenMinutes / 6;
    *out++ = ZERO_GLYPH + hour / 10;
    *out++ = ZERO_GLYPH + hour % 10;
    *out++ = DOT_GLYPH;
    *out++ = ZERO_GLYPH + tenMinutes % 6;
    *out++ = ZERO_GLYPH;
    return out;
}

uint8_t composeSw(uint16_t id, uint8_t* line)
{
    SwEntry e;
    memcpy_P(&e, &g_sw[(id & ~SW_ID) >> 1], sizeof(e));
    uint8_t* out = line;
    if (id & 1)
    {
        out = appendText(out, SW_TEXT_SAAT);
        out = appendTime(out, e.from);
        *out++ = glyphOf('Q'); // Q yuvasinda tire sekli var
        out = appendTime(out, e.to);
    }
    else
    {
        out = appendText(out, e.who >> 5);
        out = appendText(out, SW_TEXT_LANG + (e.who & 0x1F));
    }
    return out - line;
}

// Ad, alt satirin tamamina ortalanir (en cok LINE_CHARS karakter)
void printStation(uint16_t id)
{
    uint8_t line[LINE_CHARS];
    uint8_t len = 0;
    if (id & SW_ID)
        len = composeSw(id, line);
    else
    {
        uint8_t c;
        do
        {
            c = eeRead(id++);
            line[len++] = c & 0x7F;
        } while (!(c & 0x80));
    }

    blankPage(LABEL_PAGE);
    oled.setCursor((SCREEN_W - len * CHAR_W) / 2, LABEL_PAGE);
    oled.startData();
    for (uint8_t i = 0; i < len; i++)
        emitGlyph(line[i], 0);
    oled.endData();
}

#define UD_HI_KHZ         420     // etiket sinirlari kullanici tanimi
#define OD_LO_KHZ         522
#define OD_HI_KHZ         1610
#define NO_DIAL_BAND      0xFF

// SSB'de gercek dinlenen frekans BFO kaymasini da icerir
__attribute__((noinline)) uint16_t shownFreq()
{
    uint16_t f = g_currentFrequency;
    if (isSSB())
        f += g_currentBFO / 1000;
    return f;
}

__attribute__((noinline)) uint8_t findDialBand(uint16_t f)
{
    for (uint8_t i = 0; i < sizeof(g_dialBands) / sizeof(DialBand); i++)
        if (f >= pgm_read_word(&g_dialBands[i].lo) && f <= pgm_read_word(&g_dialBands[i].hi))
            return i;
    return NO_DIAL_BAND;
}

// Dalga etiketi: UD / OD / KD 49m / HAM 40m / CB. FM'de ve 421-521 arasinda bos
void drawWaveTag()
{
    uint16_t f = shownFreq();
    const char* wave = "KD";
    uint8_t metre = 0;

    if (g_currentMode == FM || (f > UD_HI_KHZ && f < OD_LO_KHZ))
        wave = "";
    else if (f <= UD_HI_KHZ)
        wave = "UD";
    else if (f <= OD_HI_KHZ)
        wave = "OD";
    else
    {
        uint8_t i = findDialBand(f);
        if (i != NO_DIAL_BAND)
        {
            metre = pgm_read_byte(&g_dialBands[i].metre);
            if (!metre)
                wave = "CB";
            else if (pgm_read_byte(&g_dialBands[i].ham))
                wave = "HAM";
        }
    }

    char t[TAG_CHARS + 2];
    char* p = t;
    while (*wave)
        *p++ = *wave++;
    if (metre)
    {
        *p++ = ' ';
        p = appendNumber(p, metre);
        *p++ = 'm';
    }
    while (p < t + TAG_CHARS) // eski etiketin artigi kalmasin
        *p++ = ' ';
    *p = 0;
    printSmall(TAG_X, METER_PAGE, t);
}

// Kadran araligini ve orta yaziyi secer
void dialRange(uint16_t f, uint16_t& lo, uint16_t& hi, char* name)
{
    if (g_bandIndex != SW_BAND_TYPE)
    {
        lo = g_bandList[g_bandIndex].minimumFreq;
        hi = g_bandList[g_bandIndex].maximumFreq;
        strcpy(name, g_bandIndex == FM_BAND_TYPE ? "FM" : bandTags[g_bandIndex]);
        return;
    }

    uint8_t i = findDialBand(f);
    if (i != NO_DIAL_BAND)
    {
        lo = pgm_read_word(&g_dialBands[i].lo);
        hi = pgm_read_word(&g_dialBands[i].hi);
        uint8_t metre = pgm_read_byte(&g_dialBands[i].metre);
        if (!metre)
            strcpy(name, "CB");
        else
        {
            char* p = appendNumber(name, metre);
            strcpy(p, pgm_read_byte(&g_dialBands[i].ham) ? "m HAM" : "m YAYIN");
        }
        return;
    }

    lo = f - f % SW_WINDOW_KHZ;
    hi = lo + SW_WINDOW_KHZ;
    strcpy(name, "SW");
}

// Ibre + bant kenarlari. Yalniz degisen satir yeniden cizilir (ayar hizi korunur)
void drawDial()
{
    static uint16_t shownHi;
    static uint8_t shownPos;
    static bool shownInvert;
    static uint16_t shownName;

    uint16_t f = shownFreq();

    uint16_t lo, hi;
    char name[10];
    dialRange(f, lo, hi, name);

    uint8_t pos = f <= lo ? 0 : (f >= hi ? SCREEN_W - 1 : uint32_t(f - lo) * (SCREEN_W - 1) / (hi - lo));
    bool invert = g_cmdBand && g_currentMode != FM;
    bool all = g_dialShownLo == DIAL_DIRTY;
    uint16_t station = g_cmdBand ? 0 : stationAt(f); // bant secerken bant adi
    bool range = all || lo != g_dialShownLo || hi != shownHi || invert != shownInvert || station != shownName;

    if (range || pos != shownPos)
    {
        oled.setCursor(0, DIAL_PAGE);
        oled.startData();
        for (uint8_t x = 0; x < SCREEN_W; x++)
        {
            uint8_t col = 0x80;                                  // taban cizgisi
            if (!(x & 7)) col = 0xC0;                            // kucuk centik
            if (!(x & 31) || x == SCREEN_W - 1) col = 0xF0;      // ceyrek cizgisi
            int8_t d = x > pos ? x - pos : pos - x;
            if (d <= 2) col |= 0x0C;                             // ibre basi
            if (d <= 1) col = 0xFE;
            oled.sendData(col >> DIAL_LIFT);
        }
        oled.endData();
    }

    if (range && station)
        printStation(station);
    else if (range)
    {
        char num[6];
        uint16_t scale = g_bandIndex == FM_BAND_TYPE ? 100 : 1;  // FM: 10 kHz birimi -> MHz
        blankPage(LABEL_PAGE);
        appendNumber(num, lo / scale);
        printSmall(0, LABEL_PAGE, num);
        uint8_t len = appendNumber(num, hi / scale) - num;
        printSmall(SCREEN_W - len * CHAR_W, LABEL_PAGE, num);
        printSmall((SCREEN_W - strlen8(name) * CHAR_W) / 2, LABEL_PAGE, name, invert);
    }

    g_dialShownLo = lo;
    shownHi = hi;
    shownPos = pos;
    shownInvert = invert;
    shownName = station;
}

// S olceri: S9'a kadar 6 dB adim, ustu "+dB". Si4732 RSSI kalibre degil: yaklasik deger
void drawMeter(uint8_t rssi)
{
    uint8_t fill = rssi; // dongu METER_W'de keser
    oled.setCursor(0, METER_PAGE);
    oled.startData();
    for (uint8_t x = 0; x < METER_W; x++)
    {
        uint8_t col = 0x40;                       // olcek cizgisi
        if (x == 10 || x == 22 || x == 53) col = 0x60; // S5, S7, +20
        if (x == S9_DBUV) col = 0x70;             // S9
        if (x < fill && (x & 3) != 3) col |= 0x1E;
        oled.sendData(col);
    }
    oled.endData();

    char t[4] = { 'S', '9', ' ', 0 };
    if (rssi < S9_DBUV)
        t[1] = '0' + (rssi + DB_PER_S * 9 - S9_DBUV) / DB_PER_S;
    else if (rssi > S9_DBUV)
    {
        uint8_t over = rssi - S9_DBUV;
        t[0] = '+';
        t[2] = 0;
        appendNumber(&t[1], over > 99 ? 99 : over);
    }
    printSmall(METER_TEXT_X, METER_PAGE, t);
}
