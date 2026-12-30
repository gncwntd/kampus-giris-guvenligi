# Kampüs Giriş Güvenlik Sistemi

Algoritmalara Giriş dersi dönem projesi (Şube 2, Grup 29). Konu: ders kitabının Dosyalar bölümündeki 19.29 numaralı soru. Dil: C.

Program, kampüse girenlerin numaralarını `girisler.txt` dosyasından okur, denetim rakamını hesaplar ve geçersiz numaraları `gecersiz.txt` dosyasına yazar.

Numara biçimi `a1b1a2b2a3b3-x`. Kural: `(a1+b1 + |a2-b2| + a3*b3) % 10 == x`

## Çalıştırma

```
gcc kampus_giris.c -o kampus_giris
./kampus_giris
```

Windows'ta `kampus_giris.c` dosyasını Dev-C++ veya Code::Blocks ile açıp derleyebilirsiniz. `girisler.txt` programla aynı klasörde olmalıdır.

## Özellikler

1. Dosya denetimi (soru 19.29)
2. Numara inceleme ve düzeltme önerisi
3. Canlı turnike simülasyonu
4. İstatistikler
5. Güvenlik testi: 19.29 yöntemi ile Damm algoritmasının 1.000.000 numara üzerinde karşılaştırılması
6. HTML rapor
7. Rastgele test verisi üretme

## Dosyalar

| Dosya | İçerik |
|---|---|
| `kampus_giris.c` | Ana program |
| `soru_19_29.c` | Sorunun sade çözümü |
| `girisler.txt` | Örnek giriş verisi (numaralar uydurmadır) |
