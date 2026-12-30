/* rapor.h - Sonuclarin HTML rapora yazilmasi */
#ifndef RAPOR_H
#define RAPOR_H

#include "liste.h"

#define RAPOR_DOSYASI "rapor.html"

/* rapor.html dosyasini olusturur, dosya acilamazsa 0 dondurur */
int htmlRaporYaz(const GirisListesi *liste);

#endif
