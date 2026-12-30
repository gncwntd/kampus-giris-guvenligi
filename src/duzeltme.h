/* duzeltme.h - Hatali numara icin duzeltme onerisi */
#ifndef DUZELTME_H
#define DUZELTME_H

#include "denetim.h"
#include "tablo.h"

#define EN_FAZLA_ADAY 128          /* 7 hane x 10 rakam + 5 takas = 75 yeter */

/* Hatali bir numara icin duzeltme adayi */
typedef struct {
    char metin[9];                 /* onerilen numara                    */
    char aciklama[64];             /* hangi hata varsayildi              */
    int  giris;                    /* onerilen numaranin giris sayisi    */
} Aday;

/* Iki yaygin yazim hatasini dener:
 *   1) tek rakam yanlis yazilmis,   2) komsu iki rakam yer degistirmis.
 * Denetimden gecen adaylari, cok girisi olan once gelecek sekilde diziye
 * yazar ve aday sayisini dondurur. Dizi EN_FAZLA_ADAY elemanli olmalidir. */
int adaylariBul(const Ogrenci *ogr, const SayacTablosu *tablo, Aday *adaylar);

#endif
