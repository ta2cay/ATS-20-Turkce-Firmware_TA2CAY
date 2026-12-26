# Üçüncü taraf lisansları / Third-party licences

`firmware/` altındaki `.hex` dosyaları aşağıdaki parçaları birlikte içerir.

## Derlenmiş yazılımın lisansı: GPL-3.0

Encoder kodu (`ATS_EX/Rotary.cpp`, `ATS_EX/Rotary.h`) GPL-3.0 lisanslıdır ve yazılımın içine derlenir. Bu nedenle **derlenmiş yazılım (`.hex`) GPL-3.0 koşullarıyla dağıtılır** ([metin](LICENSES/GPL-3.0.txt)). Tam kaynak kodu ve derleme betiği (`tools/build.sh`) bu depodadır. Goshante, linktoken ve TA2CAY kodu ayrıca MIT lisansıyla kullanılabilir ([LICENCE](LICENCE)).

*The compiled firmware is distributed under GPL-3.0 because it includes the GPL-3.0 rotary encoder code. The MIT notice still applies to the MIT-licensed parts.*

| Parça | Telif | Lisans |
|---|---|---|
| [Rotary encoder](https://github.com/brianlow/Rotary) (değiştirilmiş) | 2011 Ben Buxton | GPL-3.0 |
| [ATS_EX](https://github.com/goshante/ats20_ats_ex), 14x24 rakam fontu | 2024 Goshante; [linktoken](https://github.com/linktoken/ats20_ats_ex) katkıları | MIT ([LICENCE](LICENCE)) |
| [PU2CLR SI4735](https://github.com/pu2clr/SI4735) 2.1.8 | 2019 Ricardo Lima Caratti | MIT |
| [Tiny4kOLED](https://github.com/datacute/Tiny4kOLED) 2.3.0 | 2017 Stephen Denne | MIT |
| [Arduino AVR core](https://github.com/arduino/ArduinoCore-avr) 1.8.8 (Wire, EEPROM dahil) | Arduino ve katkıcıları | LGPL-2.1-or-later ([metin](LICENSES/LGPL-2.1.txt)) |
| avr-libc | avr-libc katkıcıları | BSD-3-Clause |
| `font8x16_lite.h`, [Pixel Operator Bold](https://www.dafont.com/pixel-operator.font) yazı tipinden türetildi | Jayvee Enaguas | CC0 1.0 |

`SimpleButton.cpp/.h` upstream ATS_EX ile geldi; dosyalarda ayrı bir telif veya lisans notu yok.

## SSB yaması (`ATS_EX/patch_ssb_compressed.h`)

Si4732'ye çalışma anında yüklenen bu veri Silicon Labs kaynaklıdır. **Bu depodaki MIT veya GPL lisanslarının kapsamında değildir** ve açık bir yeniden dağıtım izni bilinmiyor. PU2CLR de yamaların kendi kütüphanesinin parçası olmadığını belirtir. Upstream projeden olduğu gibi alınmıştır; yalnızca hobi ve amatör kullanım içindir, ticari kullanmayın. Hak sahibi isterse kaldırılır.

*The SSB patch is Silicon Labs material, not covered by the licences above. No explicit redistribution permission is known. Hobby use only; it will be removed on the rights holder's request.*

## İstasyon verisi

[EiBi](http://www.eibispace.de/) yayın çizelgesi ve [BDXC](https://www.bdxc.org.uk/) listesinden seçilen frekans ve istasyon adları.

## MIT: PU2CLR SI4735

```
MIT License

Copyright (c) 2019 Ricardo Lima Caratti

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## MIT: Tiny4kOLED

```
MIT License

Copyright (c) 2017 Stephen Denne

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## BSD-3-Clause: avr-libc

Telif sahiplerinin tam listesi avr-libc dağıtımındaki `LICENSE` dosyasındadır.

```
Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
this list of conditions and the following disclaimer in the documentation and
/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote products derived from this software without
specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
POSSIBILITY OF SUCH DAMAGE.
```
