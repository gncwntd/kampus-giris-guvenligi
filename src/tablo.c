/* tablo.c - Acik adreslemeli hash tablosu */
#include "tablo.h"

#include <stdlib.h>
#include <string.h>

/* Numaranin bulundugu ya da eklenecegi hucreyi dondurur (dogrusal arama).
 * Tablo en cok yari dolu oldugundan dongu mutlaka bos hucrede biter. */
static Hucre *hucreBul(const SayacTablosu *t, int no)
{
    unsigned h = (unsigned)no * 2654435761u; /* carpimsal hash (Knuth) */
    h ^= h >> 16;
    while (t->hucre[h & (t->boyut - 1)].adet != 0 &&
           t->hucre[h & (t->boyut - 1)].no != no)
        h++;
    return &t->hucre[h & (t->boyut - 1)];
}

int tabloKur(SayacTablosu *t, int enCokKayit)
{
    t->dolu = 0;
    t->boyut = 16;
    while (t->boyut < 2u * (unsigned)enCokKayit)
        t->boyut *= 2;                       /* doluluk en fazla %50 */
    t->hucre = calloc(t->boyut, sizeof *t->hucre);
    return t->hucre != NULL;
}

void tabloSay(SayacTablosu *t, int no)
{
    Hucre *h = hucreBul(t, no);
    if (h->adet++ == 0) {                    /* numara ilk kez goruldu */
        h->no = no;
        t->dolu++;
    }
}

int tabloGirisSayisi(const SayacTablosu *t, int no)
{
    return t->hucre == NULL ? 0 : hucreBul(t, no)->adet;
}

void tabloBosalt(SayacTablosu *t)
{
    free(t->hucre);
    memset(t, 0, sizeof *t);
}
