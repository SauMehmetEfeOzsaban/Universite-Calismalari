

 
                            /****************************************************************************
                            **                        SAKARYA ÜNÝVERSÝTESÝ
                            **              BÝLGÝSAYAR VE BÝLÝÞÝM BÝLÝMLERÝ FAKÜLTESÝ
                            **                  BÝLGÝSAYAR MÜHENDÝSLÝÐÝ BÖLÜMÜ
                            **                    PROGRAMLAMAYA GÝRÝÞ DERSÝ
                            **
                            **                      ÖDEV NUMARASI : 2. ÖDEV
                            **                      ÖÐRENCÝ ADI : Mehmet Efe ÖZSABAN
                            **                      ÖÐRENCÝ NUMARASI : B241210058
                            **                      DERS GRUBU : 1. SINIF A GRUBU
                            ****************************************************************************/




//KÜTÜPHANELER

#include <iostream>
#include <cstdlib> //Rastgele Fonksiyonu için kütüphane
#include <ctime>   //Rastgele Fonksiyonu için kütüphane
#include <iomanip>  //Fixed , Setprecision ve setw Manipulatörleri için kütüphane

using namespace std;


class Tavuk    //Tavuk Adýnda Bir Class Oluþturdum Tavuklarýn günlük aktivitelerini ve durumlarýný yönetiyor
{

    /* Her Bir Tavuðun kaç gün yumurtlamadýðýný, Tavuðun Çiftliðe Kaç Gün Önce Geldiðini,
     Tavuðun Geldiðinden beri verdiði yumurtayý private üyelerde sakladým*/

private:

    int T_kacGunYumurtlamadi;   //Tavuðun kaç gündür yumurtlamadýðýný int deðiþkeniyle tanýmladým

    int T_kacGunOldu;           // Tavuðun kaç gündür çiftlikte olduðunu int deðiþkeniyle tanýmladým

    int  T_toplamYumurta;       // Tavuðun toplam ürettiði yumurta sayýsýnu int deðiþkeniyle tanýmladým

public:
    //Tavuk Adýnda bir Constructor oluþturdum ve üye deðiþkenlerini 0'dan baþlattým
    Tavuk() : T_kacGunYumurtlamadi(0), T_kacGunOldu(0), T_toplamYumurta(0) {}

    int yumurtla() {   //int türünde yumurtla fonksiyonunu oluþturdum

        if (T_kacGunOldu < 3) { //  Her tavuk ve her yeni gelen tavuk ilk 3 gün boyunca yumurta vermemesini karar yapýlarý ile saðladým
            T_kacGunOldu++;
            return 0;    //Eðer tavuðun çiftliðe geldiði gün sayýsý 3 ve 3'ten küçük ise o gün yumurta verilmediðini belirtmek için 0 döndürdüm
        }

        int yumurtaSayisi = rand() % 3; // Her Tavuðun günde rastgele 0, 1 veya 2 yumurta vermesini saðladým
        T_toplamYumurta += yumurtaSayisi;

        if (yumurtaSayisi == 0) {
            T_kacGunYumurtlamadi++;    //Tavuk o gün yumurta vermemiþ ise  T_kacGunYumurtlamadi'yý 1 arttýrdým
        }
        else {
            T_kacGunYumurtlamadi = 0; // Tavuk yumurta vermiþ ise T_kacGunYumurtlamadi ' yý sýfýrladým
        }

        T_kacGunOldu++;   // Tavuðun kaç gündür çiftlikte olduðu deðerini 1 arttýr

        return yumurtaSayisi;
        // Tavuk 3 günden fazla çiflikte ise rastgele üretilen yumurtaSayisi'ný döndürür böylece yeni gelen tavuklar geldikten 3 gün sonra yumurtlar
    }

    int yemYe() {   //Tavuklarýn Yem yemesini takip için yemye int tipinde fonksiyon oluþturdum   

        return rand() % 21 + 100; //  Her tavuðun her gün 100 ile 120 gram arasýnda yem tüketimi için döndürdüm
    }

    bool kesimZamani() {  //Tavuðun 3 gündür yumurtlamamasý veya Toplam yumurtladýðý yumurta sayýsý 100 ü aþtýysa kesilmesi için bool türünde fonksiyon oluþturdum
        return T_kacGunYumurtlamadi >= 3 || T_toplamYumurta >= 100;  //ve bunu döndürdüm
    }

    void sifirla() {     // Kesilen Tavuk yerine gelen yeni tavuðun verilerini sýfýrlamak için sifirla() fonksiyonunu oluþturdum            
        T_kacGunYumurtlamadi = 0;
        T_kacGunOldu = 0;
        T_toplamYumurta = 0;
    }

};

