#include <stdio.h>
#include <stdlib.h>

#define MALZEME_SAYISI 8
#define SUYUN_OZEL_ISISI 4186.0

/* Bolum 2.0: Sabit malzeme dizileri (0: Aluminyum ... 7: Cam) */
const char *malzemeler[MALZEME_SAYISI] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};

const double ozelIsilar[MALZEME_SAYISI] = {
    900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
};

const double ozkutleler[MALZEME_SAYISI] = {
    2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
};

const double boycaUzamaKatsayilari[MALZEME_SAYISI] = {
    23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
};

const double isiIletkenlikleri[MALZEME_SAYISI] = {
    237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
};

/* Klavye tamponundaki fazla karakterleri temizler */
void tamponTemizle(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Ondalikli sayi okur; harf girilirse uyari verip tekrar ister */
double sayiOku(const char *mesaj)
{
    double deger;
    printf("%s", mesaj);
    while (scanf("%lf", &deger) != 1) {
        printf("Hatali giris! Lutfen sayisal bir deger girin: ");
        tamponTemizle();
    }
    tamponTemizle();
    return deger;
}

/* Negatif olamayan buyuklukleri ternary operatoru (?:) ile mutlak degere cevirir */
double negatifOlmayanSayiOku(const char *mesaj)
{
    double deger = sayiOku(mesaj);
    deger = (deger < 0.0) ? -deger : deger;
    return deger;
}

/* Menu secimi icin tam sayi okur */
int tamSayiOku(const char *mesaj)
{
    int secim;
    printf("%s", mesaj);
    while (scanf("%d", &secim) != 1) {
        printf("Hatali giris! Lutfen 0-9 arasinda bir tam sayi girin: ");
        tamponTemizle();
    }
    tamponTemizle();
    return secim;
}

/* Bolum 3.2: Isaretli degerlerle en buyuk ve en kucuk sonucu bulan ortak fonksiyon */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* Her deney sonunda en yuksek ve en dusuk malzemeyi yazdirir */
void sonucOzetYazdir(const char **adlar, const double *sonuclar, const char *birim)
{
    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(adlar + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(adlar + minIndis), *(sonuclar + minIndis), birim);
}

/* Ortak deney tutanagi basligini ekrana basar */
void tutanakBasligiYazdir(const char *muhendis, const char *sicil)
{
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", muhendis);
    printf("Sicil No : %s\n", sicil);
}

/* 1. Isi Miktari Deneyi: Q = m * c * dT */
int isiMiktariDeneyi(const char **adlar, const double *c, const double *m,
                     const double *dT, const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 1  : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);
        printf("%-12s : Q = %.2f J\n", *(adlar + i), *(sonuclar + i));
    }

    if (*dT < 0.0) {
        printf("Yorum: Cisim isi verdi.\n");
    } else if (*dT > 0.0) {
        printf("Yorum: Cisim isi aldi.\n");
    } else {
        printf("Yorum: Sicaklik degismedigi icin isi alisverisi olmadi.\n");
    }

    sonucOzetYazdir(adlar, sonuclar, "J");
    free(sonuclar);
    return 1;
}

/* 2. Sicaklik Degisimi Deneyi: dT = Q / (m * c) */
int sicaklikDegisimiDeneyi(const char **adlar, const double *c, const double *q,
                           const double *m, const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 2  : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *q, *m);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*q) / ((*m) * (*(c + i)));
        printf("%-12s : dT = %.2f C\n", *(adlar + i), *(sonuclar + i));
    }

    if (*q > 0.0) {
        printf("Yorum: Cisim isi aldigi icin sicakligi yukseldi.\n");
    } else if (*q < 0.0) {
        printf("Yorum: Cisim isi verdigi icin sicakligi dustu.\n");
    } else {
        printf("Yorum: Isi aktarilmadigi icin sicaklik degismedi.\n");
    }

    sonucOzetYazdir(adlar, sonuclar, "C");
    free(sonuclar);
    return 1;
}

