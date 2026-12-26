// Tek seferlik yukleyici: istasyon listesini EEPROM'a yazar. Radyo kodu degildir.
// Yalniz LIST_ADDR..LIST_ADDR+LIST_SIZE yazilir; ayarlar ve hafiza kanallari korunur.
#include <EEPROM.h>
#include <Tiny4kOLED.h>
#include <PixelOperatorBold.h>
#include <avr/pgmspace.h>
#include "stations_data.h"

void setup()
{
    // Sihirli bayt en son yazilir: yarim kalan liste gecerli sayilmaz
    EEPROM.update(LIST_ADDR, 0xFF);
    for (uint16_t i = 1; i < LIST_SIZE; i++)
        EEPROM.update(LIST_ADDR + i, pgm_read_byte(&g_list[i]));
    EEPROM.update(LIST_ADDR, pgm_read_byte(&g_list[0]));

    bool ok = true;
    for (uint16_t i = 0; i < LIST_SIZE; i++)
        ok &= EEPROM.read(LIST_ADDR + i) == pgm_read_byte(&g_list[i]);

    oled.begin(128, 64, sizeof(tiny4koled_init_128x64br), tiny4koled_init_128x64br);
    oled.clear();
    oled.on();
    oled.setFont(FONT8X16POB);
    oled.setCursor(0, 2);
    oled.print(ok ? "  LISTE TAMAM" : "  LISTE HATASI");
}

void loop() {}

// Derleme betigi cekirdegin main.cpp'sini almaz
int main(void)
{
    init();
    setup();
    for (;;);
}
