import os
ROOT=os.path.join(os.path.dirname(os.path.abspath(__file__)),"..")
# Uretir: stations_data.h (EEPROM blogu) + istasyon_listesi.txt
# Kaynak: BDXC DX Guides (mideastMW, europeMW, africaMW: 18 Kas 2026), BDXC longwave (10 Agu 2026)
STATIONS = [
 ("TRT ANTALYA 10-16",[891]), ("TRT ÇUKUROVA 10-16",[630]), ("TRT İZMİR 10-16",[927]),
 ("TRT TRABZON 10-16",[954]), ("TRT GAP 10-16",[1062]),
 ("ROMANYA",[153,558,756,855,909,1053,1152,1179,630]),
 ("MACARİSTAN",[540,1188]), ("BULGARİSTAN",[576]), ("MOLDOVA",[873,621]),
 ("RUSYA",[999,1413]), ("UKRAYNA",[1278]), ("YUNANİSTAN",[729,1512]),
 ("BBC KIBRIS",[639,720]), ("POLONYA",[225]), ("FRANSA SAATİ",[162]),
 ("CEZAYİR",[153,252,531,549,576,891,981]), ("FAS",[171,540,612,711]),
 ("TUNUS",[585,630]), ("MISIR",[558,711,774,819,864,1080,1071,1161,1341]),
 ("İRAN",[558,639,657,693,720,747,774,783,801,810,873,945,963,972,1008,1071,1098,1161,1368]), ("İRAN DIŞ YAYIN",[576,612,702,765,1449]), ("İRAN KÜLTÜR",[585]),
 ("İRAN FARS",[666]), ("İRAN HUZİSTAN",[711]), ("İRAN İSFAHAN",[837]),
 ("İRAN KURAN",[900]), ("İRAN KİRMAN",[909]), ("İRAN URMİYE",[936]),
 ("İRAN TEBRİZ",[1026]), ("İRAN TAHRAN",[1332]), ("İRAN KİRMANŞAH",[1278]),
 ("İRAN PAYAM",[1188]),
 ("S.ARABİSTAN",[549,585,594,648,900,1260,1440,1449,684,702,783,1098]),
 ("S.ARABİSTAN KURAN",[999,1512,567,855,882]), ("KUVEYT",[540,1134,1269,1341]),
 ("AMERİKANIN SESİ",[1548]), ("KATAR",[675]), ("UMMAN",[603,1242,576,639,738,1278]),
 ("BBC UMMAN",[702,1413]), ("ÜRDÜN",[612]), ("İSRAİL",[945]),
 ("B.ARAP EMİRLİK",[1476]), ("TWR",[1350,1377]),
 ("FARDA",[1395]), ("İRAN INTL",[864]),
]
GLYPHS = {
 'A':(0x7E,0x11,0x11,0x11,0x7E),'B':(0x7F,0x49,0x49,0x49,0x36),'C':(0x3E,0x41,0x41,0x41,0x22),
 'D':(0x7F,0x41,0x41,0x22,0x1C),'E':(0x7F,0x49,0x49,0x49,0x41),'F':(0x7F,0x09,0x09,0x09,0x01),
 'G':(0x3E,0x41,0x49,0x49,0x7A),'H':(0x7F,0x08,0x08,0x08,0x7F),'I':(0x00,0x41,0x7F,0x41,0x00),
 'J':(0x20,0x40,0x41,0x3F,0x01),'K':(0x7F,0x08,0x14,0x22,0x41),'L':(0x7F,0x40,0x40,0x40,0x40),
 'M':(0x7F,0x02,0x0C,0x02,0x7F),'N':(0x7F,0x04,0x08,0x10,0x7F),'O':(0x3E,0x41,0x41,0x41,0x3E),
 'P':(0x7F,0x09,0x09,0x09,0x06),'R':(0x7F,0x09,0x19,0x29,0x46),'S':(0x46,0x49,0x49,0x49,0x31),
 'T':(0x01,0x01,0x7F,0x01,0x01),'U':(0x3F,0x40,0x40,0x40,0x3F),'V':(0x1F,0x20,0x40,0x20,0x1F),
 'W':(0x3F,0x40,0x38,0x40,0x3F),'Y':(0x07,0x08,0x70,0x08,0x07),'Z':(0x61,0x51,0x49,0x45,0x43),
 '.':(0x00,0x60,0x60,0x00,0x00),
 'Ç':(0x1E,0x21,0xE1,0x21,0x12),'Ş':(0x22,0x25,0xE5,0x25,0x19),'İ':(0x00,0x84,0xFD,0x84,0x00),
 'Ö':(0x78,0x85,0x84,0x85,0x78),'Ü':(0x7C,0x81,0x80,0x81,0x7C),
}
ADDR, END, MAGIC = 64, 900, 0x5A
GLYPHS.update({
 '0':(0x3E,0x51,0x49,0x45,0x3E),'1':(0x00,0x42,0x7F,0x40,0x00),'2':(0x42,0x61,0x51,0x49,0x46),
 '3':(0x21,0x41,0x45,0x4B,0x31),'4':(0x18,0x14,0x12,0x7F,0x10),'5':(0x27,0x45,0x45,0x45,0x39),
 '6':(0x3C,0x4A,0x49,0x49,0x30),'7':(0x01,0x71,0x09,0x05,0x03),'8':(0x36,0x49,0x49,0x49,0x36),
 '9':(0x06,0x49,0x49,0x29,0x1E),'m':(0x7C,0x04,0x18,0x04,0x78),'+':(0x08,0x08,0x3E,0x08,0x08),
 'Q':(0x08,0x08,0x08,0x08,0x08),'X':(0x63,0x14,0x08,0x14,0x63)})