/* 3. Kutle Olcum Deneyi: m = rho * V */
int kutleOlcumDeneyi(const char **adlar, const double *rho, const double *v,
                     const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 3  : Kutle Olcumu (V = %.2f m3)\n", *v);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * (*v);
        printf("%-12s : m = %.2f kg\n", *(adlar + i), *(sonuclar + i));
    }

    printf("Yorum: Esit hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");
    sonucOzetYazdir(adlar, sonuclar, "kg");
    free(sonuclar);
    return 1;
}

/* 4. Isi Sigasi Deneyi: once m = rho * V, sonra C = m * c */
int isiSigasiDeneyi(const char **adlar, const double *rho, const double *c,
                    const double *v, const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 4  : Isi Sigasi (V = %.2f m3)\n", *v);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * (*v);
        *(sonuclar + i) = kutle * (*(c + i));
        printf("%-12s : C = %.2f J/K (m = %.2f kg)\n",
               *(adlar + i), *(sonuclar + i), kutle);
    }

    printf("Yorum: Isi sigasi yuksek olan cismin sicakligini 1 K artirmak icin daha cok isi gerekir.\n");
    sonucOzetYazdir(adlar, sonuclar, "J/K");
    free(sonuclar);
    return 1;
}

/* 5. Boyca Uzama Deneyi: dL = L0 * alpha * dT (mm), L = L0 + dL (m) */
int boycaUzamaDeneyi(const char **adlar, const double *alpha, const double *l0,
                     const double *dT, const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 5  : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *l0, *dT);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double deltaLMetre = (*l0) * (*(alpha + i)) * (*dT);
        double deltaLMm = deltaLMetre * 1000.0;
        double sonBoy = (*l0) + deltaLMetre;

        *(sonuclar + i) = deltaLMm;
        printf("%-12s : dL = %.2f mm | L = %.6f m\n",
               *(adlar + i), *(sonuclar + i), sonBoy);
    }

    if (*dT > 0.0) {
        printf("Yorum: Sicaklik arttigi icin cubuklarda uzama gerceklesti.\n");
    } else if (*dT < 0.0) {
        printf("Yorum: Sicaklik azaldigi icin cubuklarda kisalma gerceklesti.\n");
    } else {
        printf("Yorum: Sicaklik degismedigi icin boy sabit kaldi.\n");
    }

    sonucOzetYazdir(adlar, sonuclar, "mm");
    free(sonuclar);
    return 1;
}

/* 6. Hacimce Genlesme Deneyi: dV = V0 * (3 * alpha) * dT (cm3) */
int hacimGenlesmeDeneyi(const char **adlar, const double *alpha, const double *v0,
                        const double *dT, const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 6  : Hacimce Genlesme (V0 = %.2f m3, dT = %.2f C)\n", *v0, *dT);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double hacimKatsayi = 3.0 * (*(alpha + i));
        *(sonuclar + i) = (*v0) * hacimKatsayi * (*dT) * 1000000.0;
        printf("%-12s : dV = %.2f cm3\n", *(adlar + i), *(sonuclar + i));
    }

    if (*dT > 0.0) {
        printf("Yorum: Sicaklik artisiyla cisimlerin hacmi genisledi.\n");
    } else if (*dT < 0.0) {
        printf("Yorum: Sicaklik dususuyle cisimlerin hacmi buzuldu.\n");
    } else {
        printf("Yorum: Sicaklik degismedigi icin hacim degismedi.\n");
    }

    sonucOzetYazdir(adlar, sonuclar, "cm3");
    free(sonuclar);
    return 1;
}

/* 7. Isi Iletimi Deneyi: P = k * A * (T1 - T2) / d */
int isiIletimiDeneyi(const char **adlar, const double *k, const double *alan,
                     const double *kalinlik, const double *t1, const double *t2,
                     const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 7  : Isi Iletimi (A = %.2f m2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)\n",
           *alan, *kalinlik, *t1, *t2);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * (*alan) * ((*t1) - (*t2))) / (*kalinlik);
        printf("%-12s : P = %.2f W\n", *(adlar + i), *(sonuclar + i));
    }

    if (*t1 > *t2) {
        printf("Yorum: Isi, sicak yuzeyden (T1) soguk yuzeye (T2) dogru iletilmektedir.\n");
    } else if (*t1 < *t2) {
        printf("Yorum: T2 daha sicak oldugu icin isi akisi ters yondedir.\n");
    } else {
        printf("Yorum: Sicaklik farki olmadigi icin net isi iletimi yoktur.\n");
    }

    sonucOzetYazdir(adlar, sonuclar, "W");
    free(sonuclar);
    return 1;
}

