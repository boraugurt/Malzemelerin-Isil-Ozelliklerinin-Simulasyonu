#include <stdio.h>
#include <stdlib.h>

void menu(void);
int girisKontrol(int okunan, int beklenen);
int isiMiktari(const char **malzemeler, const double *ozgulisi,const double *m, const double *deltaT);
int sicaklikdegis(const char **malzemeler, const double *ozgulisi,const double *m, const double *Q);
int kutleolcum(const char **malzemeler, const double *ozkutle, const double *V);
int isisigasi(const char **malzemeler, const double *ozkutle, const double *V,const double *ozgulisi);
int boycauzamadeneyi(const char **malzemeler,const double *boycauzama,const double *L0, const double *deltaT);
int hacimcegenlesme(const char **malzemeler,const double *boycauzama,const double *V0, const double *deltaT);
int isiiletimi(const char **malzemeler,const double *isiiletken,const double *A,const double *d, const double *T1,const double *T2);
int isiticisuresi(const char **malzemeler,const double *ozgulisi,const double *m,const double *deltaT, const double *P);
int isildenge(const char **malzemeler,const double *ozgulisi,const double *m1,const double *T1,const double *m2,const double *T2);

void enBuyukEnKucuk(const double *sonuclar, int n, int *enbuyuk, int *enkucuk);
#define malzemesayi 8
#define suozgulisi 4186.0
int main(void)
{

    const char *malzemeler[malzemesayi]={"Aluminyum", "Bakir", "Demir", "Gumus","Altin", "Kursun", "Titanyum", "Cam"};
    double ozgulisi[malzemesayi]={900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[malzemesayi]={2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double boycauzama[malzemesayi]={23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double isiiletken[malzemesayi]={237, 401, 80, 429, 318, 35, 22, 1.0};
    char ad[100],sicilno[30];
    printf("Muhendisin adi ve soyadini gir: ");
    if(fgets(ad,sizeof(ad),stdin) == NULL) return 0;
    printf("Laboratuvar sicil numarasi: ");
    if(fgets(sicilno,sizeof(sicilno),stdin) == NULL) return 0;
    int deneysayi=0;
    while(1){
        menu();
        int secim;
        int kontrol = scanf("%d",&secim);

        if(kontrol == EOF)
            break;

        if(girisKontrol(kontrol, 1) == 0){
            printf("Lutfen sadece 0-9 arasinda bir sayi giriniz!\n");
            continue;
        }
        if(secim==0){
            printf("Deney Sayisi=>%d",deneysayi);
            break;
        }
        switch(secim){

            case 1:{
                double m,deltaT;
                printf("Sirasiyla deneyi yaptiginiz malzemenin kutlesini(kg cinsinden) ve sicaklik degisimini(Santigrat derece cinsinden) aralarinda bosluk olacak sekilde giriniz: ");
                while(1){
                    kontrol = scanf("%lf %lf",&m,&deltaT);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 2) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                m = (m < 0) ? -m : m;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 1  : Isi Miktari (m = %.2f kg, deltaT = %.2f C)\n", m, deltaT);
                if (isiMiktari(malzemeler, ozgulisi, &m, &deltaT) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 2:{
                double m,Q;
                printf("Sirasiyla deneyi yaptiginiz malzemenin kutlesini(kg cinsinden) ve isini(Joule cinsinden) aralarinda bosluk olacak sekilde giriniz: ");
                while(1){
                    kontrol = scanf("%lf %lf",&m,&Q);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 2) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                while(m==0){
                    printf("Kutle 0 olamaz lutfen tekrar girin: ");
                    while(1){
                        kontrol = scanf("%lf",&m);
                        if(kontrol == EOF)
                            return 0;
                        if(girisKontrol(kontrol, 1) == 1) break;
                        printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                    }
                }
                m = (m < 0) ? -m : m;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 2  : Sicaklik Degisimi (m = %.2f kg, Q = %.2f J)\n", m, Q);
                if (sicaklikdegis(malzemeler, ozgulisi, &m, &Q) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 3:{
                double V;
                printf("Deneyi yapmak istediginiz malzemenin metrekup cinsinden hacmini girin: ");
                while(1){
                    kontrol = scanf("%lf",&V);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 1) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                V = (V < 0) ? -V : V;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 3  : Kutle Olcumu (V = %.2f m^3)\n",V);
                if (kutleolcum(malzemeler, ozkutle,&V) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 4:{
                double V;
                printf("Deneyi yapmak istediginiz malzemenin metrekup cinsinden hacmini girin: ");
                while(1){
                    kontrol = scanf("%lf",&V);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 1) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                V = (V < 0) ? -V : V;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 4  : Isi Sigasi Olcumu (V = %.2f m^3)\n",V);
                if (isisigasi(malzemeler,ozkutle,&V,ozgulisi) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 5:{
                double L0,deltaT;
                printf("Deneyini yaptiginiz cubugun ilk boyunu (metre cinsinden) ve sicaklik degisimini(Santigrat derece cinsinden) aralarinda bosluk olacak sekilde girin:");
                while(1){
                    kontrol = scanf("%lf %lf",&L0,&deltaT);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 2) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }

                L0 = (L0 < 0) ? -L0 : L0;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 5  : Boyca Uzama (L0 = %.2f m) (deltaT = %.2f C)\n",L0,deltaT);
                if (boycauzamadeneyi(malzemeler,boycauzama,&L0,&deltaT) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 6:{
                double V0,deltaT;
                printf("Deneyini yaptiginiz cubugun ilk hacmini(metrekup cinsinden) ve sicaklik (Santigrat derece cinsinden) degisimini aralarinda bosluk olacak sekilde girin:");
                while(1){
                    kontrol = scanf("%lf %lf",&V0,&deltaT);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 2) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                V0 = (V0 < 0) ? -V0 : V0;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 6  : Hacimce Genlesme (V0 = %.2f m^3) (deltaT = %.2f C)\n",V0,deltaT);
                if (hacimcegenlesme(malzemeler,boycauzama,&V0,&deltaT) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 7:{
                double A, d, T1, T2;
                printf("Deneyini yaptiginiz levhanin alanini(metrekare cinsinden),kalinligini(metre cinsinden),sicak tarafin sicakligini ve soguk tarafin sicakligini(Santigrat derece cinsinden) aralarinda bosluk olacak sekilde girin:");
                while(1){
                    kontrol = scanf("%lf %lf %lf %lf", &A, &d, &T1, &T2);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 4) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                while(d==0){
                    printf("Kalinlik (d) degeri 0 olamaz! Lutfen 0'dan farkli bir deger girin: ");
                    while(1){
                        kontrol = scanf("%lf",&d);
                        if(kontrol == EOF) return 0;
                        if(girisKontrol(kontrol, 1) == 1) break;
                        printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                    }
                }
                d = (d < 0) ? -d : d;
                A = (A < 0) ? -A : A;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 7  : Isi Iletimi (A = %.2f m^2) (d = %.2f m) (T1 = %.2f C) (T2 = %.2f C)\n",A,d,T1,T2);
                if (isiiletimi(malzemeler,isiiletken,&A,&d,&T1,&T2) == 1) {
                    deneysayi++;
                }
                break;
            }
            case 8:{
                double m, deltaT, P;
                printf("Deneyini yaptiginiz cismin kutlesini(kg cinsinden),istenen sicaklik artisini(Santigrat derece cinsinden) ve isiticinin gucunu(Watt cinsinden) aralarinda bosluk olacak sekilde girin: ");
                while(1){
                    kontrol = scanf("%lf %lf %lf",&m,&deltaT,&P);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 3) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }

                while(P==0){
                    printf("Isiticinin gucu 0 olamaz! Lutfen 0'dan farkli bir deger girin: ");
                    while(1){
                        kontrol = scanf("%lf",&P);
                        if(kontrol == EOF)
                            return 0;
                        if(girisKontrol(kontrol, 1) == 1) break;
                        printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                    }
                }
                while(deltaT<0){
                    printf("Isitici sogutma yapamaz! Lutfen negatif olmayan bir sicaklik artisi girin: ");
                    while(1){
                        kontrol = scanf("%lf",&deltaT);
                        if(kontrol == EOF) return 0;
                        if(girisKontrol(kontrol, 1) == 1) break;
                        printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                    }
                }
                m = (m < 0) ? -m : m;
                P = (P < 0) ? -P : P;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 8  : Isitici Suresi (m = %.2f kg) (deltaT = %.2f C) (P = %.2f W) \n",m,deltaT,P);
                if (isiticisuresi(malzemeler,ozgulisi,&m,&deltaT,&P) == 1) {
                    deneysayi++;
                }
                break;
            }

            case 9:{
                double m1,T1,m2,T2;
                printf("Deneyini yaptiginiz malzemenin sirasiyla kutlesini(kg cinsinden),sicakligini(Santigrat derece cinsinden),suyun kutlesini(kg cinsinden) ve sicakligini(Santigrat derece cinsinden) aralarinda bosluk olacak sekilde girin: ");
                while(1){
                    kontrol = scanf("%lf %lf %lf %lf",&m1,&T1,&m2,&T2);
                    if(kontrol == EOF)
                        return 0;
                    if(girisKontrol(kontrol, 4) == 1) break;
                    printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                }
                while(m1==0 && m2==0){
                    printf("Malzemenin ve suyun kutlesi ayni anda 0 olamaz! Lutfen kutleleri tekrar girin: ");
                    while(1){
                        kontrol = scanf("%lf %lf",&m1,&m2);
                        if(kontrol == EOF) return 0;
                        if(girisKontrol(kontrol, 2) == 1) break;
                        printf("Hatali giris! Lutfen yalnizca sayisal deger giriniz: ");
                    }
                }
                m1 = (m1 < 0) ? -m1 : m1;
                m2 = (m2 < 0) ? -m2 : m2;
                printf("\n---------- DENEY TUTANAGI ----------\n");
                printf("Muhendis : %s", ad);
                printf("Sicil No : %s", sicilno);
                printf("Deney 9  : Isil Denge (m1 = %.2f kg) (T1 = %.2f C) (m2 = %.2f kg) (T2 = %.2f C)\n",m1,T1,m2,T2);

                if (isildenge(malzemeler,ozgulisi,&m1,&T1,&m2,&T2) == 1) {
                    deneysayi++;
                }
                break;
            }
            default:
                printf("Gecersiz secim!!! Lutfen 0-9 arasinda bir deger giriniz.\n");
                break;
        }
    }
    return 0;
}

// scanf'in okudugu sayi adedini ve satirin kalanini kontrol et.
int girisKontrol(int okunan, int beklenen)
{
    int ch;
    int fazla = 0;

    // Ornegin 2abc girilirse scanf 2'yi okur. Burada abc'yi temizliyoruz.
    while((ch = getchar()) != '\n' && ch != EOF){
        if(ch != ' ' && ch != '\t' && ch != '\r')
            fazla = 1;
    }

    if(okunan == beklenen && fazla == 0)
        return 1;
    return 0;
}

void menu(void)
{
    printf("\n----- DENEY MENUSU -----\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcumu Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge Deneyi\n");
    printf("0. Cikis\n");
    printf("------------------------\n");
    printf("Seciminiz: ");
}

int isiMiktari(const char **malzemeler, const double *ozgulisi,const double *m, const double *deltaT){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double c = *(ozgulisi + i);
        *(sonuclar + i) = (*m) * c * (*deltaT);
    }
    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : %.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }
    if (*m == 0)
        printf("Kutle sifir oldugu icin isi alisverisi olmadi.\n");
    else if (*deltaT < 0)
        printf("Tum malzemeler isi verdi.\n");
    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f J)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f J)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));
    free(sonuclar);
    return 1;
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *enbuyuk, int *enkucuk){
    *enbuyuk = 0;
    *enkucuk = 0;

    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *enbuyuk)) {
            *enbuyuk = i;
        }

        if (*(sonuclar + i) < *(sonuclar + *enkucuk)) {
            *enkucuk = i;
        }
    }
}

int sicaklikdegis(const char **malzemeler, const double *ozgulisi,const double *m, const double *Q){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double c = *(ozgulisi + i);
        *(sonuclar + i) = (*Q)/((*m)*c);
    }
    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : %.2f C \n", *(malzemeler + i), *(sonuclar + i));
    }
    if (*Q < 0) {
        printf("Tum malzemeler isi verdi.\n");
    }
    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f C)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f C)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));
    free(sonuclar);
    return 1;
}

