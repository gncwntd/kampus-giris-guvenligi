/* liste.h - Giris kayitlarinin listesi ve dosya islemleri */
#ifndef LISTE_H
#define LISTE_H

#include "denetim.h"
#include "tablo.h"

#define GIRIS_DOSYASI    "girisler.txt"
#define GECERSIZ_DOSYASI "gecersiz.txt"

/* Dosyadaki tum girisler: N onceden bilinmedigi icin buyuyebilen dizi */
typedef struct {
    Ogrenci *kayit;                /* dinamik dizinin baslangic adresi   */
    int adet;                      /* dizideki kayit sayisi              */
    int kapasite;                  /* ayrilmis yer sayisi                */
    SayacTablosu tablo;            /* gecerli numaralarin giris sayilari */
} GirisListesi;

/* Dosya okumanin sonucu */
typedef enum { OKUMA_TAMAM, DOSYA_ACILAMADI, BELLEK_YETERSIZ } OkumaSonucu;

/* girisler.txt dosyasini okur, her satiri denetler ve listeyi doldurur */
OkumaSonucu dosyayiOku(GirisListesi *liste);

/* Gecersizleri gecersiz.txt dosyasina yazar. Adedi, hata olursa -1 doner. */
int gecersizleriYaz(const GirisListesi *liste);

/* girisler.txt klasorde var mi? */
int girisDosyasiVarMi(void);

/* girisler.txt dosyasina adet kadar rastgele numara yazar, hatada 0 doner */
int rastgeleDosyaYaz(int adet);

/* Listenin bellegini geri verir */
void listeyiBosalt(GirisListesi *liste);

#endif
