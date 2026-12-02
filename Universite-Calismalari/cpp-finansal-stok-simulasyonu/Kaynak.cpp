


                         /****************************************************************************
                         **					SAKARYA ÜNÝVERSÝTESÝ
                         **			        BÝLGÝSAYAR VE BÝLÝÞÝM BÝLÝMLERÝ FAKÜLTESÝ
                         **				    BÝLGÝSAYAR MÜHENDÝSLÝÐÝ BÖLÜMÜ
                         **				    PROGRAMLAMAYA GÝRÝÞ DERSÝ
                         **
                         **				    ÖDEV NUMARASI:  1.ÖDEV
                         **                 ÖÐRENCÝ ADI:  Mehmet Efe ÖZSABAN
                         **				    ÖÐRENCÝ NUMARASI:  b241210058
                         **				    DERS GRUBU:  1.SINIF A GRUBU
                         ****************************************************************************/



//Gerekli Kütüphaneler
#include <iostream>
#include <cstdlib>  // rastgele hesaplama fonksiyonu için kütüphane
#include <ctime>    // rastgele hesaplama fonksiyonu için kütüphane


using namespace std;            // Ýsim uzayý

// En baþta ürünlerin adý,stok miktarý,alýþ fiyatýný,satýþ fiyatýný,kdv oraný,ürünün satýlan miktarýný içeren struct oluþturdum
struct Urun {
    string urunun_adi;
    int urunun_stokmiktari;
    double urunun_alisfiyati;
    double urunun_satisfiyati;
    double urunlerin_kdvoraný;
    int satilan_urun_miktari;
};


