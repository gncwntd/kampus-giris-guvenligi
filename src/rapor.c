/* rapor.c - Sonuclarin HTML rapora yazilmasi
 * Turkce harfler HTML koduyla yazilir: &#305; noktasiz i, &#351; s-cedilla vb. */
#include "rapor.h"
#include "istatistik.h"

#include <stdio.h>
#include <time.h>

/* Dosyadan gelen metni HTML icinde guvenli bicimde yazar */
static void htmlMetinYaz(FILE *f, const char *metin)
{
    for (; *metin != '\0'; metin++) {        /* pointer ile karakter gez */
        if (*metin == '<')      fputs("&lt;", f);
        else if (*metin == '>') fputs("&gt;", f);
        else if (*metin == '&') fputs("&amp;", f);
        else                    fputc(*metin, f);
    }
}

/* Sayfa stili ve baslik */
static void ustBolumYaz(FILE *f)
{
    char tarih[32];
    time_t simdi = time(NULL);
    strftime(tarih, sizeof tarih, "%d.%m.%Y %H:%M", localtime(&simdi));

    fprintf(f,
        "<!DOCTYPE html>\n<html lang=\"tr\"><head><meta charset=\"utf-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width\">\n"
        "<title>Kamp&uuml;s Giri&#351; Raporu</title>\n<style>\n"
        "body{font-family:Segoe UI,Arial,sans-serif;background:#f3f5f8;color:#1c2733;margin:0}\n"
        "header{background:#12324f;color:#fff;padding:28px}\n"
        "h1{margin:0 0 6px;font-size:26px}h2{font-size:18px;margin:28px 0 12px}\n"
        "main,header div{max-width:860px;margin:auto}main{padding:24px 28px}\n"
        ".k{display:flex;gap:14px;flex-wrap:wrap}\n"
        ".k div{flex:1;min-width:130px;background:#fff;border-radius:8px;padding:16px}\n"
        ".k b{display:block;font-size:30px}\n"
        ".c{display:flex;height:26px;border-radius:6px;overflow:hidden}\n"
        "table{width:100%%;border-collapse:collapse;background:#fff}\n"
        "th,td{text-align:left;padding:9px 12px;border-bottom:1px solid #e3e8ee}\n"
        "td.n{font-family:Consolas,monospace}\n"
        "</style></head><body>\n");
    fprintf(f, "<header><div><h1>Kamp&uuml;s Giri&#351; G&uuml;venlik Raporu</h1>"
               "Olu&#351;turulma: %s</div></header>\n<main>\n", tarih);
}

/* Ozet kutulari ve dagilim cubugu */
static void ozetYaz(FILE *f, const Istatistik *s, unsigned farkliOgrenci)
{
    fprintf(f, "<div class=\"k\"><div><b>%d</b>Toplam giri&#351;</div>"
               "<div><b style=\"color:#1b7f4b\">%d</b>Ge&ccedil;erli</div>"
               "<div><b style=\"color:#c0392b\">%d</b>Ge&ccedil;ersiz</div>"
               "<div><b>%u</b>Farkl&#305; &ouml;&#287;renci</div></div>\n",
            s->toplam, s->gecerli, s->yanlis + s->bozuk, farkliOgrenci);

    fprintf(f, "<h2>Da&#287;&#305;l&#305;m</h2><div class=\"c\">"
               "<i style=\"flex:%d;background:#1b7f4b\"></i>"
               "<i style=\"flex:%d;background:#c0392b\"></i>"
               "<i style=\"flex:%d;background:#d99a1c\"></i></div>\n"
               "<p>Ye&#351;il: ge&ccedil;erli (%d) &middot; "
               "K&#305;rm&#305;z&#305;: yanl&#305;&#351; denetim rakam&#305; (%d) &middot; "
               "Sar&#305;: bozuk bi&ccedil;im (%d)</p>\n",
            s->gecerli, s->yanlis, s->bozuk, s->gecerli, s->yanlis, s->bozuk);
}

static void gecersizTablosuYaz(FILE *f, const GirisListesi *liste)
{
    int i;
    fprintf(f, "<h2>Ge&ccedil;ersiz numaralar</h2>\n<table><tr><th>S&#305;ra</th>"
               "<th>Numara</th><th>c1 + c2 + c3</th><th>Beklenen x</th>"
               "<th>Yaz&#305;lan x</th></tr>\n");
    for (i = 0; i < liste->adet; i++) {
        const Ogrenci *o = &liste->kayit[i];
        if (o->durum == GECERLI)
            continue;
        fprintf(f, "<tr><td>%d</td><td class=\"n\">", i + 1);
        htmlMetinYaz(f, o->metin);
        if (o->durum == YANLIS_DENETIM)
            fprintf(f, "</td><td>%d + %d + %d = %d</td><td>%d</td><td>%d</td></tr>\n",
                    o->c1, o->c2, o->c3, o->c1 + o->c2 + o->c3, o->beklenen, o->x);
        else
            fprintf(f, "</td><td colspan=\"3\">Bi&ccedil;im hatal&#305;</td></tr>\n");
    }
    fprintf(f, "</table>\n");
}

int htmlRaporYaz(const GirisListesi *liste)
{
    Istatistik s;
    FILE *f = fopen(RAPOR_DOSYASI, "w");
    if (f == NULL)
        return 0;
    istatistikHesapla(liste, &s);
    ustBolumYaz(f);
    ozetYaz(f, &s, liste->tablo.dolu);
    gecersizTablosuYaz(f, liste);
    fprintf(f, "</main></body></html>\n");
    fclose(f);
    return 1;
}
