#pragma once
// TA2CAY "Turkce tara": dugmeyi basili tutunca listedeki Turkce yayin frekanslarini
// sirayla dener, sinyal bulunan ilkinde durur. Cihazda saat yok; sinyale bakilir.

#define SCAN_SETTLE_MS      400     // AM'de SNR olcumunun oturmasi icin bekleme
#define SCAN_POLL_MS        10      // bekleme icinde tus yoklama araligi
#define SCAN_MIN_SNR        5       // dB; gurultude duruyorsa artir, yayini atliyorsa azalt
#define SCAN_HOLD_TICKS     6       // uzun basmadan sonra ek 48 ms adimlari (toplam ~0,6 sn)
#define SCAN_NOTICE_MS      1500
#define SW_LANG_MASK        0x1F    // g_sw.who alt bitleri: dil (0 = Turkce)

// TRT orta dalga (10-16). Kisa dalga listesinden sonra denenir
const uint16_t g_scanMw[] PROGMEM = { 630, 891, 927, 954, 1062 };
#define SCAN_MW_COUNT       (sizeof(g_scanMw) / sizeof(g_scanMw[0]))
#define SCAN_COUNT          (SW_COUNT + SCAN_MW_COUNT)

uint8_t g_scanPos = SCAN_COUNT - 1;     // tekrar uzun basinca kaldigi yerden surer

// 0 = bu kayit Turkce degil
uint16_t scanFreq(uint8_t i)
{
    if (i >= SW_COUNT)
        return pgm_read_word(&g_scanMw[i - SW_COUNT]);
    if (pgm_read_byte(&g_sw[i].who) & SW_LANG_MASK)
        return 0;
    return pgm_read_word(&g_sw[i].khz);
}

// D4..D11 tuslari ve A0 (encoder dugmesi), hepsi aktif dusuk
__attribute__((noinline)) bool anyKeyDown()
{
    return (PIND & 0xF0) != 0xF0 || (PINB & 0x0F) != 0x0F || !(PINC & 0x01);
}

void turkceTara()
{
    uint8_t homeBand = g_bandIndex;
    uint16_t homeFreq = g_currentFrequency;
    uint8_t volume = g_si4735.getCurrentVolume();

    g_ssbLoaded = false;            // tarama her zaman AM
    g_bandIndex = SW_BAND_TYPE;
    applyBandConfiguration();
    g_si4735.setVolume(0);          // gecislerde cizirti duyulmasin

    bool found = false, stopped = false;
    for (uint8_t n = 0; n < SCAN_COUNT && !found && !stopped; n++)
    {
        if (++g_scanPos >= SCAN_COUNT)
            g_scanPos = 0;
        uint16_t f = scanFreq(g_scanPos);
        if (!f)
            continue;

        g_bandIndex = f < SW_LIMIT_LOW ? MW_BAND_TYPE : SW_BAND_TYPE;
        g_currentFrequency = f;
        g_si4735.setTuneFrequencyAntennaCapacitor(uint16_t(g_bandIndex == SW_BAND_TYPE));
        g_si4735.setFrequency(f);
        showFrequency();

        for (uint8_t t = SCAN_SETTLE_MS / SCAN_POLL_MS; t && !stopped; t--)
        {
            delay(SCAN_POLL_MS);
            stopped = anyKeyDown() || g_encoderCount;
        }
        readSignal();
        found = g_si4735.getCurrentSNR() >= SCAN_MIN_SNR;
    }

    if (!found && !stopped)         // bulunamadi: basladigi yere don
    {
        g_bandIndex = homeBand;
        g_currentFrequency = homeFreq;
        blankPage(LABEL_PAGE);
        printSmall((SCREEN_W - 7 * CHAR_W) / 2, LABEL_PAGE, "SES YOK");
        delay(SCAN_NOTICE_MS);
    }
    g_bandList[g_bandIndex].currentFreq = g_currentFrequency;
    g_si4735.setVolume(volume);     // once ses: ekran dogru seviyeyi gostersin
    applyBandConfiguration();       // adim, anten kondansatoru ve ekran banda gore

    while (anyKeyDown());           // durduran tus ayrica islev yapmasin
    g_encoderCount = 0;
}