int main() {                         // Baþlangýç komutu
   
    setlocale(LC_ALL, "Turkish"); // Türkçe karakter komutu

    srand(time(0));       // Random fonksiyonunun her çalýþtýrmada farklý baþlangýç deðeri verebilmesi için

    Urun firmaurun[20]; // 20 tane ürün için 20 elemanlý firmaurun dizisi oluþturdum

    // Ürün Bilgileri sýrasý: ad, stok miktarý, alýþ fiyatý, satýþ fiyatý, kdv oraný, satýlan ürün miktarýdýr.
   //satýþ fiyatý ve satýlan miktar 0 çünkü daha sonra belirlenecek ve kdv oraný tüm ürünler için %18 dir
    // Ayrýca gerçekçi olmasý için stok miktarý fazla olan ürünlerin alýþ fiyatlarýný düþük yaptým

    firmaurun[0] = { "Mouse", 100, 80.00, 0, 18, 0 };
    firmaurun[1] = { "Bilgisayar", 9, 850.00, 0, 18, 0 };
    firmaurun[2] = { "Mikrofon", 25, 120.00, 0, 18, 0 };
    firmaurun[3] = { "Hoparlör", 25, 150.00, 0, 18, 0 };
    firmaurun[4] = { "Telefon", 10, 700.00, 0, 18, 0 };
    firmaurun[5] = { "Lamba", 70, 30.00, 0, 18, 0 };
    firmaurun[6] = { "Kulaklýk", 25, 400.00, 0, 18, 0 };
    firmaurun[7] = { "Kalem", 200, 10.00, 0, 18, 0 };
    firmaurun[8] = { "Tablet", 8, 400.00, 0, 18, 0 };
    firmaurun[9] = { "Televizyon", 8, 450.00, 0, 18, 0 };
    firmaurun[10] = { "Çanta", 50, 100.00, 0, 18, 0 };
    firmaurun[11] = { "Süpürge", 25, 80.00, 0, 18, 0 };
    firmaurun[12] = { "Pil", 100, 10.00, 0, 18, 0 };
    firmaurun[13] = { "Fotoðraf Makinesi", 15, 250.00, 0, 18, 0 };
    firmaurun[14] = { "Telefon Kýlýfý", 75, 15.00, 0, 18, 0 };
    firmaurun[15] = { "Klavye", 50, 90.00, 0, 18, 0 };
    firmaurun[16] = { "Tablet Kýlýfý", 60, 20.00, 0, 18, 0 };
    firmaurun[17] = { "Çay Makinesi", 20, 100.00, 0, 18, 0 };
    firmaurun[18] = { "Kahve Makinesi", 25, 100.00, 0, 18, 0 };
    firmaurun[19] = { "Ütü", 30, 110.00, 0, 18, 0 };

   // Firma gider hesabý hesaplamasýný yaptým ve giderlerin deðerlerini girdim ve yazdýrdým , Her ay gider hesabý ayný olacaktýr

    float kira = 1000, su = 800, elektrik = 500, personel = 1000, diger = 200, ayliktoplamgider, yilliktoplamgider;

    //Ürün fiyatlarý son kýsýmdada veriler abartýlý çýkmamasý için düþüktür
    //Firmanýn giderleri de ürün fiyatlarý ile orantýlýdýr

    cout << "Firmanýn Sabit Aylýk Giderleri Bunlardýr" << endl;

    cout << " Aylýk Kira Gideri=" << kira << endl;

    cout << " Aylýk Su gideri=" << su << endl;

    cout << " Aylýk Elektrik gideri=" << elektrik << endl;

    cout << "Aylýk Personel gideri=" << personel << endl;

    cout << "Aylýk Diðer giderler=" << diger << endl<<endl;


    ayliktoplamgider = kira + su + elektrik + personel + diger;
    yilliktoplamgider = ayliktoplamgider * 12; // her ay gider hesabý ayný olduðu için yýllýk gider=(aylýk gider * 12)

    //Aylýk ve Yýllýk Gideri yazdýrdým
    cout << "Aylýk Toplam Gider=" << ayliktoplamgider << " TL" << endl;
    cout << "Yýllýk Toplam Gider=" << yilliktoplamgider << " TL" << endl << endl;

    /* Þimdi ürünlerin fiyatlarýnýn artýþ oraný(yüzde olarak) ve artýþ aralýðý (1 ile 4 aylýk periyotlar arasýnda)
       hesaplamak için uygun veri tipinde deðiþken atadým   */

    int fiyat_artisaralik;
    double fiyat_artisorani;

    // Kullanýcýdan artýþ aralðý istedim (1 ile 4  aylýk periyot aralýðýnda)
    cout << "Ürünün alýþ fiyatýnýn arttýrma aralýðýný giriniz (1 ile 4 arasý bir sayý giriniz.): ";
    cin >> fiyat_artisaralik;

    /* Eðer 1 ile 4 arasý bir sayý girilmez ise 1 ile 4 arasý bir sayý girene kadar program
     sonlanmasýn diye while döngüsü oluþturdum ve sonsuz döngü olmasýný istedim çünkü deðer yanlýþ girildiðinde tekrar istesin                                        */

    while (fiyat_artisaralik < 1 || fiyat_artisaralik > 4) {
        cout << "Artýþ aralýðýný lütfen 1 ile 4 arasýnda bir sayý girin: ";
        cin >> fiyat_artisaralik;
    }

    // Þimdi ürünlerin fiyat artýþ oranýný yüzde olarak kullanýcýdan isteyelim
    cout << "Ürünün alýþ fiyatýnýn artýþ oranýný giriniz (girdiðiniz deðer yüzde olarak sayýlacaktýr): ";
    cin >> fiyat_artisorani;


    // 12 ay için ayrý ayrý kar hesabý yapabilmek adýna dizi oluþturdum. 12 ay olduðu için 12 elemanli dizi oluþturdum
    double aylikkar[12] = { 0 };  

    /*programýn sonundaki yýl sonu verilerini girebilmek için
     for döngüsüne girmemesi adýna þimdiden uygun veri tiplerinde deðiþken atadým*/

    double yil_maxkar = -1e6, yil_minkar = 1e6;
    string yil_maxkar_urun, yil_minkar_urun;
    int yil_maxsatilan = -1, yil_minsatilan = 1e6;
    string yil_maxsatis_urun, yil_minsatis_urun;

   
    // Her ay için verilerin çýktýsýný alýrken aylarýn ismi gözükmesi için aylar dizisi oluþturdum.
    string aylar[12]{ "Ocak", "Þubat", "Mart", "Nisan", "Mayýs", "Haziran","Temmuz", "Aðustos", "Eylül", "Ekim", "Kasým", "Aralýk" };


    for (int j = 0; j < 12; j++) {  // 0'dan 11'e kadar olmalý, 12 aylýk veri girmek ve çýktý vermek için oluþturdum
       
        cout << "\n" << aylar[j] << " Ayýnýn Verileri:\n" << endl;
        

        /*Her ay elde edilen toplam gelir,toplam gider,en yüksek kar, en az kar,en çok kar edilen ve en az kar edilen ürün,
           en çok satýlan ürün ve en az satýlan ürün hesaplarýný yapabilmek için uygun veri tiplerinde deðiþkenler oluþturdum
             */

        double aylikgelir = 0;
        double maxkar = -1e6, minkar = 1e6;
        string maxkar_urun, minkar_urun;
        string maxsatis_urun, minsatis_urun;

        int maxsatilan = -1, minsatilan = 1e6;


        for (int i = 0; i < 20; ++i) {    // 20 ürün için iþlem yapabilmek adýna for döngüsü oluþturdum

            // ürünlerin satýþ fiyatýna kullanýcýnýn girdiði ürünün alýþ fiyatý artýþ oranýna göre ve aralýðýna göre yeni satýþ fiyatý belirleme
            // Örneðin Her ay yüzde 10 yada 2 ayda bir yüzde 25 gibi

            if ((j + 1) % fiyat_artisaralik == 0) {
                firmaurun[i].urunun_alisfiyati = firmaurun[i].urunun_alisfiyati * (1 + fiyat_artisorani / 200.0);
            }


            // Her ay için ürünlerin satýþ fiyatlarýný güncelliyoruz ve kar hesaplamasýný yapýyoruz
            // Satýþ fiyatý, alýþ fiyatýnýn %30 ile %50 arasýnda rastgele artýþla hesaplamak için rand fonksiyonunu kullandým
           
            double satisfiyatartisi = (rand() % 21 + 30) / 100.0;  // %30 ile %50 arasýnda bir artýþ istendiði için bu þekilde
            firmaurun[i].urunun_satisfiyati = firmaurun[i].urunun_alisfiyati * (1 + satisfiyatartisi);

            // Aylýk satýlan miktarý %60 ile %80 arasýnda  rastgele istendiði için bu þekilde hesapladým
            int min_satilanmiktar = firmaurun[i].urunun_stokmiktari * 0.6;
            int max_satilanmiktar = firmaurun[i].urunun_stokmiktari * 0.8;
            firmaurun[i].satilan_urun_miktari = min_satilanmiktar + (rand() % (max_satilanmiktar - min_satilanmiktar + 1));

            // Kalan stok miktarýný her ürün için o ayki stoktan satýlan miktarý çýkararak buldum
            firmaurun[i].urunun_stokmiktari = firmaurun[i].urunun_stokmiktari - firmaurun[i].satilan_urun_miktari;

            // her ayýn gelir hesaplamasýný her ürünün satýþ fiyatý ile o ürünün satýþ miktarý ile çarpýp buldum
            aylikgelir = (firmaurun[i].satilan_urun_miktari * firmaurun[i].urunun_satisfiyati);

            // Her ürünün kar hesabýný ürünün satýþ fiyatýndan alýþ fiyatýný çýkarýp satýlan ürün miktarý ile çarpýp buldum
            // En sonda da giderleri de çýkarýp tüm ürünlerin karýný toplayýp aylýk karý hesapladým 
            double kar = (firmaurun[i].urunun_satisfiyati - firmaurun[i].urunun_alisfiyati) * firmaurun[i].satilan_urun_miktari;
            aylikkar[j] = kar - ayliktoplamgider;


            //  Aylýk en fazla kar ve en az kar yapýlan ürünü tespit etmek için karar yapýlarýný kullandým
            if (kar > maxkar) {
                maxkar = kar;
                maxkar_urun = firmaurun[i].urunun_adi;
            }

            if (kar < minkar) {
                minkar = kar;
                minkar_urun = firmaurun[i].urunun_adi;
            }

            // Aylýk en fazla satýlan ve en az satýlan ürünü tespit etmek için karar yapýlarýný kullandým
            if (firmaurun[i].satilan_urun_miktari > maxsatilan) {
                maxsatilan = firmaurun[i].satilan_urun_miktari;
                maxsatis_urun = firmaurun[i].urunun_adi;
            }

            if (firmaurun[i].satilan_urun_miktari < minsatilan) {
                minsatilan = firmaurun[i].satilan_urun_miktari;
                minsatis_urun = firmaurun[i].urunun_adi;
            }

        }

        // Yýllýk en fazla kar ve en az kar yapýlan ürünü tespit etmek için karar yapýlarýný kullandým

        if (maxkar > yil_maxkar) {
            yil_maxkar = maxkar;
            yil_maxkar_urun = maxkar_urun;
        }
        if (minkar < yil_minkar) {
            yil_minkar = minkar;
            yil_minkar_urun = minkar_urun;
        }

        // Yýllýk en fazla satýlan ve en az satýlan ürünü tespit etmek için karar yapýlarýný kullandým

        if (maxsatilan > yil_maxsatilan) {
            yil_maxsatilan = maxsatilan;
            yil_maxsatis_urun = maxsatis_urun;
        }
        if (minsatilan < yil_minsatilan) {
            yil_minsatilan = minsatilan;
            yil_minsatis_urun = minsatis_urun;
        }

        /* Ay sonu bilgilerini yazdýrmak için for döngüsü oluþturdum Her ürünün adý ,en az kar ve en fazla kar yapýlan ürün,
              her ürünün alýþ ,satýþ fiyatlarý ve o ayki yeni stok miktarý ,O ayki toplam gelir vb.  */
       
        for (int i = 0; i < 20; ++i) {

            // Rastgele stok yenilemek için rand fonksiyonunu kullandým (satýlan ürün miktarýna göre en az %70 en fazla %100)
            int yenistok = 2 * firmaurun[i].urunun_stokmiktari +  (rand() % 71 + 30) / 100.0 * firmaurun[i].satilan_urun_miktari;
            firmaurun[i].urunun_stokmiktari = firmaurun[i].urunun_stokmiktari + yenistok;

          // Her ay için her ürünün bilgilerini yazdýrdým
           
            cout << "Ürün Adý:" << firmaurun[i].urunun_adi << endl;

            cout << "Ürünün Alýþ Fiyatý:" << firmaurun[i].urunun_alisfiyati << endl;

            cout << "Ürünün Satýþ Fiyatý:" << firmaurun[i].urunun_satisfiyati << endl;

            cout << "Bu ay satýlan miktar: " << firmaurun[i].satilan_urun_miktari << " adet" << endl;

            cout << "Yeni Stok Miktarý: " << firmaurun[i].urunun_stokmiktari << endl;

            cout << endl;
        }

        // her ay için verileri yazdýrdým 
        cout << aylar[j] << " Ayýndaki Toplam gelir: " << aylikgelir << " TL" << endl << endl;

        cout << aylar[j] << " Ayýnda en fazla kar yapýlan ürün: " << maxkar_urun << " (" << maxkar << " TL)" << endl << endl;

        cout << aylar[j] << " Ayýnda en az kar yapýlan ürün: " << minkar_urun << " (" << minkar << " TL)" << endl << endl;

        cout << aylar[j] << " Ayýnda en fazla satýlan ürün: " << maxsatis_urun << " (" << maxsatilan << " adet)" << endl << endl;

        cout << aylar[j] << " Ayýnda en az satýlan ürün: " << minsatis_urun << " (" << minsatilan << " adet)" << endl << endl;

        // Aylýk karý  her ay için yazdýrdým
        cout << aylar[j] << " Ayýnýn karý: " << aylikkar[j] << " TL" << endl << endl;
        cout << "--------------------------------------------------"<<endl;
        
    }
    // yýllýk karý hesaplamak için gerekli veri tipinde gerekli deðiþkeni oluþturdum 
    double yillikkar = 0;
    for (int a = 0; a < 12; ++a) {  // yýllýk kara 12 ayýn karýný ekleyebilmek için bir for döngüsü oluþturdum

        yillikkar += aylikkar[a];

    }

    // Yýl tamamýnda kar mý edlidi zarar mý edildiðini görmek için karar yapýsý kullanarak çýktý yazdýrdým
    if (yillikkar < 0) {
        cout << "Maalesef,bu yýl zarar ettiniz" << endl<<endl;
    }
    else {
        cout << "Tebrikler,bu yýl kar ettiniz" << endl<<endl;
    }


    // Yýl sonu verilerini verebilmek için istenilen çýktýlarý oluþturdum
    // Yýl sonu kar ürünlerin fiyatýna göredir günümüze göre düþük olabilir

    cout << "YILLIK VERÝLER" << endl<<endl;
    cout << "Yýllýk toplam kar: " << yillikkar << " TL" << endl;
    cout << "Yýlýn en fazla kar yapýlan ürünü: " << yil_maxkar_urun << " (" << yil_maxkar << " TL)" << endl;
    cout << "Yýlýn en az kar yapýlan ürünü: " << yil_minkar_urun << " (" << yil_minkar << " TL)" << endl;
    cout << "Yýlýn en fazla satýlan ürünü: " << yil_maxsatis_urun << " (" << yil_maxsatilan << " adet)" << endl;
    cout << "Yýlýn en az satýlan ürünü: " << yil_minsatis_urun << " (" << yil_minsatilan << " adet)" << endl;



    return 0;        
} 