int kutleolcum(const char **malzemeler, const double *ozkutle, const double *V){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double rho  = *(ozkutle + i);
        *(sonuclar + i) = (*V)*rho;
    }
    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : %.2f kg \n", *(malzemeler + i), *(sonuclar + i));
    }
    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f kg)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f kg)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));
    free(sonuclar);
    return 1;
}

int isisigasi(const char **malzemeler, const double *ozkutle, const double *V,const double *ozgulisi){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double rho  = *(ozkutle + i);
        double c  = *(ozgulisi + i);
        double m = rho * (*V);
        *(sonuclar + i) = m * c;
    }
    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : %.2f J/K \n", *(malzemeler + i), *(sonuclar + i));
    }
    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f J/K)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f J/K)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));
    free(sonuclar);
    return 1;
}

int boycauzamadeneyi(const char **malzemeler,const double *boycauzama,const double *L0, const double *deltaT){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double alfa = *(boycauzama + i);
        double deltaL = (*L0) * alfa * (*deltaT);
        *(sonuclar + i) = deltaL * 1000;
    }

    for (int i = 0; i < malzemesayi; i++) {
        double L = (*L0) + (*(sonuclar + i) / 1000);

        printf("%s : deltaL = %.2f mm, L = %.6f m\n",*(malzemeler + i), *(sonuclar + i), L);
    }

    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f mm)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f mm)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));

    free(sonuclar);
    return 1;
}

