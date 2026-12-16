#include <stdio.h>
#include <stdlib.h>

#define N 8
#define SU 4186

double sayiOku(const char *soru)
{
    double sayi;
    int durum, karakter;

    while (1) {
        printf("%s: ", soru);
        durum = scanf("%lf", &sayi);
        if (durum == EOF)
            exit(0);

        do {
            karakter = getchar();
        } while (karakter != '\n' && karakter != EOF);

        if (durum == 1)
            return sayi;

        printf("Geçerli bir sayı girin.\n");
    }
}

double olcuOku(const char *soru)
{
    double deger = sayiOku(soru);
    return deger < 0 ? -deger : deger;
}

double pozitifOku(const char *soru)
{
    double deger = olcuOku(soru);
    while (deger == 0) {
        puts("Bu değer sıfır olamaz. Tekrar girin.");
        deger = olcuOku(soru);
    }
    return deger;
}
void isiMiktari(double *c, double *m, double *dt, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = (*m) * *(c + i) * (*dt);
}

void sicaklikDegisimi(double *c, double *q, double *m, double *s)
{
    for (int i = 0; i < N; i++) {
        double ozgulIsi = *(c + i);
        *(s + i) = (*q) / ((*m) * ozgulIsi);
    }
}

void kutleOlc(double *ro, double *v, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *(ro + i) * (*v);
}

void isiSigasi(double *ro, double *c, double *v, double *s)
{
    for (int i = 0; i < N; i++) {
        double kutle = *(ro + i) * (*v);
        *(s + i) = kutle * *(c + i);
    }
}

void boycaUzama(double *alfa, double *boy, double *dt, double *s)
{
    for (int i = 0; i < N; i++) {
        double uzama = (*boy) * *(alfa + i) * (*dt);
        *(s + i) = uzama * 1000;
    }
}

void hacimGenlesme(double *alfa, double *v, double *dt, double *s)
{
    for (int i = 0; i < N; i++) {
        double katsayi = 3 * *(alfa + i);
        double degisim = (*v) * katsayi * (*dt);
        *(s + i) = degisim * 1000000;
    }
}

void isiIletimi(double *k, double *alan, double *d,
                double *t1, double *t2, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *(k + i) * (*alan) * (*t1 - *t2) / (*d);
}

void isiticiSuresi(double *c, double *m, double *dt,
                   double *guc, double *s)
{
    for (int i = 0; i < N; i++) {
        double isi = (*m) * *(c + i) * (*dt);
        *(s + i) = isi / (*guc);
    }
}

void isilDenge(double *c, double *m1, double *t1,
               double *m2, double *t2, double *s)
{
    double suKapasitesi = (*m2) * SU;
    for (int i = 0; i < N; i++) {
        double parcaKapasitesi = (*m1) * *(c + i);
        if (*t1 == *t2)
            *(s + i) = *t1;
        else
            *(s + i) = (parcaKapasitesi * (*t1) + suKapasitesi * (*t2))
                          / (parcaKapasitesi + suKapasitesi);
    }
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }
}

int menu(const char *deneyler[])
{
    puts("\n========== DENEY MENÜSÜ ==========");
    for (int i = 1; i <= 9; i++)
        printf("%d. %s Deneyi\n", i, *(deneyler + i));
    puts("0. Çıkış");
    while (1) {
        double secim = sayiOku("Seçiminiz");
        if (secim >= 0 && secim <= 9 && secim == (int)secim)
            return (int)secim;
        puts("Geçersiz seçim. 0 ile 9 arasında bir tam sayı girin.");
    }
}

