#include <stdio.h>
#include <stdlib.h>
//tabloyu genel kullanilacagi icin global tanimiliyorum
//degerler sabit olacagi için const ile tanýmlanacak
const char *malzemeler[8]={"Aluminyum","Bakir","Demir","Gumus","Altin","Kursun","Titanyum","Cam"};
const double oz_isi[]={900.0,385.0,450.0,235.0,129.0,128.0,523.0,840.0};
const double oz_kutle[]={2700.0,8960.0,7870.0,10490.0,19300.0,11340.0,4510.0,2500.0};
const double boyUzKat[]={0.000023,0.000017,0.000012,0.000019,0.000014,0.000029,0.0000086,0.000009};// Boyca uzama katsayisi
const double isiIlet[]={237.0,401.0,80.0,429.0,318.0,35.0,22.0,1.0};//Isi iletkenligi
const double ozIsi_su=4186.0;
int d1=0,d2=0,d3=0,d4=0,d5=0,d6=0,d7=0,d8=0,d9=0;// her deney icin sayac
void enYaz(double *k){
    double enb=*(k+0);
    double enk=*(k+0);
    int ink=0,inb=0;
    for(int i=0;i<8;i++){
        if(enb<*(k+i)){
            enb=*(k+i);
            inb=i;}
        if(enk>*(k+i)){
            enk=*(k+i);
            ink=i;}
    }
    printf("------------------------------------------------\n");
    printf("En buyuk degerli madde: %s (%lf)\n",*(malzemeler+inb),enb);
    printf("En kucuk degerli madde: %s (%lf)\n",*(malzemeler+ink),enk);
}
void deney1(){// Isi miktari deneyi
    double kutle;
    double delta;
    printf("Yapilan Deney : Isi Miktari Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin kutlesini giriniz: ");
    scanf("%lf",&kutle);
    kutle=(kutle<0)?-1*kutle:kutle;
    printf("Sicaklik degisimini giriniz: ");
    scanf("%lf",&delta);
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(oz_isi+d);
        *(sonuc+d)=kutle*c*delta;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t Q = 0.01> J(isi almis)\n",*(malzemeler+k));
        else if(*(sonuc+k)>-0.004 && *(sonuc+k)<0)//monitorde -0.00 gozukmemesi için
            printf("%s :\t Q = -0.01< J(isi vermis)\n",*(malzemeler+k));
        else if(*(sonuc+k)<0)
            printf("%s :\t Q = %.2lf J(isi vermis)\n",*(malzemeler+k),*(sonuc+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t Q = %.2lf J(isi almis)\n",*(malzemeler+k),*(sonuc+k));
        else
            printf("%s :\t Q = %.2lf J(isi degisimi olmamis)\n",*(malzemeler+k),*(sonuc+k));
    }
    enYaz(sonuc);
    printf("------------------------------------------------\n");
    free(sonuc);
    d1++;
}
void deney2(){// Sicaklik Degisimi Deneyi
    double kutle;
    double isi;
    printf("Yapilan Deney : Sicaklik Degisimi Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin kutlesini giriniz: ");
hata:
    scanf("%lf",&kutle);
    if(kutle==0){
        printf("gecersiz kutle lutfen tekrar giriniz : ");
        goto hata;
    }
    kutle=(kutle<0)?-1*kutle:kutle;
    printf("Cisme verilen isiyi giriniz: ");
    scanf("%lf",&isi);
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(oz_isi+d);
        *(sonuc+d)=isi/(kutle*c);
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t DeltaT = 0.01> °C (sicaklik artmis)\n",*(malzemeler+k));
        else if(*(sonuc+k)>-0.004 && *(sonuc+k)<0)//monitorde -0.00 gozukmemesi için
            printf("%s :\t DeltaT = -0.01< °C (sicaklik azalmis)\n",*(malzemeler+k));
        else if(*(sonuc+k)<0)
            printf("%s :\t DeltaT = %.2lf °C (sicaklik azalmis)\n",*(malzemeler+k),*(sonuc+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t DeltaT = %.2lf °C (sicaklik artmis)\n",*(malzemeler+k),*(sonuc+k));
        else
            printf("%s :\t DeltaT = %.2lf °C (sicaklik degismemis)\n",*(malzemeler+k),*(sonuc+k));
    }
    enYaz(sonuc);
    printf("------------------------------------------------\n");
    free(sonuc);
    d2++;
}
void deney3(){//Kutle Olcum Deneyi
    double kutle;
    double hacim;
    printf("Yapilan Deney : Kutle Olcum Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin hacmini giriniz: ");
    scanf("%lf",&hacim);
    hacim=(hacim<0)?-1*hacim:hacim;
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(oz_kutle+d);
        *(sonuc+d)=c*hacim;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){// nehatif olamaz o yuzden kontrol etmiyorum
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t m = 0.01> kg\n",*(malzemeler+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t m = %.2lf kg\n",*(malzemeler+k),*(sonuc+k));
        else
            printf("%s :\t m = %.2lf kg\n",*(malzemeler+k),*(sonuc+k));
    }
    enYaz(sonuc);
    printf("Yukrida sirasiyle ayni hacimde en agir ve en hafif olan maddeler verilmistir\n");
    printf("------------------------------------------------\n");
    free(sonuc);
    d3++;
}
void deney4(){//Isi Sigasi Deneyi
    double hacim;
    printf("Yapilan Deney : Isi Sigasi Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin hacmini giriniz: ");
    scanf("%lf",&hacim);
    hacim=(hacim<0)?-1*hacim:hacim;
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(oz_isi+d);
        double e=*(oz_kutle+d);
        *(sonuc+d)=hacim*c*e;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){//negatif olamaz o yuzden kontrol etmeme gerek yok
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t C = 0.01> J/K \n",*(malzemeler+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t C = %.2lf J/K \n",*(malzemeler+k),*(sonuc+k));
        else
            printf("%s :\t C = %.2lf J/K \n",*(malzemeler+k),*(sonuc+k));
    }
    enYaz(sonuc);
    printf("Yukarida sirasi ile sicakligi en zor degisen ve en kolay degisen maddeler verilmis\n");
    printf("------------------------------------------------\n");
    free(sonuc);
    d4++;
}
void deney5(){//Boyca Uzama Deneyi
    double boy;
    double delta;
    printf("Yapilan Deney : Boyca Uzama Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin ilk boyunu giriniz: ");
    scanf("%lf",&boy);
    boy=(boy<0)?-1*boy:boy;
    printf("Sicaklik degisimini giriniz: ");
    scanf("%lf",&delta);
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(boyUzKat+d);
        *(sonuc+d)=boy*c*delta;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){//metre milimetre cinsinden yazilmasi için 1000 ile çarpilmali
        if(*(sonuc+k)*1000<0.004 && *(sonuc+k)*1000>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t DeltaL = 0.01> mm (boy uzamis)\tL : %.6lf\n",*(malzemeler+k),boy+*(sonuc+k));
        else if(*(sonuc+k)*1000>-0.004 && *(sonuc+k)*1000<0)//monitorde -0.00 gozukmemesi için
            printf("%s :\t DeltaL = -0.01< mm (boy kisalmis)\tL: %.6lf\n",*(malzemeler+k),boy+*(sonuc+k));
        else if(*(sonuc+k)<0)
            printf("%s :\t DeltaL = %.2lf mm (boy kisalmis)\tL : %.6lf\n",*(malzemeler+k),*(sonuc+k)*1000,boy+*(sonuc+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t DeltaL = %.2lf mm (boy uzamis)\tL : %.6lf\n",*(malzemeler+k),*(sonuc+k)*1000,boy+*(sonuc+k));
        else
            printf("%s :\t DeltaL = %.2lf mm (boy degismemis)\tL : %.6lf\n",*(malzemeler+k),*(sonuc+k)*1000,boy+*(sonuc+k));
    }
    enYaz(sonuc);
    printf("------------------------------------------------\n");
    free(sonuc);
    d5++;
}
void deney6(){//Hacimce Genlesme Deneyi
    double hacim;
    double delta;
    printf("Yapilan Deney : Hacimce Genlesme Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin ilk hacmini giriniz: ");
    scanf("%lf",&hacim);
    hacim=(hacim<0)?-1*hacim:hacim;
    printf("Sicaklik degisimini giriniz: ");
    scanf("%lf",&delta);
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(boyUzKat+d);
        *(sonuc+d)=hacim*3*c*delta;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){// m3 u cm3 yapmak için 1000000 ile çarpilmali
        if(*(sonuc+k)*1000000<0.004 && *(sonuc+k)*1000000>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t DeltaV = 0.01> cm3 (hacim artmis)\n",*(malzemeler+k));
        else if(*(sonuc+k)*1000000>-0.004 && *(sonuc+k)*1000000<0)//monitorde -0.00 gozukmemesi için
            printf("%s :\t DeltaV = -0.01< cm3 (hacim azalmis)\n",*(malzemeler+k));
        else if(*(sonuc+k)<0)
            printf("%s :\t DeltaV = %.2lf cm3 (hacim azalmis)\n",*(malzemeler+k),*(sonuc+k)*1000000);
        else if(*(sonuc+k)>0)
            printf("%s :\t DeltaV = %.2lf cm3 (hacim artmis)\n",*(malzemeler+k),*(sonuc+k)*1000000);
        else
            printf("%s :\t Deltav = %.2lf cm3 (hacim degismemis)\n",*(malzemeler+k),*(sonuc+k)*1000000);
    }
    enYaz(sonuc);
    printf("------------------------------------------------\n");
    free(sonuc);
    d6++;
}
void deney7(){//Isi Iletimi Deneyi
    double alan;
    double kalin;
    double T1,T2;
    printf("Yapilan Deney : Isi Iletimi Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin alanini giriniz: ");
    scanf("%lf",&alan);
    alan=(alan<0)?-1*alan:alan;
hata:
    printf("Cismin kalinligini giriniz: ");
    scanf("%lf",&kalin);
    if(kalin==0){
        printf("Kalinlik sifir olamaz\n");
        goto hata;
    }
    kalin=(kalin<0)?-1*kalin:kalin;
    printf("Ikisinin sicakligini sira ile giriniz: ");
    scanf("%lf",&T1);
    scanf("%lf",&T2);
    if(T2>T1){
        double k=T2;
        T2=T1;
        T1=k;
    }
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(isiIlet+d);
        *(sonuc+d)=c*alan*(T1-T2)/kalin;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t P = 0.01> W \n",*(malzemeler+k));
        else if(*(sonuc+k)>-0.004 && *(sonuc+k)<0)//monitorde -0.00 gozukmemesi için
            printf("%s :\t P = -0.01< W \n",*(malzemeler+k));
        else if(*(sonuc+k)<0)
            printf("%s :\t P = %.2lf W \n",*(malzemeler+k),*(sonuc+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t P = %.2lf W \n",*(malzemeler+k),*(sonuc+k));
        else
            printf("%s :\t P = %.2lf W \n",*(malzemeler+k),*(sonuc+k));
    }
    enYaz(sonuc);
    printf("Yukarida isiyi en iyi ileten ve en kotu ileten maddeler sirasi ile verilmistir\n");
    printf("------------------------------------------------\n");
    free(sonuc);
    d7++;

}
void deney8(){//Isitici Suresi Deneyi
    double kutle;
    double delta,guc;
    printf("Yapilan Deney : Isitici Suresi Deneyi\n");
    printf("------------------------------------------------\n");
    printf("Cismin kutlesini giriniz: ");
    scanf("%lf",&kutle);
    kutle=(kutle<0)?-1*kutle:kutle;
hata:
    printf("Istenen sicaklik artisini giriniz: ");
    scanf("%lf",&delta);
    if(delta<0){
        printf("sicaklik artisi negatif olamaz");
        goto hata;
    }
    printf("Isiticinin gucunu giriniz: ");
    scanf("%lf",&guc);
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(oz_isi+d);
        *(sonuc+d)=kutle*c*delta/guc;
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){//  sure negatif olamaz o yuzden onu karsilastirmiyorum
        double a=*(sonuc+k);
        int dk=(int)a/60;
        double s=a-(60*dk);
        printf("%d %lf",dk);
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t t = 0 dak 0.01> s \n",*(malzemeler+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t t = %d dak %.2lf s \n",*(malzemeler+k),dk,s);
        else
            printf("%s :\t t = %d dak %.2lf s \n",*(malzemeler+k),dk,s);
    }
    enYaz(sonuc);
    printf("yukarida en yava ve en hizli isinan maddeler verilmistir\n");
    printf("------------------------------------------------\n");
    free(sonuc);
    d8++;
}
void deney9(){//Isil Denge Deneyi
    double kutle,kutle1;
    double T1,T2;
    printf("Yapilan Deney : Isil Denge Deneyi\n");
    printf("------------------------------------------------\n");
hata:
    printf("Cismin kutlesini giriniz: ");
    scanf("%lf",&kutle);
    kutle=(kutle<0)?-1*kutle:kutle;
    printf("Suyun kutlesini giriniz: ");
    scanf("%lf",&kutle1);
    kutle1=(kutle1<0)?-1*kutle1:kutle1;
    if(kutle==0 && kutle1==0){
        printf("iki kutle de sifir olamaz!!");
        goto hata;
    }

    printf("Cismin sicakligini giriniz: ");
    scanf("%lf",&T1);
    printf("Suyun sicakligini giriniz: ");
    scanf("%lf",&T2);
    if(T1<T2)
        printf("Su isi verdi, cisim isi aldi\n");
    if(T1>T2)
        printf("Cisim isi verdi, su isi aldi\n");
        else
        printf("isi alis-verisi olmadi");
    double *sonuc=(double *)malloc(8*sizeof(double));
    if(sonuc==NULL){printf("Bellekte yer ayrilamadi");}
    for(int d=0;d<8;d++){
        double c=*(oz_isi+d);
        double s=ozIsi_su;
        *(sonuc+d)=(kutle*c*T1+kutle1*s*T2)/(kutle*c+kutle1*s);
    }
    printf("--------------------Sonuc-----------------------\n");
    for(int k=0;k<8;k++){
        if(*(sonuc+k)<0.004 && *(sonuc+k)>0)//monitorde 0.00 gozukmemesi için
            printf("%s :\t T = 0.01> °C \n",*(malzemeler+k));
        else if(*(sonuc+k)>-0.004 && *(sonuc+k)<0)//monitorde -0.00 gozukmemesi için
            printf("%s :\t T = -0.01< °C \n",*(malzemeler+k));
        else if(*(sonuc+k)<0)
            printf("%s :\t T = %.2lf °C \n",*(malzemeler+k),*(sonuc+k));
        else if(*(sonuc+k)>0)
            printf("%s :\t T = %.2lf °C \n",*(malzemeler+k),*(sonuc+k));
        else
            printf("%s :\t T = %.2lf °C \n",*(malzemeler+k),*(sonuc+k));
    }
    enYaz(sonuc);
    printf("Eger su isi verense en buyuk deger eger su isi alansa en kucuk deger\n");
    printf("sicaklik degisimine en yatkin madde oldugunu soyleyebiliriz\n");
    printf("------------------------------------------------\n");
    free(sonuc);
    d9++;
}
int main()
{
    char adSoyad[41];
    int sicil;
    printf("================DENEY SIMULASYONU===============\n");
    printf("Ad ve soyadinizi giriniz: ");
    gets(adSoyad);
    printf("Sicil no giriniz: ");
    scanf("%d",&sicil);
    printf("Deneyler:\n1.deney : Isi Miktari Deneyi \n");
    printf("2.deney : Sicaklik Degisimi Deneyi \n3.deney : Kutle Olcum Deneyi \n");
    printf("4.deney : Isi Sigasi Deneyi \n5.deney : Boyca Uzama Deneyi \n");
    printf("6.deney : Hacimce Genlesme Deneyi \n7.deney : Isi Iletimi Deneyi \n");
    printf("8.deney : Isitici Suresi Deneyi \n9.deney : Isil Denge Deneyi \n");
    printf("UYARI: Burdaki siralamaya gore deney numarasi girilmeli!!!\n");
    printf("UYARI: Simulasyonu durdurmak icin deney numarasina 0 girdisini giriniz!!!\n");
    int denno;
tekrar:
    printf("Yapmak istediginiz deney numarasini giriniz: ");
    scanf("%d",&denno);
    printf("==================Deney Raporu==================\n");
    printf("Muhendis Adi Soyadi : %s\n",adSoyad);
    printf("Muhendis Sicil No   : %d\n",sicil);
    if(denno==0){
        printf("Toplam %d tane deney yapilmistir:\n",d1+d2+d3+d4+d5+d6+d7+d8+d9);
        printf("1.deney : %d tane\n",d1);
        printf("2.deney : %d tane\n3.deney : %d tane\n",d2,d3);
        printf("4.deney : %d tane\n5.deney : %d tane\n",d4,d5);
        printf("6.deney : %d tane\n7.deney : %d tane\n",d6,d7);
        printf("8.deney : %d tane\n9.deney : %d tane\n",d8,d9);
    }
    switch(denno){
    case 0: return 0;break;
    case 1: deney1();break;
    case 2: deney2();break;
    case 3: deney3();break;
    case 4: deney4();break;
    case 5: deney5();break;
    case 6: deney6();break;
    case 7: deney7();break;
    case 8: deney8();break;
    case 9: deney9();break;
    default:
        printf("Bu numarada deney yoktur\n");break;
    }
    goto tekrar;
    return 0;
}
