/* denetim.h - Ogrenci numarasinin denetlenmesi (soru 19.29) */
#ifndef DENETIM_H
#define DENETIM_H

#define SATIR_UZUNLUGU 64          /* bir satirdan saklanan en fazla karakter */

/* Bir kaydin denetim sonucunda alabilecegi durumlar */
typedef enum { GECERLI, YANLIS_DENETIM, BOZUK_BICIM } Durum;

/* Tek bir ogrenci girisi */
typedef struct {
    char  metin[SATIR_UZUNLUGU];   /* dosyadan okunan satir              */
    int   rakam[6];                /* a1, b1, a2, b2, a3, b3             */
    int   x;                       /* numarada yazan denetim rakami      */
    int   c1, c2, c3;              /* ara sonuclar                       */
    int   beklenen;                /* olmasi gereken denetim rakami      */
    Durum durum;                   /* denetimin sonucu                   */
} Ogrenci;

/* Alti rakamdan denetim rakamini hesaplar, ara sonuclari pointer ile verir */
int denetimHesapla(const int *r, int *c1, int *c2, int *c3);

/* Metni cozer, denetler ve sonucu ogr ile gosterilen yapiya yazar */
void numaraDenetle(const char *metin, Ogrenci *ogr);

#endif