int hacimcegenlesme(const char **malzemeler,const double *boycauzama,const double *V0, const double *deltaT){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double alfa = *(boycauzama + i);
        double deltaV = (*V0) * (3 * alfa) * (*deltaT);
        *(sonuclar + i) = deltaV * 1000000;
    }

    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : deltaV = %.2f cm^3\n",*(malzemeler + i), *(sonuclar + i));
    }

    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f cm^3)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f cm^3)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));

    free(sonuclar);
    return 1;
}

int isiiletimi(const char **malzemeler,const double *isiiletken,const double *A,const double *d, const double *T1,const double *T2){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double k=*(isiiletken + i);
        double P=(k*(*A)*(*T1-*T2))/(*d) ;
        *(sonuclar + i) = P;
    }
    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : P = %.2f W \n",*(malzemeler + i), *(sonuclar + i));
    }
    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f W)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f W)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));

    free(sonuclar);
    return 1;
}

int isiticisuresi(const char **malzemeler,const double *ozgulisi,const double *m,const double *deltaT, const double *P){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double c=*(ozgulisi + i);
        double t=((*m)*c*(*deltaT)/(*P));
        // 32 bit int ile gosterilebilecek en buyuk tam sayi 2147483647'dir.
        if(t >= 0 && t <= 2147483647.0){
            *(sonuclar + i) = t;
        }
        else{
            printf("Sure bu aralikta gosterilemiyor. Degerleri kontrol ediniz.\n");
            free(sonuclar);
            return 0;
        }
    }
    for (int i = 0; i < malzemesayi; i++) {
        int sure = (int)*(sonuclar + i);
        int dakika = sure / 60;
        int saniye = sure % 60;

        printf("%s : %.2f s (%d:%02d)\n",
               *(malzemeler + i), *(sonuclar + i), dakika, saniye);
    }

    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    int uzunSure = (int)*(sonuclar + enbuyuk);
    int kisaSure = (int)*(sonuclar + enkucuk);

    printf("En yuksek: %s %.2f s (%d:%02d)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk),
           uzunSure / 60, uzunSure % 60);

    printf("En dusuk: %s %.2f s (%d:%02d)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk),
           kisaSure / 60, kisaSure % 60);

    free(sonuclar);
    return 1;
}

