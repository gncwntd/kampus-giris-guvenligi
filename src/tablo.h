/* tablo.h - Giris sayilarini tutan hash tablosu */
#ifndef TABLO_H
#define TABLO_H

/* Tablonun bir hucresi: numara ve kac kez giris yaptigi */
typedef struct {
    int no;                        /* 6 basamakli numara                 */
    int adet;                      /* giris sayisi, 0 ise hucre bostur   */
} Hucre;

/* Acik adreslemeli hash tablosu: bir numaranin giris sayisi,
 * tum listeyi taramadan ortalama O(1) surede bulunur. */
typedef struct {
    Hucre *hucre;
    unsigned boyut;                /* her zaman 2'nin kuvveti            */
    unsigned dolu;                 /* farkli numara sayisi               */
} SayacTablosu;

/* En fazla enCokKayit numara alacak bos tablo kurar. Bellek yoksa 0 doner. */
int  tabloKur(SayacTablosu *t, int enCokKayit);

/* Numaranin giris sayisini bir artirir */
void tabloSay(SayacTablosu *t, int no);

/* Numaranin kac kez giris yaptigini dondurur */
int  tabloGirisSayisi(const SayacTablosu *t, int no);

/* Tablonun bellegini geri verir */
void tabloBosalt(SayacTablosu *t);

#endif
