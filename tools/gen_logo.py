import math, sys
SS = 8
def raster(w, h, inside):
    out = [[0]*w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            n = sum(inside(x+(i+.5)/SS, y+(j+.5)/SS) for i in range(SS) for j in range(SS))
            out[y][x] = 1 if n >= SS*SS*0.45 else 0
    return out

def flag(w, h):
    # 2893 sayili kanundaki oranlar; G = bayrak eni (amblem yuksekligi G/2)
    G = 2*h
    off = 0.25*G
    cy = h/2
    ox, ix = 0.5*G - off, 0.5625*G - off
    sr = 0.125*G
    sx = (0.3625 + 1/3)*G - off + sr
    pts = []
    for k in range(10):
        a = math.pi + k*math.pi/5           # ilk kose hilale bakar
        r = sr*1.08 if k % 2 == 0 else sr*0.45
        pts.append((sx + r*math.cos(a), cy + r*math.sin(a)))
    def inpoly(px, py):
        c = False
        for i in range(10):
            x1, y1 = pts[i]; x2, y2 = pts[(i+1) % 10]
            if (y1 > py) != (y2 > py) and px < x1 + (py-y1)*(x2-x1)/(y2-y1):
                c = not c
        return c
    def f(px, py):
        cres = (px-ox)**2 + (py-cy)**2 <= (0.25*G)**2 and (px-ix)**2 + (py-cy)**2 > (0.2*G)**2
        return cres or inpoly(px, py)
    return raster(w, h, f)

def antenna(w, h):
    cx, ty = w/2, 7.0
    def seg(px, py, x1, y1, x2, y2, t):
        dx, dy = x2-x1, y2-y1
        u = max(0, min(1, ((px-x1)*dx + (py-y1)*dy)/(dx*dx+dy*dy)))
        return math.hypot(px-x1-u*dx, py-y1-u*dy) <= t
    def f(px, py):
        d = math.hypot(px-cx, py-ty)
        ang = abs(math.degrees(math.atan2(py-ty, abs(px-cx))))
        if ang <= 46 and any(abs(d-r) <= 0.75 for r in (6.0, 10.5, 15.0)):
            return True
        if d <= 2.4:
            return True
        return (seg(px, py, cx, ty, cx-6, h-0.5, .8) or seg(px, py, cx, ty, cx+6, h-0.5, .8)
                or seg(px, py, cx-2.6, 15.5, cx+2.6, 15.5, .6) or seg(px, py, cx-4.4, 20, cx+4.4, 20, .6))
    return raster(w, h, f)

def emit(name, img):
    h, w = len(img), len(img[0])
    by = [sum(img[p*8+b][x] << b for b in range(8)) for p in range(h//8) for x in range(w)]
    return f"const uint8_t {name}[{len(by)}] PROGMEM = {{" + ",".join(f"0x{v:02X}" for v in by) + "};\n"

fl, an = flag(34, 24), antenna(34, 24)
for img in (fl, an):
    print("\n".join("".join("#" if v else "." for v in r) for r in img), file=sys.stderr)
print("#pragma once\n// Uretim: tools/gen_logo.py (sutun bayti, ust bit = LSB)\n#define LOGO_W 34\n#define LOGO_PAGES 3")
print("#if SPLASH_VARIANT == 1\n" + emit("g_logo", fl) + "#else\n" + emit("g_logo", an) + "#endif")