class Ciftlik {        //Çiftlik class ý oluþturdum ( Çiftlikteki tavuklarýn toplu yönetimini ve ekonomik hesaplamalarý yapmasý için )


private:
    int kalanPara;      // Çiftlikteki kalan parayý temsil eden deðiþken oluþturdum (sermayeden gerekli þeyleri düþünce kalan para)
    int tavukSayisi;    // Mevcut tavuk sayýsýný temsil eden deðiþken oluþturdum
    int yemStogu;       // Kalan yem miktarýný temsil eden deðiþken oluþturdum
    int yemFiyati;      // Yem kilogram fiyatýný temsil eden deðiþken oluþturdum
    double yumurtaFiyati; // Yumurtanýn satýþ fiyatýný temsil eden deðiþken oluþturdum
    int tavukAlimFiyati; // Tavuk satýn alma maliyetini temsil eden deðiþken oluþturdum

    Tavuk tavuklar[500]; // Her tavuðun nesnelerini tutmak (örneðin, kaç gün yumurtlamadýðý, toplam yumurta sayýsý gibi) 
    // ve tavuklar üstünde iþlem yapabilmek için dizi oluþturdum (en fazla 500 tavuk olabileceði için 500 elemanlý bir dizi oluþturdum)

public:

    // Ciftlik adýnda bir constructor oluþturdum ve içine sermaye,tavuksayisi,yemfiyati,yumurtafiyati,tavukalimfiyati parametrelerini ekledim.
    Ciftlik(int sermaye, int tavukSayisi, int yemFiyati, double yumurtaFiyati, int tavukAlimFiyati)

        : kalanPara(sermaye), tavukSayisi(tavukSayisi), yemFiyati(yemFiyati), yumurtaFiyati(yumurtaFiyati), tavukAlimFiyati(tavukAlimFiyati), yemStogu(700000) {
        kalanPara -= tavukSayisi * tavukAlimFiyati; // Yeni Tavuk aldýktan sonra harcanan parayý kalan paradan çýkardým
        kalanPara -= 700 * yemFiyati; // 700 kg yem alýp yem parasýný da kalan paradan çýkardým
    }


    void simulasyonYap(int gunSayisi) {  //Simülasyon için bir fonksiyon oluþturdum

        // Tablo þeklinde gözükmesi için aþaðýdaki(gün,yem tüketimi kesilen tavuk vs.) günlük istenilenleri yazdýrdým
        cout << "Gün  Yem Tüketimi  Yumurta  Kesilen Tavuk   Günlük Gelir    Günlük Gider   Kalan Yem  Kalan Para\n";
        cout << "---  ------------  -------  -------------   -------------   -------------  ---------  ----------\n";


        // Girilen gün sayýsýna kadar gidebilmek ve gün sayýsý kadar günü kontrol edebilmek için for döngüsü oluþturdum

        for (int gun = 1; gun <= gunSayisi; gun++) {

            //bu döngü 1. günden simülasyonun gün sayýsýna kadar gider 
           //Ayrýca günlük istenilenlerin(toplanan toplam yumurta,yem yüketimi,kesilen tavuk sayýsý,günlük gelir ve gider) deðiþkenlerini oluþturdum 

            int T_toplamYumurta = 0;
            int gunlukYemTuketimi = 0;
            int kesilenTavuk = 0;
            double gunlukGelir = 0.0;
            double gunlukGider = 0.0;

            //Her tavuðun yediði yemi hesaplamak için bir for döngüsü oluþturdum ve yedikleri yemi yem stoðundan çýkardým
            for (int i = 0; i < tavukSayisi; i++) {
                int yenilen_yem = tavuklar[i].yemYe();  //girilen tavuk sayýsý ile tavuk baþýna yenen rastgele(100-120gr) yenilen yemi çarptým ve günlük yenilen yemi buldum
                gunlukYemTuketimi += yenilen_yem;
                yemStogu -= yenilen_yem;

                T_toplamYumurta += tavuklar[i].yumurtla();   //tavuklarýn günlük ürettiði yumurtayý T_toplamYumurta deðiþkeninde topladým

                if (tavuklar[i].kesimZamani()) {
                    kalanPara += tavukAlimFiyati / 2; // Kesim gelirini kalan paraya ekledim
                    gunlukGider += tavukAlimFiyati;    //Günlük giderden kesilen tavuklar yerine alýnan tavuklarý çýkardým
                    kalanPara -= tavukAlimFiyati; // Kesilen tavuk yerine yeni tavuk alýnca tavuk fiyatýný kalan paradan çýkardým
                    kesilenTavuk++; //Günlük kesilen tavuk sayýsý kadar arttýrdým
                    tavuklar[i].sifirla(); // Yeni tavuðun verilerini (kaç gündür yumurtlamadýðý vs.) sýfýrladým
                }
            }

            if (yemStogu < 70000) {
                yemStogu += 700000;
                gunlukGider += 700 * yemFiyati; // Yem stoðu 70 kg altýna düþerse yeni 700 kg lik yem alýmýný günlük gidere ekledim
            }

            gunlukGelir = T_toplamYumurta * yumurtaFiyati;  // günlük geliri üretilen yumurta sayýsý ile yumurta fiyatýný çarparak buldum
            kalanPara += gunlukGelir;   // kalan paraya günlük geliri ekledim
            kalanPara -= gunlukGider;          // ve günlük gideri kalan paradan çýkardým   

            //Çýktýlarýn düzgün çýkmasý için fixed ve setprecision tablo halinde yapabilmek için de setw kullandým

            cout << setw(3) << gun << "  "   // sýra ile kullanýcýnýn girdiði gün sayýsýný yazdýrdým
                << setw(12) << gunlukYemTuketimi << "  " // Tavuklarýn toplam yediði günlük yemi yazdýrdým
                << setw(7) << T_toplamYumurta << "  "    // Tavuklarýn ürettiði günlük yumurtayý yazdýrdým
                << setw(13) << kesilenTavuk << "  "     // o gün için kesilen tavuk sayýsýný yazdýrdým
                << setw(13) << fixed << setprecision(2) << gunlukGelir << "  "  // günlük geliri yazdýrdým
                << setw(13) << gunlukGider << "  " // Günlük gider sadece yem olduðu için sadece 70 kilodan az yem kalmýþsa gider oluþur
                << setw(9) << yemStogu << "  "   // kalan yem stoðunu yazdýrdým
                << setw(10) << kalanPara << "\n";   // kalan para yý yazdýrdým

            //Eðer Kalan Para 0'ýn altýna düþer ise iflas ettiniz yazýsýný karar yapýlarýyla yazdýrdým ve eðer 0 altýnda ise break diyip programý bitirdim


            if (kalanPara < 0) {
                cout << "Ýflas ettiniz...\n";
                break;
            }
        }
    }


};


