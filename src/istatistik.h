/* istatistik.h - Giris kayitlarinin ozeti */
#ifndef ISTATISTIK_H
#define ISTATISTIK_H

#include "liste.h"

typedef struct {
    int toplam, gecerli, yanlis, bozuk;
} Istatistik;

void istatistikHesapla(const GirisListesi *liste, Istatistik *ist);

/* Butun numaralari giris sayisina gore siralanmis yeni bir dizide dondurur.
 * Eleman sayisi tablo->dolu kadardir. Diziyi cagiran free etmelidir. */
Hucre *girisSirasi(const SayacTablosu *tablo);

#endif
