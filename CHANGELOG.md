# Sürüm notları

## v1.7 (27.12.2026)
- Türkçe tara: düğmeyi basılı tutunca Türkçe yayın frekansları gezilir, SNR eşiğini geçende durulur (scan.h).
- Yeni açılış ekranı (anten simgesi, TÜRKÇE yazısı).
- Büyük yazı tipi ' '..'Y' aralığına indirildi; kullanılan küçük harfler boş yuvalarda (yaklaşık 500 bayt kazanç).

## v1.6 (27.12.2026)
- Bant geçişinde sabit duraklar: UD 225, OD 891, KD 1840-28500 (17 durak), FM son frekans.
- Dalgaya girince adım kendiliğinden seçilir: UD 1 kHz, OD 9 kHz, KD 5 kHz, SSB 1 kHz. STEP ile değiştirilebilir.
- 5 ve 9 kHz adımda frekans kanal ızgarasına oturur.
- Dalga etiketi S ölçerin sağında: UD, OD, KD 49m, HAM 40m, CB. Ölçer çubuğu kısaldı.
- Bant seçerken istasyon adı yerine bant adı görünür.
- Sığması için derleyici boyut ayarları eklendi (tools/build.sh).

## Lisans notu (26.12.2026)
- Encoder kodunun silinmiş telif notu geri eklendi (Ben Buxton, GPL-3.0).
- Üçüncü taraf lisansları eklendi; derlenmiş yazılımın GPL-3.0 ile dağıtıldığı belirtildi. Yazılımın kendisi değişmedi.

## v1.5
- Alt satırdaki yazı ile kadran çizgisi arasına boşluk (çizgi 2 piksel yukarı).
- Üst satırda dalga etiketi: UD (153-420), OD (522-1610), CB (26965-27405), diğerleri KD.

## v1.4
- Radyo bırakılan frekansta ve AM modunda açılır (FM bandında FM).
- Ayarlar, düğme durduktan 2 saniye sonra kaydedilir (önce 10 saniye).

## v1.3
- Kısa dalgada Türkiye'nin Sesi (tüm diller) ile Çin ve İran'ın Türkçe yayınları: ad ve yayın saati.
- Yer açmak için çıkarıldı: otomatik istasyon arama, ekran kapatma zamanlayıcısı, FM stereo göstergesi.

## v1.2
- Uzun ve orta dalgada Türkçe istasyon adları; aynı frekanstakiler 3 saniyede bir döner.
- Frekans rakamları 22 pikselden 17 piksele küçültüldü.

## v1.1
- Yeni ana ekran: sürekli S ölçer ve alt satırda bant kadranı.
- Yer açmak için RDS çıkarıldı.

## v1.0
- linktoken ATS_EX v1.18m temel alındı.
- 10 hazır hafıza kanalı USB sürümünde.
- Pil göstergesi kapatıldı (standart cihazda ölçüm devresi yok).