int main() {
    srand(time(0)); // Rastgele fonksiyonu için komut

    setlocale(LC_ALL, "Turkish");  //Türkçe harfler için komut

    int sermaye, tavukSayisi, yemFiyati, tavukAlimFiyati, gunSayisi;
    double yumurtaFiyati;

    cout << "Baþlangýç sermayesi: ";     //Kullanýcýdan Baþlangýç Sermayesini istedim
    cin >> sermaye;

    cout << "Çiftlikteki Tavuk Sayýsýný Giriniz (En Fazla 500): ";    //Kullanýcýdan 0-500 arasý çiftlikteki tavuk sayýsýný istedim
    cin >> tavukSayisi;

    // Tavuk sayýsý 500 üstünde girilirse veya 0'ýn altýnda girilirse tekrar istemek için while döngüsü oluþturdum

    while (tavukSayisi > 500 || tavukSayisi < 0) {
        cout << "Çiftlikteki Tavuk Sayýsýný Lüttfen 0-500 Arasýnda Olacak Þekilde Giriniz: ";
        cin >> tavukSayisi;
    }

    cout << "Tavuk Yeminin Kilogram Fiyatýný Giriniz: ";  //Kullanýcýdan Tavuk Yemi Fiyatýný istedim
    cin >> yemFiyati;
    cout << "Yumurtanýn Satýþ Fiyatýný Giriniz: ";         //Kullanýcýdan Yumurtaný Satýþ Fiyatýný istedim
    cin >> yumurtaFiyati;
    cout << "Tavuk Alým Fiyatýný Giriniz: ";            //Kullanýcýdan Kesilen Tavuklar Yerine Alýnan Yeni Tavuklarýn Fiyatýný istedim
    cin >> tavukAlimFiyati;
    cout << "Simülasyon Yapýlacak Gün Sayýsýný Giriniz: ";       //Kullanýcýdan Simülasyonun kaç gün devam edeceðini istedim
    cin >> gunSayisi;
    cout << endl;
    cout << endl;
    // Çiftlik Sýnýfýndan bir nesne oluþturdum ve sýnfýn constructorýný çaðýrdým

    Ciftlik ciftlik(sermaye, tavukSayisi, yemFiyati, yumurtaFiyati, tavukAlimFiyati);
    ciftlik.simulasyonYap(gunSayisi);  // Ve yine Çiftlik classýnýn içinde tanýmladýðým simülasyonYap fonksiyonunu (Methodu) çaðýrdým

    return 0;    //Programýn Baþarý ile bittiðini gösteren return 0
}
