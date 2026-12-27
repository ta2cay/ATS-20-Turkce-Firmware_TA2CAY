# Buyuk yazi tipini ' '..'Y' araligina indirir: kullanilan kucuk harfler bos noktalama yuvalarina tasinir
import re, pathlib
# Girdi: kirpilmamis ' '..'z' yazi tipi (git gecmisindeki font8x16_lite.h)
p = pathlib.Path(__file__).resolve().parent.parent / 'ATS_EX' / 'font8x16_lite.h'; t = p.read_bytes().decode().replace('\r\n', '\n')
glyph = [[int(x, 16) for x in re.findall(r'0x([0-9A-Fa-f]{2})', l)] for l in t.split('\n') if l.strip().startswith('0x')]
assert len(glyph) == ord('z') - 31 and all(len(g) == 16 for g in glyph), len(glyph)
g = {chr(32 + i): v for i, v in enumerate(glyph)}
LOWER = "acefijkmnqruvyz"                 # q = U-umlaut, j = C-cedilla
SLOTS = "!\"#$&'()*,;<=>?@"
moved = dict(zip(LOWER, SLOTS))
table = [g[chr(c)] for c in range(32, ord('Y') + 1)]
for letter, slot in moved.items():
    table[ord(slot) - 32] = g[letter]
esc = lambda c: '\\' + c if c in '"\'\\' else c
lower = "".join(esc(moved.get(chr(c), ' ')) for c in range(ord('a'), ord('z') + 1))
p.write_text(
    "#pragma once\n"
    "// PixelOperatorBold 8x16, ' '..'Y'. Bellek icin kucuk harf blogu yok: kullanilan\n"
    "// harfler bos noktalama yuvalarinda durur, oledPrint g_lower ile cevirir.\n"
    "// 'q' = U-umlaut, 'j' = C-cedilla. Uretim: tools/gen_font.py\n"
    "#include <Tiny4kOLED.h>\n"
    f"const char g_lower[] PROGMEM = \"{lower}\";\n"
    "const uint8_t g_font8x16lite[] PROGMEM = {\n"
    + "".join("    " + "".join(f"0x{b:02X}," for b in v) + "\n" for v in table) +
    "};\n"
    "const DCfont g_font8x16liteInfo = { (uint8_t*)g_font8x16lite, 8, 2, 32, 'Y' };\n"
    "#define FONT8X16LITE (&g_font8x16liteInfo)\n")