/* 8. Isitici Suresi Deneyi: t = (m * c * dT) / P */
int isiticiSuresiDeneyi(const char **adlar, const double *c, const double *m,
                        const double *dT, const double *guc,
                        const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 8  : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n",
           *m, *dT, *guc);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double sure = ((*m) * (*(c + i)) * (*dT)) / (*guc);
        int dakika = (int)(sure / 60.0);
        double saniye = sure - (dakika * 60.0);

        *(sonuclar + i) = sure;
        printf("%-12s : t = %.2f s (%d dk : %.2f sn)\n",
               *(adlar + i), *(sonuclar + i), dakika, saniye);
    }

    printf("Yorum: Ozgul isisi yuksek olan malzemelerin isinma suresi daha uzundur.\n");
    sonucOzetYazdir(adlar, sonuclar, "s");
    free(sonuclar);
    return 1;
}

/* 9. Isil Denge (Kalorimetre) Deneyi */
int isilDengeDeneyi(const char **adlar, const double *c, const double *m1,
                    const double *t1, const double *m2, const double *t2,
                    const char *muhendis, const char *sicil)
{
    int i;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBasligiYazdir(muhendis, sicil);
    printf("Deney 9  : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n",
           *m1, *t1, *m2, *t2);
    printf("------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double malzemeKapasite = (*m1) * (*(c + i));
        double suKapasite = (*m2) * SUYUN_OZEL_ISISI;

        *(sonuclar + i) = (malzemeKapasite * (*t1) + suKapasite * (*t2))
                          / (malzemeKapasite + suKapasite);
        printf("%-12s : T_son = %.2f C\n", *(adlar + i), *(sonuclar + i));
    }

    if (*t1 > *t2) {
        printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
    } else if (*t1 < *t2) {
        printf("Yorum: Malzeme isi aldi, su isi verdi.\n");
    } else {
        printf("Yorum: Isi alisverisi olmadi.\n");
    }

    sonucOzetYazdir(adlar, sonuclar, "C");
    free(sonuclar);
    return 1;
}

void menuYazdir(void)
{
    printf("\n========== LABORATUVAR DENEY MENUSU ==========\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis ve Oturum Ozeti\n");
    printf("==============================================\n");
}

