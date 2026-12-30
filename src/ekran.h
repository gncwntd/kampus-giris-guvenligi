/* ekran.h - Konsol ekrani ve klavye yardimcilari */
#ifndef EKRAN_H
#define EKRAN_H

#define GRAFIK_GENISLIGI 40        /* cubuk grafiklerin en fazla uzunlugu */

/* Renk kodlari, ekran renk desteklemiyorsa bos metin olur */
extern const char *KIRMIZI, *YESIL, *SARI, *MAVI, *NORMAL;

void ekraniHazirla(void);                    /* renkleri acar             */
void bekle(int milisaniye);                  /* simulasyon icin duraklar  */
void baslikYaz(const char *baslik);
void hataYaz(const char *dosya, const char *mesaj);

/* Yatay cubuk grafigin tek satirini cizer */
void cubukCiz(const char *etiket, double deger, double enBuyuk, const char *renk);

/* Soruyu yazip klavyeden bir satir okur, girdi bittiyse 0 dondurur */
int klavyedenOku(const char *soru, char *hedef, int boyut);

#endif
