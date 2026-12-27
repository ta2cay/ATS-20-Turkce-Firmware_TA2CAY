# ATS-20 Türkçe Firmware (TA2CAY)

ATS-20 / ATS-20+ alıcısı (ATmega328P + Si4732) için Türkçe istasyon adlı yazılım. USB kablosuyla yüklenir, programlayıcı gerekmez.

*Turkish edition of ATS_EX for the ATS-20 receiver: on-screen Turkish station names on LW/MW/SW, a new main screen with S-meter and band dial, and boot to the last used frequency. [English summary](#english-summary).*

## Gerçek cihazda

![ATS-20 üzerinde v1.7, 15350 kHz](img/cihaz_15350.jpg)

![Açılıştan ana ekrana (gerçek cihaz)](img/cihaz_acilis.gif)

## Ekranlar

![Kısa dalga](img/kisa_dalga_5980.png) ![Orta dalga](img/orta_dalga_891.png)
![Uzun dalga](img/uzun_dalga_225.png) ![Amatör bant](img/ham_7074.png)
![CB](img/cb_27205.png) ![SSB](img/ssb_15240.png)
![Açılış](img/acilis.png) ![Türkçe tara](img/turkce_tara_15350.png)

*Görüntüler simülatörden (simavr) alınmıştır.*

## Yenilikler: v1.7

- **Türkçe tara:** encoder düğmesini yaklaşık 1 saniye basılı tutup bırak. Listedeki Türkçe yayın frekansları gezilir, sinyal bulunan yerde durulur.
- **Yeni açılış ekranı.**
- Bant durakları, otomatik adım ve yeni dalga etiketi (v1.6).

Tüm değişiklikler: [CHANGELOG.md](CHANGELOG.md).

## Özellikler

- **İstasyon adları (Türkçe):** uzun ve orta dalgada istasyon adı; kısa dalgada Türkiye'nin Sesi frekansları ile Çin ve İran'ın Türkçe yayınları, yayın saatiyle birlikte. Aynı frekansta birden fazla kayıt varsa 3 saniyede bir döner.
- **Dalga etiketi:** S ölçerin sağında `UD`, `OD`, `KD 49m`, `HAM 40m`, `CB`.
- **Bant durakları:** bant değiştirirken boş frekanslar yerine bilinen duraklara gidilir (UD 225, OD 891, KD 1840-28500 arası 17 durak).
- **Otomatik adım:** UD 1 kHz, OD 9 kHz, KD 5 kHz, SSB 1 kHz. `STEP` ile değiştirilebilir.
- **Yeni ana ekran:** sürekli S ölçer (yaklaşık değer), bant kadranı (HAM / YAYIN, metre bandı).
- **Açılış:** anten simgeli Türkçe açılış ekranı; son kullanılan frekans, AM modu.
- **Türkçe tara:** kısa dalgadaki Türkçe yayın frekanslarını ve TRT orta dalgayı gezer, sinyal bulduğunda durur. Herhangi bir tuş ya da düğmeyi çevirmek durdurur.
- **10 hafıza kanalı:** boş yuvalara hazır frekanslar yazılır.

Ad yalnızca frekansa bakar; duyulan istasyonu tanımaz. Cihazda saat yoktur; adlar her saatte görünür.

## Tuşlar

| Tuş | Kısa basma | Uzun basma |
|---|---|---|
| Encoder (düğme) | Adım seçimi / onay | **Türkçe tara** (yaklaşık 1 sn tut, bırak) |
| MODE | AM, LSB, USB, CW | Hafıza kanalları |
| BAND+ | Bant seçimi | Bantlarda ileri |
| BAND- | Ayarlar | Bantlarda geri |
| VOL+ | Ses ayarı | Sesi artır |
| VOL- | Sessiz | Sesi azalt |
| BW | Filtre genişliği | |
| STEP | Adım seçimi | RSSI / SNR sayıları |
| AGC | Ekranı kapat / aç | SSB SYNC |

Hafıza açıkken: düğme çevirerek kanal seçilir, düğmeye basınca çağrılır, `MODE` kısa basınca o anki frekans kaydedilir.

Ayarların tümü ve diğer ayrıntılar için temel kılavuz: [README_ORIGINAL.md](README_ORIGINAL.md). Bu sürümde farklı olanlar aşağıdadır.

## Temel sürümde olup burada olmayanlar

ATmega328P'nin belleği dolu olduğu için çıkarıldı: RDS (FM istasyon adı, yazı, saat), otomatik istasyon arama (`Sca` ayarı etkisiz), ekran kapatma zamanlayıcısı, FM stereo göstergesi, pil göstergesi.

## Yükleme

**Önce mevcut yazılımını yedekle.** `COM4` yerine kendi portunu yaz:

```
avrdude -c arduino -p m328p -P COM4 -b 57600 -U flash:r:yedek.hex:i
```

İki dosya **sırayla** yüklenir ([Releases](../../releases) veya `firmware/` klasörü).

1. İstasyon listesi (bir kez). Ekranda `LISTE TAMAM` yazmalı:

```
avrdude -c arduino -p m328p -P COM4 -b 57600 -D -U flash:w:TA2CAY_istasyon_listesi_yukle.hex:i
```

2. Ana yazılım:

```
avrdude -c arduino -p m328p -P COM4 -b 57600 -D -U flash:w:TA2CAY_ATS20_v1.7.hex:i
```

- Windows'ta grafik arayüz için AVRDUDESS kullanılabilir (kart: Arduino Nano ATmega328P).
- Yeni bootloader'lı kartlarda hız `115200` olur.
- İlk kurulumdan sonra ayarlar karışık görünürse, düğmeye basılı tutarak cihazı aç (ayarlar sıfırlanır).
- Liste yüklenmeden ana yazılım yüklenirse alt satırdaki yazılar görünmez veya bozuk görünür.

## İstasyon listeleri

- [Uzun ve orta dalga](istasyon_listesi.txt): [BDXC DX Guides](https://www.bdxc.org.uk/) (orta dalga 18 Kasım 2026, uzun dalga 10 Ağustos 2026).
- [Kısa dalga](kisa_dalga_listesi.txt): [EiBi](http://www.eibispace.de/) B26 (25 Ekim 2026 - 28 Mart 2027), saatler Türkiye saati.

Listeler yayın dönemine göre değişir. Güncellemek için `tools/stations.py` (UD/OD) veya `tools/sw.py` (KD) düzenlenip çalıştırılır, sonra yeniden derlenir.

## Derleme

Arduino IDE'nin varsayılan ayarlarıyla belleğe **sığmaz**. `tools/build.sh` kullanılır (v1.7: 30710 / 30720 bayt):

```
R=kutuphane_klasoru tools/build.sh ATS_EX cikti
```

Gerekenler: avr-gcc 7.3.0 ve `R` klasörü altında [ArduinoCore-avr](https://github.com/arduino/ArduinoCore-avr), [pu2clr_SI4735](https://github.com/pu2clr/SI4735) 2.1.8, [Tiny4kOLED](https://github.com/datacute/Tiny4kOLED) 2.3.0, [TinyOLED-Fonts](https://github.com/datacute/TinyOLED-Fonts).

Watchdog bilerek kapalıdır: eski bootloader'da reset döngüsüne girebilir.

## Denenen donanım

ATS-20, Arduino Nano (eski bootloader, 57600), CH340 USB. Uno revizyonunda ve başka kartlarda denenmedi. Yükleme sorumluluğu kullanıcıya aittir.

## Katkı ve lisans

- [Goshante - ATS_EX](https://github.com/goshante/ats20_ats_ex): temel yazılım
- [linktoken - ATS_EX v1.18m](https://github.com/linktoken/ats20_ats_ex): hata düzeltmeleri ve ek özellikler (bu depo onun üzerine kurulu)
- [PU2CLR - SI4735 kütüphanesi](https://github.com/pu2clr/SI4735): Ricardo Lima Caratti
- İstasyon verisi: EiBi ve BDXC
- [Ben Buxton - Rotary](https://github.com/brianlow/Rotary): encoder kodu (GPL-3.0)

Lisans: Goshante, linktoken ve TA2CAY kodu MIT ([LICENCE](LICENCE)). Encoder kodu GPL-3.0 olduğu için derlenmiş `.hex` dosyaları GPL-3.0 koşullarıyla dağıtılır. SSB yaması (Silicon Labs) bu lisansların kapsamında değildir. Ayrıntılar: [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

## English summary

Fork of linktoken's ATS_EX v1.18m (itself a fork of Goshante's ATS_EX). Adds Turkish station names for LW/MW and for Turkish broadcasts on SW, a UD/OD/KD/CB band tag (LW/MW/SW/CB), a new main screen, band stops with automatic tuning step, a scan of Turkish broadcasts and boot-to-last-frequency in AM. RDS, seek, screen timeout, stereo indicator and battery display are removed to fit. Flash the station list loader first, then the firmware (see the commands above). Tested only on a Nano-based ATS-20 with the old bootloader. Compiled firmware is distributed under GPL-3.0; see THIRD_PARTY_LICENSES.md.

73, TA2CAY
