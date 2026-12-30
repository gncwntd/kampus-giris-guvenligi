/* guvenlik.c - Denetim yontemlerinin guvenlik testi */
#include "guvenlik.h"
#include "denetim.h"

#define NUMARA_SAYISI 1000000      /* 000000 - 999999 arasi olasi numaralar */

int yontem1929(const int *r)
{
    int c1, c2, c3;
    return denetimHesapla(r, &c1, &c2, &c3);
}

/* Damm algoritmasi (H. Michael Damm, 2004).
 * Her adimda tablo[ara][rakam] degerine gecilir, son deger denetim rakamidir.
 * Tablo ozel secildigi icin tek rakam ve komsu takas hatalarini kacirmaz. */
int yontemDamm(const int *r)
{
    static const int tablo[10][10] = {
        {0,3,1,7,5,9,8,6,4,2}, {7,0,9,2,1,5,4,8,6,3},
        {4,2,0,6,8,7,1,3,5,9}, {1,7,5,0,9,8,3,4,2,6},
        {6,1,2,3,0,4,5,9,7,8}, {3,6,7,4,2,0,9,5,8,1},
        {5,8,6,9,7,2,0,1,3,4}, {8,9,4,5,3,6,2,0,1,7},
        {9,4,3,8,6,1,7,2,0,5}, {2,5,8,1,4,3,6,7,9,0}
    };
    int i, ara = 0;
    for (i = 0; i < 6; i++)
        ara = tablo[ara][r[i]];
    return ara;
}

static void yerDegistir(int *a, int *b)
{
    int gecici = *a;
    *a = *b;
    *b = gecici;
}

/* Hata turlerine gore denenen ve yakalanan hata sayilari */
typedef struct { long hata, yakalanan; } Sayac;

static double oran(Sayac s)
{
    return 100.0 * s.yakalanan / s.hata;
}

/* Bir haneyi diger 9 rakamla degistirip yakalananlari sayar */
static void tekRakamSina(DenetimYontemi yontem, int *r, int h, Sayac *s)
{
    int yeni, eski = r[h], dogru = yontem(r);
    for (yeni = 0; yeni <= 9; yeni++) {
        if (yeni == eski)
            continue;
        r[h] = yeni;
        s->hata++;
        s->yakalanan += (yontem(r) != dogru);
    }
    r[h] = eski;                             /* numarayi eski haline getir */
}

/* h ve h+1 hanelerinin yerini degistirip yakalanirsa sayar */
static void takasSina(DenetimYontemi yontem, int *r, int h, Sayac *s)
{
    int dogru = yontem(r);
    if (r[h] == r[h + 1])
        return;                              /* ayni rakam: hata olusmaz */
    yerDegistir(&r[h], &r[h + 1]);
    s->hata++;
    s->yakalanan += (yontem(r) != dogru);
    yerDegistir(&r[h], &r[h + 1]);           /* numarayi eski haline getir */
}

void yontemiSina(DenetimYontemi yontem, SinamaSonucu *sonuc)
{
    Sayac tek[6] = {{0, 0}}, takas[5] = {{0, 0}};
    Sayac tekToplam = {0, 0}, takasToplam = {0, 0};
    int r[6], no, kalan, h;

    for (no = 0; no < NUMARA_SAYISI; no++) {
        for (kalan = no, h = 5; h >= 0; h--, kalan /= 10)
            r[h] = kalan % 10;               /* sayiyi rakamlarina ayir */
        for (h = 0; h < 6; h++)
            tekRakamSina(yontem, r, h, &tek[h]);
        for (h = 0; h < 5; h++)
            takasSina(yontem, r, h, &takas[h]);
    }

    for (h = 0; h < 6; h++) {
        sonuc->tekRakam[h] = oran(tek[h]);
        tekToplam.hata += tek[h].hata;
        tekToplam.yakalanan += tek[h].yakalanan;
    }
    for (h = 0; h < 5; h++) {
        sonuc->takas[h] = oran(takas[h]);
        takasToplam.hata += takas[h].hata;
        takasToplam.yakalanan += takas[h].yakalanan;
    }
    sonuc->tekOrtalama = oran(tekToplam);
    sonuc->takasOrtalama = oran(takasToplam);
}