void sonuclariYaz(const char *adlar[], double *s, int deney,
                  const char *simge, const char *birim, double *boy)
{
    int buyuk, kucuk;
    int bosluk[8] = {2, 6, 6, 6, 6, 5, 3, 8};
    enBuyukEnKucuk(s, N, &buyuk, &kucuk);
    puts("------------------------------------------------------");
    for (int i = 0; i < N; i++) {
        double sonuc = *(s + i);
        printf("%s", *(adlar + i));
        for (int j = 0; j < *(bosluk + i); j++)
            printf(" ");
        printf(": %s = %10.2f %s", simge, sonuc, birim);
        if (deney == 5)
            printf("   L = %.6f m", *boy + sonuc / 1000);
        if (deney == 8) {
            int dakika = sonuc / 60;
            double saniye = sonuc - dakika * 60;
            if (saniye >= 59.995) {
                dakika++;
                saniye = 0;
            }
            printf("   (%02d:%05.2f)", dakika, saniye);
        }
        puts("");
    }
    puts("------------------------------------------------------");
    printf("En yüksek  : %s (%.2f %s)\n", *(adlar + buyuk), *(s + buyuk), birim);
    printf("En düşük   : %s (%.2f %s)\n", *(adlar + kucuk), *(s + kucuk), birim);
}

void baslik(const char *ad, const char *sicil, int no, const char *deney)
{
    printf("\n================ DENEY TUTANAĞI ======================\n");
    printf("Mühendis   : %s\n", ad);
    printf("Sicil No   : %s\n", sicil);
    printf("Deney %d    : %s\n", no, deney);
}

