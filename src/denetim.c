/* denetim.c - Ogrenci numarasinin denetlenmesi (soru 19.29) */
#include "denetim.h"

#include <stdlib.h>
#include <string.h>

int denetimHesapla(const int *r, int *c1, int *c2, int *c3)
{
    *c1 = r[0] + r[1];             /* a1 + b1   */
    *c2 = abs(r[2] - r[3]);        /* |a2 - b2| */
    *c3 = r[4] * r[5];             /* a3 * b3   */
    return (*c1 + *c2 + *c3) % 10;
}

/* Metin tam olarak "dddddd-d" biciminde mi? (d: rakam) */
static int bicimDogruMu(const char *metin)
{
    int i;
    if (strlen(metin) != 8 || metin[6] != '-')
        return 0;
    for (i = 0; i < 8; i++)
        if (i != 6 && (metin[i] < '0' || metin[i] > '9'))
            return 0;
    return 1;
}

void numaraDenetle(const char *metin, Ogrenci *ogr)
{
    int i;

    memset(ogr, 0, sizeof *ogr);
    strncpy(ogr->metin, metin, SATIR_UZUNLUGU - 1);

    if (!bicimDogruMu(metin)) {
        ogr->durum = BOZUK_BICIM;
        return;
    }
    for (i = 0; i < 6; i++)
        ogr->rakam[i] = metin[i] - '0';      /* karakteri sayiya cevir */
    ogr->x = metin[7] - '0';

    ogr->beklenen = denetimHesapla(ogr->rakam, &ogr->c1, &ogr->c2, &ogr->c3);
    ogr->durum = (ogr->beklenen == ogr->x) ? GECERLI : YANLIS_DENETIM;
}
