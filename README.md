# Kampüs Giriş Güvenlik Sistemi

Algoritmalar ve Programlamaya Giriş dersi dönem projesi (Şube 2, Grup 29). Konu: ders kitabının Dosyalar bölümündeki 19.29 numaralı soru. Dil: C.

Program, kampüse girenlerin numaralarını `girisler.txt` dosyasından okur, denetim rakamını hesaplar ve geçersiz numaraları `gecersiz.txt` dosyasına yazar.

Numara biçimi `a1b1a2b2a3b3-x`. Kural: `(a1+b1 + |a2-b2| + a3*b3) % 10 == x`

## Çalıştırma

Komutları bu klasörde çalıştırın, `girisler.txt` burada durmalıdır.

**Windows:**

```
.\derle.bat
```

**Linux ve Mac:**

```
make
./kampus_giris
```

## Özellikler

1. Dosya denetimi (soru 19.29)
2. Numara inceleme ve düzeltme önerisi
3. Canlı turnike simülasyonu
4. İstatistikler
5. Güvenlik testi: 19.29 yöntemi ile Damm algoritmasının 1.000.000 numara üzerinde karşılaştırılması
6. HTML rapor
7. Rastgele test verisi üretme

## Modüller

| Modül | Görevi |
|---|---|
| `src/main.c` | Menü döngüsü |
| `src/islemler` | Menüdeki işlemler, sonuçların gösterilmesi |
| `src/denetim` | 19.29 kuralı, numaranın çözülmesi ve denetlenmesi |
| `src/liste` | Büyüyebilen kayıt dizisi, dosya okuma ve yazma |
| `src/tablo` | Giriş sayılarını tutan hash tablosu |
| `src/duzeltme` | Hatalı numara için aday üretme |
| `src/istatistik` | Sayım ve sıralama |
| `src/guvenlik` | Denetim yöntemlerinin sınanması, Damm algoritması |
| `src/rapor` | HTML rapor |
| `src/ekran` | Renk, çubuk grafik, klavye girişi |

`ek/soru_19_29.c` sorunun tek dosyalık sade çözümüdür. `girisler.txt` içindeki numaralar uydurmadır.