int main(void)
{
    const char *malzemeler[8] = {"Alüminyum", "Bakır", "Demir", "Gümüş",
                                 "Altın", "Kurşun", "Titanyum", "Cam"};
    double c[8] = {900, 385, 450, 235, 129, 128, 523, 840};
    double ro[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double alfa[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double k[8] = {237, 401, 80, 429, 318, 35, 22, 1};
    const char *deneyler[] = {"Çıkış", "Isı Miktarı", "Sıcaklık Değişimi",
        "Kütle Ölçüm", "Isı Sığası", "Boyca Uzama", "Hacimce Genleşme",
        "Isı İletimi", "Isıtıcı Süresi", "Isıl Denge (Kalorimetre)"};
    const char *simge[] = {"", "Q", "ΔT", "m", "C", "ΔL", "ΔV", "P", "t", "T_son"};
    const char *birim[] = {"", "J", "°C", "kg", "J/K", "mm", "cm³", "W", "s", "°C"};
    char ad[100], sicil[100];
    int sayac = 0;
    puts("ISIL DENEY LABORATUVARI");
    printf("Mühendisin adı ve soyadı: ");
    if (scanf(" %99[^\n]", ad) != 1)
        return 0;
    printf("Laboratuvar sicil numarası: ");
    if (scanf(" %99s", sicil) != 1)
        return 0;

    while (1) {
        int secim = menu(deneyler);
        if (secim == 0)
            break;
        double *sonuclar = malloc(N * sizeof(double));
        if (sonuclar == NULL) {
            puts("Sonuçlar için bellek ayrılamadı.");
            continue;
        }

        double m, m2, dt, q, v, boy = 0, alan, d, t1, t2, guc;
        const char *yorum = "";
        const char *deneyAdi = *(deneyler + secim);
        switch (secim) {

        case 1:
            m = olcuOku("Kütle (kg)");
            dt = sayiOku("Sıcaklık değişimi (°C)");
            isiMiktari(c, &m, &dt, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("m = %.2f kg, ΔT = %.2f °C\n", m, dt);
            if (dt < 0) yorum = "cisim ısı verdi";
            else if (dt > 0) yorum = "cisim ısı aldı";
            else yorum = "ısı alışverişi olmadı";
            break;

        case 2:
            q = sayiOku("Verilen ısı (J)");
            m = pozitifOku("Kütle (kg)");
            sicaklikDegisimi(c, &q, &m, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("Q = %.2f J, m = %.2f kg\n", q, m);
            if (q < 0) yorum = "Cisim soğudu.";
            else if (q > 0) yorum = "Cisim ısındı.";
            else yorum = "Sıcaklık değişmedi.";
            break;

        case 3:
            v = olcuOku("Hacim (m³)");
            kutleOlc(ro, &v, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("V = %.2f m³\n", v);
            yorum = "Aynı hacimde yoğunluk arttıkça kütle artar.";
            break;

        case 4:
            v = olcuOku("Hacim (m³)");
            isiSigasi(ro, c, &v, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("V = %.2f m³\n", v);
            yorum = "C, sıcaklığı 1 K artırmak için gereken ısıyı gösterir.";
            break;

        case 5:
            boy = olcuOku("İlk boy (m)");
            dt = sayiOku("Sıcaklık değişimi (°C)");
            boycaUzama(alfa, &boy, &dt, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("L₀ = %.2f m, ΔT = %.2f °C\n", boy, dt);
            if (dt < 0) yorum = "Çubuklar kısaldı.";
            else if (dt > 0) yorum = "Çubuklar uzadı.";
            else yorum = "Boy değişmedi.";
            break;

        case 6:
            v = olcuOku("İlk hacim (m³)");
            dt = sayiOku("Sıcaklık değişimi (°C)");
            hacimGenlesme(alfa, &v, &dt, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("V₀ = %.2f m³, ΔT = %.2f °C\n", v, dt);
            if (dt < 0) yorum = "Hacim azaldı.";
            else if (dt > 0) yorum = "Hacim arttı.";
            else yorum = "Hacim değişmedi.";
            break;

        case 7:
            alan = olcuOku("Alan (m²)");
            d = pozitifOku("Kalınlık (m)");
            t1 = sayiOku("Sıcak taraf T1 (°C)");
            t2 = sayiOku("Soğuk taraf T2 (°C)");
            isiIletimi(k, &alan, &d, &t1, &t2, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("A = %.2f m², d = %.2f m, T1 = %.2f °C, T2 = %.2f °C\n", alan, d, t1, t2);
            if (t1 > t2) yorum = "Isı T1 tarafından T2 tarafına geçer.";
            else if (t1 < t2) yorum = "Isı T2 tarafından T1 tarafına geçer.";
            else yorum = "Isı akışı yok.";
            break;

        case 8:
            m = olcuOku("Kütle (kg)");
            do {
                dt = sayiOku("Sıcaklık artışı (°C)");
                if (dt < 0)
                    puts("Isıtıcı soğutma yapamaz. Tekrar girin.");
            } while (dt < 0);
            guc = pozitifOku("Isıtıcı gücü (W)");
            isiticiSuresi(c, &m, &dt, &guc, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("m = %.2f kg, ΔT = %.2f °C, P = %.2f W\n", m, dt, guc);
            yorum = "Kayıpsız ısıtma süresi (saniye ve dakika:saniye).";
            break;

        case 9:
            m = olcuOku("Parça kütlesi (kg)");
            t1 = sayiOku("Parça sıcaklığı (°C)");
            m2 = olcuOku("Su kütlesi (kg)");
            t2 = sayiOku("Su sıcaklığı (°C)");
            while (m == 0 && m2 == 0) {
                puts("İki kütle birlikte sıfır olamaz.");
                m = olcuOku("Parça kütlesi (kg)");
                m2 = olcuOku("Su kütlesi (kg)");
            }
            isilDenge(c, &m, &t1, &m2, &t2, sonuclar);
            baslik(ad, sicil, secim, deneyAdi);
            printf("m1 = %.2f kg, T1 = %.2f °C, m2 = %.2f kg, T2 = %.2f °C\n", m, t1, m2, t2);
            if (t1 > t2) yorum = "malzeme ısı verdi, su ısı aldı";
            else if (t1 < t2) yorum = "malzeme ısı aldı, su ısı verdi";
            else yorum = "ısı alışverişi olmadı";
            break;
        }

        if (secim == 8 && *(sonuclar) > 2000000000) {
            printf("Süre çok büyük. Daha küçük değerler girin.\n");
            free(sonuclar);
            continue;
        }

        sonuclariYaz(malzemeler, sonuclar, secim,
                     *(simge + secim), *(birim + secim), &boy);
        puts(yorum);
        free(sonuclar);
        sayac++;
    }
    printf("\nOTURUM ÖZETİ\nMühendis: %s\nTamamlanan deney sayısı: %d\n", ad, sayac);
    return 0;
}
