#!/bin/bash
# kullanim: build.sh <sketch_dizini> <cikti_dizini>
set -e
SK="$1"; OUT="$2"; R="${R:-libs}"; CORE=$R/ArduinoCore-avr
rm -rf "$OUT"; mkdir -p "$OUT/obj"
INC="-I$CORE/cores/arduino -I$CORE/variants/eightanaloginputs -I$CORE/libraries/Wire/src -I$CORE/libraries/Wire/src/utility -I$CORE/libraries/EEPROM/src -I$R/pu2clr_SI4735/src -I$R/Tiny4kOLED/src -I$R/TinyOLED-Fonts/src -I$SK"
# Yazilim 30720 bayta ancak bu ayarlarla sigiyor
SIZE_FLAGS="-fno-move-loop-invariants -mstrict-X -fno-tree-dominator-opts -fno-reorder-blocks -frename-registers --param max-inline-insns-auto=10 -fno-tree-fre -fno-forward-propagate -maccumulate-args -fno-tree-copy-prop -fipa-pta -fno-early-inlining"
EXTRA="${EXTRA:-}"; COMMON="-c $EXTRA -g -Os -w -mcall-prologues -fno-jump-tables -fira-algorithm=priority -fno-tree-scev-cprop -fno-unwind-tables -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -flto -mmcu=atmega328p $SIZE_FLAGS -DF_CPU=16000000L -DARDUINO=10819 -DARDUINO_AVR_NANO -DARDUINO_ARCH_AVR"
CXX="avr-g++ $COMMON -std=gnu++11 -fpermissive -fno-exceptions -fno-threadsafe-statics $INC"
CC="avr-gcc $COMMON -std=gnu11 -fno-fat-lto-objects $INC"
n=0
mkdir -p "$OUT/core"
for f in $CORE/cores/arduino/*.c; do n=$((n+1)); $CC "$f" -o "$OUT/core/$n.o"; done
for f in $CORE/libraries/Wire/src/utility/*.c; do n=$((n+1)); $CC "$f" -o "$OUT/obj/$n.o"; done
for f in $(ls $CORE/cores/arduino/*.cpp | grep -v /main.cpp); do n=$((n+1)); $CXX "$f" -o "$OUT/core/$n.o"; done
for f in $CORE/libraries/Wire/src/*.cpp $R/pu2clr_SI4735/src/*.cpp $R/Tiny4kOLED/src/*.cpp $SK/*.cpp; do [ -e "$f" ] || continue; n=$((n+1)); $CXX "$f" -o "$OUT/obj/$n.o"; done
for f in $CORE/cores/arduino/*.S; do n=$((n+1)); avr-gcc -c -x assembler-with-cpp -mmcu=atmega328p -DF_CPU=16000000L $INC "$f" -o "$OUT/core/$n.o"; done
avr-gcc-ar rcs "$OUT/core.a" $OUT/core/*.o
for f in $SK/*.ino; do [ -e "$f" ] || continue; n=$((n+1)); python3 -I "$(dirname "$0")/ino2cpp.py" "$f" > "$OUT/sketch.cpp"; $CXX "$OUT/sketch.cpp" -o "$OUT/obj/$n.o"; done
avr-gcc -w -Os -g -mcall-prologues -fno-jump-tables -fira-algorithm=priority -fno-tree-scev-cprop -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fno-threadsafe-statics -Wl,--relax -Wl,-O1 -flto -fno-fat-lto-objects $SIZE_FLAGS -fuse-linker-plugin -Wl,--gc-sections -mmcu=atmega328p -o "$OUT/fw.elf" $OUT/obj/*.o $OUT/core.a -lm
avr-objcopy -O ihex -R .eeprom "$OUT/fw.elf" "$OUT/fw.hex"
avr-size "$OUT/fw.elf" | awk 'NR==2{printf "flash %d/30720 (bos %d)  ram %d/2048\n",$1+$2,30720-$1-$2,$2+$3}'
