import os
# Kaynak: EiBi B26 (eibispace.de/dx/eibi.txt, son guncelleme 20 Ara 2026). Saatler UTC.
TRT = """5945 1830-1930 D
5960 2300-2400 E
5980 1700-2200 TU
6000 0100-0300 TU
6050 1930-2030 E
6120 1830-2200 TU
6125 0400-0500 E
7240 0300-0400 UI
7245 1200-1230 BU
7255 1500-1600 A
7265 0200-0300 S
7280 0100-0300 S
7285 0400-0500 E
9410 1400-1500 R
9490 1600-1700 FS
9495 1730-1830 S
9595 1600-1730 AFG
9610 2130-2230 E
9625 2030-2130 F
9650 0400-0700 TU
9660 1730-1830 E
9840 0900-0930 GE
9865 1830-1930 F
11660 0500-0700 TU
11710 0800-0900 AZ
11815 1400-1700 TU
11955 1000-1100 A
11970 1230-1300 I
13635 1330-1430 E
13640 1430-1500 KZ
13655 1130-1200 UZ
13740 0930-1100 FS
15235 0600-0630 HA
15235 0630-0700 SWA
15270 1230-1330 D
15350 0700-1400 TU
15360 1100-1130 TT
15390 1300-1400 UR
17530 0500-0600 ML
17650 1500-1600 A
17715 1100-1200 F
17770 0900-0930 TK
17775 1200-1300 M
17780 0700-0800 SWA"""
OTHER = """CHN 6165 1600-1700
CHN 7255 1900-2000
CHN 9655 1900-2000
CHN 13710 1500-1700
IRN 9750 1650-1820
IRN 15240 0420-0550"""
LANG = {'TU':'TÜRKÇE','E':'İNGİLİZCE','D':'ALMANCA','F':'FRANSIZCA','A':'ARAPÇA','S':'İSPANYOLCA',
 'R':'RUSÇA','FS':'FARSÇA','UI':'UYGURCA','BU':'BULGARCA','AFG':'AFGANCA','GE':'GÜRCÜCE','AZ':'AZERİCE',
 'I':'İTALYANCA','KZ':'KAZAKÇA','UZ':'ÖZBEKÇE','HA':'HAUSACA','SWA':'SVAHİLİCE','TT':'TATARCA',
 'UR':'URDUCA','ML':'MALAYCA','TK':'TÜRKMENCE','M':'ÇİNCE'}
WHO = ['TRT ', 'ÇİN ', 'İRAN ']
UTC_OFFSET_MIN = 180
used = list('0123456789m+ABCDEFGHIJKLMNOPQRSTUVWXYZ.ÇŞİÖÜ')
def glyphs(s):
    return [0 if c == ' ' else used.index('Q' if c == '-' else c) + 1 for c in s]
def local10(hhmm):
    m = int(hhmm[:2]) * 60 + int(hhmm[2:]) + UTC_OFFSET_MIN
    assert m % 10 == 0
    return (m % 1440) // 10
keys = list(LANG)
rows = [(int(f), 0, 'TU' if False else l, t) for f, t, l in (x.split() for x in TRT.split('\n'))]
rows += [(int(f), {'CHN':1,'IRN':2}[c], 'TU', t) for c, f, t in (x.split() for x in OTHER.split('\n'))]
rows.sort(key=lambda r: (r[0], local10(r[3][:4])))
texts = WHO + ['SAAT '] + [LANG[k] for k in keys]
blob = []
for t in texts:
    g = glyphs(t); g[-1] |= 0x80; blob += g
def hm(x): return f"{x//6:02d}.{x%6*10:02d}"
entries, lines = [], []
for f, w, l, t in rows:
    a, b = local10(t[:4]), local10(t[5:])
    assert len(WHO[w] + LANG[l]) <= 21
    entries.append(f"{{{f},{(w << 5) | keys.index(l)},{a},{b}}}")
    lines.append(f"{f:5d}  {WHO[w] + LANG[l]:16s} {hm(a)}-{hm(b)}")
here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, '..', 'ATS_EX')
open(os.path.join(out, 'sw_data.h'), 'w').write(
 "#pragma once\n// sw.py uretir. Kaynak: EiBi B26, saatler Turkiye saati (10 dk birimi)\n"
 "struct SwEntry { uint16_t khz; uint8_t who, from, to; }; // who: dil(0-4) | yayinci(5-6)\n"
 f"#define SW_COUNT {len(entries)}\n#define SW_TEXT_SAAT {len(WHO)}\n#define SW_TEXT_LANG {len(WHO)+1}\n"
 "const SwEntry g_sw[] PROGMEM = {" + ",".join(entries) + "};\n"
 "const uint8_t g_swText[] PROGMEM = {" + ",".join(map(str, blob)) + "};\n")
open(os.path.join(here, '..', 'kisa_dalga_listesi.txt'), 'w', encoding='utf-8-sig').write(
 "ATS-20 kısa dalga listesi (kHz, Türkiye saati)\nKaynak: EiBi B26, 20 Aralık 2026. Geçerlilik: 25 Ekim 2026 - 28 Mart 2027.\n\n"
 + "\n".join(lines) + "\n")
print(len(entries), 'kayit', len({r[0] for r in rows}), 'frekans', len(entries)*5 + len(blob), 'bayt veri')
