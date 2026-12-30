/* islemler.h - Menudeki islemler
 * Hepsi ayni imzadadir, boylece menu tablosunda fonksiyon pointer'i olarak durur. */
#ifndef ISLEMLER_H
#define ISLEMLER_H

#include "liste.h"

/* girisler.txt dosyasini yukler, sorun varsa ekrana yazar ve 0 dondurur */
int girisleriYukle(GirisListesi *liste);

void dosyaDenetimi(GirisListesi *liste);
void tekNumaraIncele(GirisListesi *liste);
void turnikeSimulasyonu(GirisListesi *liste);
void istatistikGoster(GirisListesi *liste);
void guvenlikTesti(GirisListesi *liste);
void htmlRapor(GirisListesi *liste);
void testVerisiUret(GirisListesi *liste);

#endif