int isildenge(const char **malzemeler,const double *ozgulisi,const double *m1,const double *T1,const double *m2,const double *T2){
    double *sonuclar = malloc(malzemesayi * sizeof(double));
    if(sonuclar==NULL){
        printf("Bellek ayrilamadi.\n");
        return 0;
    }
    for (int i = 0; i < malzemesayi; i++) {
        double c=*(ozgulisi + i);
        double Tson;
        // Sicakliklar esitse yuvarlama hatasi yuzunden siralama degismesin.
        if(*T1 == *T2 || *m2 == 0)
            Tson = *T1;
        else if(*m1 == 0)
            Tson = *T2;
        else
            Tson = ((*m1)*c*(*T1) + (*m2)*suozgulisi*(*T2)) / ((*m1)*c + (*m2)*suozgulisi);
        *(sonuclar + i) = Tson;
    }
    for (int i = 0; i < malzemesayi; i++) {
        printf("%s : Tson = %.2f C \n",*(malzemeler + i), *(sonuclar + i));
    }
    if (*m1 == 0 || *m2 == 0)
        printf("Kutlelerden biri sifir oldugu icin isi alisverisi olmadi.\n");
    else if (*T1 > *T2)
        printf("Malzeme isi verdi, su isi aldi.\n");
    else if (*T1 < *T2)
        printf("Malzeme isi aldi, su isi verdi.\n");
    else
        printf("Isi alisverisi olmadi.\n");
    int enbuyuk, enkucuk;
    enBuyukEnKucuk(sonuclar, malzemesayi, &enbuyuk, &enkucuk);

    printf("En yuksek: %s (%.2f C)\n",
           *(malzemeler + enbuyuk), *(sonuclar + enbuyuk));

    printf("En dusuk: %s (%.2f C)\n",
           *(malzemeler + enkucuk), *(sonuclar + enkucuk));

    free(sonuclar);
    return 1;
}
