/* istatistik.c - Giris kayitlarinin ozeti */
#include "istatistik.h"

#include <stdlib.h>
#include <string.h>

void istatistikHesapla(const GirisListesi *liste, Istatistik *ist)
{
    int i;
    memset(ist, 0, sizeof *ist);
    ist->toplam = liste->adet;
    for (i = 0; i < liste->adet; i++)
        switch (liste->kayit[i].durum) {
            case GECERLI:        ist->gecerli++; break;
            case YANLIS_DENETIM: ist->yanlis++;  break;
            case BOZUK_BICIM:    ist->bozuk++;   break;
        }
}

/* qsort olcutu: giris sayisi buyuk olan once, esitse kucuk numara */
static int hucreKarsilastir(const void *p, const void *q)
{
    const Hucre *a = p, *b = q;
    if (a->adet != b->adet)
        return b->adet - a->adet;
    return a->no - b->no;
}

Hucre *girisSirasi(const SayacTablosu *tablo)
{
    Hucre *dizi;
    unsigned i, n = 0;

    if (tablo->dolu == 0)
        return NULL;
    dizi = malloc(tablo->dolu * sizeof *dizi);
    if (dizi == NULL)
        return NULL;
    /* Tablo bozulmasin diye dolu hucreler kopyalanip kopya siralanir */
    for (i = 0; i < tablo->boyut; i++)
        if (tablo->hucre[i].adet > 0)
            dizi[n++] = tablo->hucre[i];
    qsort(dizi, n, sizeof *dizi, hucreKarsilastir);
    return dizi;
}