int main(void)
{
    char muhendis[100];
    char sicil[40];
    int tamamlananDeney = 0;
    int secim;

    printf("========== MALZEME MUHENDISLIGI LABORATUVARI ==========\n");
    printf("Muhendisin adi soyadi     : ");
    scanf(" %99[^\n]", muhendis);
    tamponTemizle();

    printf("Laboratuvar sicil numarasi: ");
    scanf(" %39[^\n]", sicil);
    tamponTemizle();

    while (1) {
        double a, b, c, d;

        menuYazdir();
        secim = tamSayiOku("Seciminiz (0-9): ");

        if (secim == 0) {
            break;
        }
        if (secim < 1 || secim > 9) {
            printf("Uyari: Menu disi secim yaptiniz! Lutfen 0-9 arasinda girin.\n");
            continue;
        }

        switch (secim) {
        case 1:
            a = negatifOlmayanSayiOku("Cismin kutlesi m (kg): ");
            b = sayiOku("Sicaklik degisimi dT (C): ");
            tamamlananDeney += isiMiktariDeneyi(malzemeler, ozelIsilar, &a, &b,
                                                 muhendis, sicil);
            break;

        case 2:
            a = sayiOku("Cisme verilen isi Q (J): ");
            do {
                b = negatifOlmayanSayiOku("Cismin kutlesi m (kg): ");
                if (b == 0.0) {
                    printf("Uyari: Kutle sifir olamaz! Lutfen yeniden girin.\n");
                }
            } while (b == 0.0);
            tamamlananDeney += sicaklikDegisimiDeneyi(malzemeler, ozelIsilar,
                                                       &a, &b, muhendis, sicil);
            break;

        case 3:
            a = negatifOlmayanSayiOku("Numunenin hacmi V (m3): ");
            tamamlananDeney += kutleOlcumDeneyi(malzemeler, ozkutleler,
                                                &a, muhendis, sicil);
            break;

        case 4:
            a = negatifOlmayanSayiOku("Numunenin hacmi V (m3): ");
            tamamlananDeney += isiSigasiDeneyi(malzemeler, ozkutleler,
                                               ozelIsilar, &a, muhendis, sicil);
            break;

        case 5:
            a = negatifOlmayanSayiOku("Cubugun ilk boyu L0 (m): ");
            b = sayiOku("Sicaklik degisimi dT (C): ");
            tamamlananDeney += boycaUzamaDeneyi(malzemeler, boycaUzamaKatsayilari,
                                                 &a, &b, muhendis, sicil);
            break;

        case 6:
            a = negatifOlmayanSayiOku("Cismin ilk hacmi V0 (m3): ");
            b = sayiOku("Sicaklik degisimi dT (C): ");
            tamamlananDeney += hacimGenlesmeDeneyi(malzemeler, boycaUzamaKatsayilari,
                                                    &a, &b, muhendis, sicil);
            break;

        case 7:
            a = negatifOlmayanSayiOku("Levhanin alani A (m2): ");
            do {
                b = negatifOlmayanSayiOku("Levhanin kalinligi d (m): ");
                if (b == 0.0) {
                    printf("Uyari: Kalinlik sifir olamaz! Lutfen yeniden girin.\n");
                }
            } while (b == 0.0);
            c = sayiOku("Sicak taraf sicakligi T1 (C): ");
            d = sayiOku("Soguk taraf sicakligi T2 (C): ");
            tamamlananDeney += isiIletimiDeneyi(malzemeler, isiIletkenlikleri,
                                                &a, &b, &c, &d, muhendis, sicil);
            break;

        case 8:
            a = negatifOlmayanSayiOku("Cismin kutlesi m (kg): ");
            do {
                b = sayiOku("Istenen sicaklik artisi dT (C): ");
                if (b < 0.0) {
                    printf("Uyari: Isitici sogutma yapamaz! dT negatif olamaz.\n");
                }
            } while (b < 0.0);
            do {
                c = negatifOlmayanSayiOku("Isiticinin gucu P (W): ");
                if (c == 0.0) {
                    printf("Uyari: Guc sifir olamaz! Lutfen yeniden girin.\n");
                }
            } while (c == 0.0);
            tamamlananDeney += isiticiSuresiDeneyi(malzemeler, ozelIsilar,
                                                   &a, &b, &c, muhendis, sicil);
            break;

        case 9:
            a = negatifOlmayanSayiOku("Malzeme parcasinin kutlesi m1 (kg): ");
            b = sayiOku("Malzeme parcasinin sicakligi T1 (C): ");
            c = negatifOlmayanSayiOku("Suyun kutlesi m2 (kg): ");
            d = sayiOku("Suyun sicakligi T2 (C): ");
            while (a == 0.0 && c == 0.0) {
                printf("Uyari: m1 ve m2 birlikte sifir olamaz! Kutleleri yeniden girin.\n");
                a = negatifOlmayanSayiOku("Malzeme parcasinin kutlesi m1 (kg): ");
                c = negatifOlmayanSayiOku("Suyun kutlesi m2 (kg): ");
            }
            tamamlananDeney += isilDengeDeneyi(malzemeler, ozelIsilar,
                                               &a, &b, &c, &d, muhendis, sicil);
            break;
        }
    }

    printf("\n========== OTURUM OZETI ==========\n");
    printf("Muhendis : %s\n", muhendis);
    printf("Sicil No : %s\n", sicil);
    printf("Tamamlanan deney sayisi: %d\n", tamamlananDeney);
    printf("Program sonlandirildi.\n");

    return 0;
}
