# Arduino IDE gibi: ilk fonksiyondan once prototipleri ekler
import sys,re
src=open(sys.argv[1],encoding='utf-8',errors='replace').read()
# parametre icinde fonksiyon isaretcisi ( void (*f)() ) olabilir
params=r'(?:[^;{()]|\((?:[^;{()]|\([^;{()]*\))*\))*'
pat=re.compile(r'^((?:static\s+|inline\s+)*(?:void|bool|char\*?|long|int\d*_t|uint\d*_t|int|float)\s+\*?\s*\w+\s*\('+params+r'\))[ \t]*(?://[^\n]*)?\n\s*\{',re.M)
protos=[re.sub(r'\s*=\s*[^,)]+','',m.group(1))+';' for m in pat.finditer(src)]
# #if blogu icine dusmemek icin son #include satirindan sonraya koy
first=pat.search(src).start()   # ilk fonksiyondan onceki son include
inc=list(re.finditer(r'^#include[^\n]*\n',src[:first],re.M))[-1].end()
sys.stdout.write('#include <Arduino.h>\n'+src[:inc]+'\n'.join(protos)+'\n'+src[inc:])
