/* guvenlik.h - Denetim yontemlerinin guvenlik testi */
#ifndef GUVENLIK_H
#define GUVENLIK_H

/* Denetim yontemi: 6 rakam alir, denetim rakamini dondurur.
 * Fonksiyon pointer'i sayesinde ayni test her yonteme uygulanir. */
typedef int (*DenetimYontemi)(const int *rakam);

/* Bir yontemin guvenlik testi sonucu (yuzde olarak) */
typedef struct {
    double tekRakam[6];            /* her hane icin yakalama orani       */
    double takas[5];               /* komsu iki hane yer degistirirse    */
    double tekOrtalama, takasOrtalama;
} SinamaSonucu;

int yontem1929(const int *r);      /* kitaptaki yontem                   */
int yontemDamm(const int *r);      /* Damm algoritmasi                   */

/* Yontemi 000000-999999 arasindaki butun numaralarda sinar */
void yontemiSina(DenetimYontemi yontem, SinamaSonucu *sonuc);

#endif