# Sira firmware'deki glyphOf() ile ayni olmali
used = list('0123456789m+ABCDEFGHIJKLMNOPQRSTUVWXYZ.ÇŞİÖÜ')
blob = [MAGIC, len(used)]
for c in used: blob += GLYPHS[c]
for name, freqs in STATIONS:
    assert len(name) <= 21 and name[0] != ' ' and all(f % 9 == 0 and f//9 < 256 for f in freqs), name
    blob.append(len(freqs)); blob += [f//9 for f in freqs]
    idx = [0 if c == ' ' else used.index('Q' if c == '-' else c)+1 for c in name]
    idx[-1] |= 0x80
    blob += idx
blob.append(0)
assert ADDR + len(blob) <= END, len(blob)
open(os.path.join(ROOT,'istasyon_yukleyici','stations_data.h'),'w').write(
  f"#pragma once\n#define LIST_ADDR {ADDR}\n#define LIST_SIZE {len(blob)}\n"
  "const uint8_t g_list[] PROGMEM = {" + ",".join(map(str,blob)) + "};\n")
byf = {}
for n,fs in STATIONS:
    for f in fs: byf.setdefault(f, []).append(n)
open(os.path.join(ROOT,'istasyon_listesi.txt'),'w',encoding='utf-8-sig').write(
  "ATS-20 ekranında görünen istasyon adları (kHz)\n"
  "Ad yalnız FREKANSA bakar; duyulan istasyonu tanımaz.\n"
  "10-16: TRT orta dalga yayın saati (Türkiye saati). Cihazda saat yok, ad her saatte görünür.\n"
  "Kaynak: BDXC DX Guides (orta dalga 18 Kasım 2026, uzun dalga 10 Ağustos 2026).\n\n"
  + "".join(f"{f:5d}  {' / '.join(byf[f])}\n" for f in sorted(byf)))
print(f"istasyon {len(STATIONS)}, frekans {len(byf)}, harf {len(used)}, EEPROM {len(blob)}/{END-ADDR} bayt, "
      f"ortak frekans {sum(1 for v in byf.values() if len(v)>1)}")
