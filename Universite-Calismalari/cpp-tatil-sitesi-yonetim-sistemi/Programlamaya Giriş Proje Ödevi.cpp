


                               /****************************************************************************
                               **					        SAKARYA ÜNİVERSİTESİ
                               **				   BİLGİSAYAR VE BİLİŞİM BİLİMLERİ FAKÜLTESİ
                               **				       BİLGİSAYAR MÜHENDİSLİĞİ BÖLÜMÜ
                               **				           PROGRAMLAMAYA GİRİŞ DERSİ
                               **					         2024-2025 GÜZ DÖNEMİ
                               **
                               **				         ÖDEV NUMARASI : PROJE ÖDEVİ
                               **				         ÖĞRENCİ ADI : Mehmet Efe ÖZSABAN
                               **				         ÖĞRENCİ NUMARASI : B241210058
                               **                      DERSİN ALINDIĞI GRUP : 1.Sınıf A GRUBU
                               ****************************************************************************/



#include <iostream>   //giriş ve çıkış birimleri için
#include <fstream>  // dosya okuma yazma işlemleri için
#include <string>   //stirng sınıfını kullanmak için 
#include <iomanip>    // bazı manipülatörleri kullanabilmek için 

using namespace std;

// Mekan Sınıfını oluşturdum 
class Mekan {
protected:       // sınıfın alt sınıfları erişebilmesi için protected içine ad değişkenini string türünde atadım
    string ad;

public:
    Mekan(string ad) : ad(ad) {}    // Mekan sınıfının constructor ını oluşturdum ad parametresini alıp sınıfın ad değişkenine atar ad(ad) dışardan alınan parametreyi ad değişkenine atar

    void bilgiYazdir() const {                          // bu metod mekan adını yazdırır
        cout << "Mekan: " << ad << endl;
    }
    Mekan() {}   //parametresiz consturctor
};

//Mekan sıfının alt sınıfı olarak Fitness ve Havuz sınıflarını oluşturdum bu iki sınıfta Mekan sınıfının özelliklerini taşıyor

class Fitness : public Mekan {
public:
    Fitness(string ad) : Mekan(ad) {}    //Fitness constructor'ı Mekan sınıfının özelliklerini taşır
};

class Havuz : public Mekan {
public:
    Havuz(string ad) : Mekan(ad) {}       //Havuz constructor'ı Mekan sınıfının özelliklerini taşır
};


class Oturan {          // Oturan sınıfı oluşturdum bir dairede oturan kişilerin bilgilerini tutuyor
protected:
    string isim;            // dairede oturan kişinin ismini tutması için string türünde isim değişkeni oluşturdum 
    string daireNo;           // dairede oturan kişinin daire numarasını tutması için string türünde daireNo değişkeni oluşturdum

public:
    Oturan(const string& isim, const string& daireNo) : isim(isim), daireNo(daireNo) {}   // Oturan constructor'ı oluşturdum kişinin adı ve daire numarası parametrelerini içeriyor

    void bilgiYazdir() const {           //Oturan kişinin bilgilerini yazdırmak amacıyla bilgiYazdir metodu oluşturdum
        cout << "Oturan: " << isim << ", Daire No: " << daireNo << endl;
    }
    Oturan() {}
};

//Oturan sınıfının alt ısnıfları olan AileReisi ve Misafir sınıflarını oluşturdum bu sınıfılar Oturan sınıfının özelliklerini taşır ve aile reisi misafir ayırımı yaparlar

class AileReisi : public Oturan {
public:
    AileReisi(const string isim, const string daireNo) : Oturan(isim, daireNo) {}
};

class Misafir : public Oturan {
public:
    Misafir(const string isim, const string daireNo) : Oturan(isim, daireNo) {}
};

// Ödeme Sınıfı oluşturdum
class Odeme {
public:
    string isim;  // Ödeme yapan veya borç eklenecek kişinin ismini tutan isim değişkenini oluşturdum
    double toplamBorc; // kişinin toplam borcunu tutan toplamBorc değişkeni
    double odemeYapilan;  // ödeme yapılan tutarı tutması için odemeYapilan değişkenini oluşturdum

    Odeme(const string isim = "", double toplamBorc = 0.0, double odemeYapilan = 0.0)   // ödeme constructor'ı  değerleri başlangıç değerlerinden ( 0 ) başlattım
        : isim(isim), toplamBorc(toplamBorc), odemeYapilan(odemeYapilan) { // parametreler sırasıyla ödeme yapan kişinin ismini tutar,kişinin toplam borcunu tutar, kişinin ne kadar ödeme yaptığını tutar
    }

    static void dosyaOlustur() {  // Dosyaları oluşturmak ve ilk başta boş olarak açmak için metod oluşturdum
        ofstream odemeDosya("Odeme.txt");
        odemeDosya.close();
        ofstream havuzDosya("HavuzKul.txt");
        havuzDosya.close();
        ofstream fitnessDosya("Fitness.txt");
        fitnessDosya.close();
    }

    static void borcEkle(const string& isim, double borcarttir) {   // kişiye borç eklemek için isim ve borcarttir parametrelerini taşıyan metod
        ifstream odemeDosya("Odeme.txt");              //Odeme.txt dosyasının okuma amacıyla açtım  
        ofstream geciciDosya("Odeme_temp.txt", ios::app); //geçici dosya burda verileri güncelleştirdikten sonra verileri yazacağız ios::app modu sonuna eklemesi için
        string satir;
        bool bulundu = false;   //kişini kayıtlı olup olmadığını bulmak için bool türünde bulundu değişkeni

        while (getline(odemeDosya, satir)) {      //Odeme.txt dosyasını satır satır okuttum
            size_t pos1 = satir.find(',');      // find o satırdaki virgülün konumunu bulmak için bir fonksiyon    size_t ise büyük tam sayıları tutar
            size_t pos2 = satir.find_last_of(',');  //  find_last_of o satırdaki son virgülün konumunu bulmak için bir fonksiyon

            string dosyaIsim = satir.substr(0, pos1);   //substr find ile bulunan yerleri parçalara bölen bir fonksiyondur
            double toplamBorc = stod(satir.substr(pos1 + 1, pos2 - pos1 - 1)); //stod = değişkeni stringten double çeviren bir fonksiyondur
            double odemeYapilan = stod(satir.substr(pos2 + 1));

            if (dosyaIsim == isim) {   // karar yapısı oluşturdum eğer kişinin eskiden de borcu varsa dosyadaki isim ile girilen isim eşleşirse borç eklenir ve bulundu değişkeni true olur
                toplamBorc += borcarttir;   //borç kişinin toplam borcuna eklenir
                bulundu = true;
            }
            geciciDosya << dosyaIsim << "," << toplamBorc << "," << odemeYapilan << endl;   //geçici dosyaya borç eklenen kişinin ismi ve toplam borcu yazılır
        }

        if (!bulundu) {   // Eğer kişi bulunamazsa ismi ve borcu kaydediyoruz
            geciciDosya << isim << "," << borcarttir << ",0.0" << endl;   //bulundu false yani yanlış verirse geçici dosyaya ismi ve borcu yaz
        }

        odemeDosya.close();   //ödeme dosyasını kapatıyoruz
        geciciDosya.close(); // geçici dosyayı kapatıyoruz 

        // "Odeme.txt" dosyasını siliyoruz, çünkü güncelleme işlemini geçici dosyada yaptık
        remove("Odeme.txt");

        // Geçici dosyayı güncel dosya olduğu için isimini ana dosya olan Odeme.txt yapıyoruz
        rename("Odeme_temp.txt", "Odeme.txt");
    }

    static void odemeYap(const string& isim, double tutar) { // kişinin ödeme yapması için isim ve tutar(ödeme tutarı) parametrelerini taşıyan metod oluşturdum
        ifstream odemeDosya("Odeme.txt");  //Odeme.txt dosyasının okuma amacıyla açtım  

        // geçici dosya oluşturdum güncel verileri buna yazıp ismini ana dosya olan Odeme.txt ile değiştireceğim bu şekilde Odeme.txt güncellenecek
        ofstream geciciDosya("Odeme_temp.txt");
        string satir;
        bool bulundu = false;  //ödeme yapacak ismi bulup bulmadığının kontrolü için değişken

        while (getline(odemeDosya, satir)) {     //Odeme.txt dosasını satır satır okuttum
            size_t pos1 = satir.find(',');       // find o satırdaki virgülün konumunu bulmak için bir fonksiyondur    size_t ise büyük tam sayıları tutar
            size_t pos2 = satir.find_last_of(',');  //  find_last_of o satırdaki son virgülün konumunu bulmak için bir fonksiyondur

            string dosyaIsim = satir.substr(0, pos1); //substr find ile bulunan yerleri parçalara böler bir fonksiyondur
            double toplamBorc = stod(satir.substr(pos1 + 1, pos2 - pos1 - 1));  //stod = değişkeni stringten double çevirir bir fonksiyondur
            double odemeYapilan = stod(satir.substr(pos2 + 1));

            // karar yapısı oluşturdum dosyadaki isim ile girilen isim eşleşirse toplam borçtan ödenen tutar çıkarılır
            if (dosyaIsim == isim) {
                if (toplamBorc >= tutar) {
                    toplamBorc -= tutar;
                    odemeYapilan += tutar; // ne kadar para ödendiğini gösterebilmek için ödenen tutarı odemeYapilan değişkenine ekledim
                    bulundu = true;
                }
                else {
                    cout << "Girilen tutar toplam borçtan fazla olamaz!" << endl;    //eğer girilen para borçtan fazla ise hata mesajını verir
                }
            }
            geciciDosya << dosyaIsim << "," << toplamBorc << "," << odemeYapilan << endl;     // geçici dosyaya(güncel dosya)'ya ödeme yapan kişinin ismini, kalan borcunu ve ne kadar ödeme yaptığını yazdırdım 
        }

        odemeDosya.close();    // Odeme.txt kapattım
        geciciDosya.close(); // Geçici dosyayı kapattım

        remove("Odeme.txt");   // Eski "Odeme.txt" dosyasını sildim, çünkü güncel olmayan borç kayıtlarını tutuyordu.
        rename("Odeme_temp.txt", "Odeme.txt");  //Geçici dosyanın ismini "Odeme.txt" olarak değiştirdim. Bu dosya artık güncellenmiş borç bilgilerini içeriyor.

        if (bulundu) {   //bulundu değişkeni true ise kişi için ödeme işlemi başarıyla gerçekleşti mesajını verir
            cout << isim << " için ödeme işlemi başarıyla gerçekleşti." << endl;
        }
        else {    //bulundu değişkeni false ise Borç kaydı bulunamadı mesajını verir
            cout << "Borç kaydı bulunamadı." << endl;
        }
    }

    static bool borcKontrol(const string& isim) {  // kişinin borcu var mı yok mu kontrolü için bool türünde bir metod oluşturdum
        ifstream odemeDosya("Odeme.txt"); // Odeme.txt dosyasının okuma amacıyla açtım
        string satir;
        bool borcuVar = false;

        while (getline(odemeDosya, satir)) {   // Dosyadaki her bir satırı okuttum 
            size_t pos1 = satir.find(',');    // find o satırdaki virgülün konumunu bulmak için bir fonksiyondur  size_t ise büyük tam sayıları tutar
            size_t pos2 = satir.find_last_of(',');  //  find_last_of o satırdaki son virgülün konumunu bulmak için bir fonksiyondur 

            string dosyaIsim = satir.substr(0, pos1);     //substr find ile bulunan yerleri parçalara böler bir fonksiyondur 
            double toplamBorc = stod(satir.substr(pos1 + 1, pos2 - pos1 - 1)); //stod = değişkeni stringten double çevirir bir fonksiyondur 

            if (dosyaIsim == isim && toplamBorc > 0) {   //karar yapısı ile eğer dosaydaki isim ile girilen isim uyuşuyorsa ve toplamborc 0 dan fazla ise borcuvar true yapsın istedim
                borcuVar = true;
                break;    //eğer doğru ise bırakmasını istedim
            }
        }
        odemeDosya.close();    // Odeme.txt dosyasını kapadım
        return borcuVar;   // borcuvar'ı dondürdüm 
    }

    static void mekanKullanimi(const string& isim) {   // havuz ve fitness kullanımını kontrol amacıyla bir mekankullanımi adlı metod oluşturdum

        if (borcKontrol(isim)) {  // burda eğer borckontrol fonksiyonu o kişi için true dönerse borcu var demektir ve fitness ve havuz kullanamaz mesajı verilir
            cout << isim << " borcunu ödemediği için Fitness ve Havuz kullanamaz!" << endl;
        }
        else {   // eğer borcu yoksa fitness ve havuz kullanabilir
            cout << isim << " Fitness ve Havuzdan faydalanabilir." << endl;
        }
    }

    static void odemeSil(const string& isim) {   // ödeme sil işlemi için metod tanımladım parametresi de ismi silinecek kullancının adı
        ifstream odemeDosya("Odeme.txt");   // Odeme.txt dosyasının okuma amacıyla açtım
        ofstream geciciDosya("Odeme_temp.txt");  // geçici dosya burda verileri güncelleştirdikten sonra verileri yazacağız 
        string satir;
        bool silindi = false;   //silme işleminin başarıyla yapıldığını göstermek için bool tipinde silindi adında bir değişken oluşturdum

        while (getline(odemeDosya, satir)) { // Dosyadaki her bir satırı okuttum 
            size_t pos1 = satir.find(','); // find o satırdaki virgülün konumunu bulmak için bir manipülatördür    size_t ise büyük tam sayıları tutar
            string dosyaIsim = satir.substr(0, pos1); //substr find ile bulunan yerleri parçalara böler bir fonksiyondur

            if (dosyaIsim == isim) { //eğer dosyadaki isim ile girilen isim eşleşirse silindi true olsun
                silindi = true;
            }
            else {   //eşleşmez ise o satır eski kali ile geçici dosyaya yazılsın
                geciciDosya << satir << endl;
            }
        }

        odemeDosya.close(); //Odeme.txt dosyasını kapattım
        geciciDosya.close(); //Odeme_temp.txt (geçici dosyayı) kapattım

        remove("Odeme.txt");
        rename("Odeme_temp.txt", "Odeme.txt");  // Geçici dosyanın ismini "Odeme.txt" olarak değiştirdim. Böylece güncellenmiş dosya, eski dosyanın yerini almış oldu.


        if (silindi) {  //eğer silindi değişkeni doğru ise bu mesajı verir
            cout << isim << " adlı kişinin ödemesi silindi." << endl;
        }
        else { // silindi değişkeni yanlış ise bu mesajı verir
            cout << "Silinecek kişi bulunamadı." << endl;
        }
    }

    static void odemeDuzelt(const string& isim, double yeniOdeme) { // ödeme düzelt işlemi için bir metod oluşturdum parametreleri isim ve yeniOdeme
        ifstream odemeDosya("Odeme.txt"); // Dosyayı okuma amacıyla açtım
        ofstream geciciDosya("Odeme_temp.txt"); // Geçici dosya yazma amacıyla açtım
        string satir;
        bool bulundu = false; // Kişinin dosyada bulunup bulunmadığını kontrol ettirdim

        while (getline(odemeDosya, satir)) { // Dosyadaki her satırı okuttum
            size_t pos1 = satir.find(','); // daha düzgün gözükmesi için ilk virgülün pozisyonunu find ile buldum 
            size_t pos2 = satir.find_last_of(','); // daha düzgün gözükmesi için son virgülün pozisyonunu bul

            string dosyaIsim = satir.substr(0, pos1); //daha düzgün bir görünüme sahip olması için substr kullandım (örneğin ali,1000)
            double toplamBorc = stod(satir.substr(pos1 + 1, pos2 - pos1 - 1)); // stod string' double ile değiştiriyor
            double odemeYapilan = stod(satir.substr(pos2 + 1));

            if (dosyaIsim == isim) { // Eğer dosyadaki isim, güncellenmesi gereken isimle aynıysa
                double mevcutOdenecek = toplamBorc + odemeYapilan; // Ödenmesi gereken toplam borcu hesaplattım yani eski borça döndürdüm

                if (yeniOdeme > mevcutOdenecek) { // Yeni ödeme mevcut borçtan fazla olamaz hatasını verdirdim
                    cout << "Hata: Yeni ödeme, toplam borcu aşamaz!" << endl;
                    odemeDosya.close();
                    geciciDosya.close();
                    remove("Odeme_temp.txt"); // Geçici dosyayı temizle
                    return;
                }

                toplamBorc = mevcutOdenecek - yeniOdeme; // Toplam borcu yeniden hesaplattım
                odemeYapilan = yeniOdeme; // Ödemeyi güncelledim
                bulundu = true; // Kişinin dosyada bulundu ise true 
            }

            // Güncellenmiş veriyi geçici dosyaya yaz
            geciciDosya << dosyaIsim << "," << toplamBorc << "," << odemeYapilan << endl;
        }

        odemeDosya.close(); // Dosyaları kapattım
        geciciDosya.close();

        remove("Odeme.txt"); // Eski dosyayı sil
        rename("Odeme_temp.txt", "Odeme.txt"); // Geçici dosyayı ana dosya olan Odeme.txt olarak adlandırdım

        if (bulundu) { // Eğer kişi bulunduysa, bu mesajı gösterttim
            cout << isim << " adlı kişinin ödemesi güncellendi." << endl;
        }
        else { // Eğer kişi bulunamadıysa, hata mesajını gösterdim
            cout << "Güncellenecek kişi bulunamadı." << endl;
        }
    }

    static void borcListele() {   // borçların listeleme işlemi için gerekli işlemleri içeren bir metod oluşturdum
        ifstream odemeDosya("Odeme.txt"); // Odeme.txt dosyasının okuma amacıyla açtım
        string satir;
        cout << "\nBorc Listesi:\n";
        while (getline(odemeDosya, satir)) {  // Dosyadaki her bir satırı okuttum 
            size_t pos1 = satir.find(','); //find o satırdaki virgülün konumunu bulmak için bir manipülatördür    size_t ise büyük tam sayıları tutar
            size_t pos2 = satir.find_last_of(',');  //  find_last_of o satırdaki son virgülün konumunu bulmak için bir manipülatördür

            string dosyaIsim = satir.substr(0, pos1); //substr find ile bulunan yerleri parçalara böler bir manipülatördür
            double toplamBorc = stod(satir.substr(pos1 + 1, pos2 - pos1 - 1)); //toplamBorc kişinin toplam borcunu tutar ,stod = değişkeni stringten double çeviren bir manipülatördür

            cout << "Isim: " << dosyaIsim << ", Borç: " << toplamBorc << endl;  // kişinin ismini ve yanına  toplam borcunu yazar
        }
        odemeDosya.close(); //Odeme.txt dosyası kapatılır
    }

    static void odemeListele() {   // kişinin yaptığı ödemeleri listeleyen işlem için bir metod oluşturdum
        ifstream odemeDosya("Odeme.txt"); // Odeme.txt dosyasının okuma amacıyla açtım
        string satir;
        cout << "\nOdeme Listesi:\n";
        while (getline(odemeDosya, satir)) {  // Dosyadaki her bir satırı okuttum 
            size_t pos1 = satir.find(',');      // isim ile yaptığı ödeme arasına virgül koyabilmek için find kullandım
            size_t pos2 = satir.find_last_of(',');

            string dosyaIsim = satir.substr(0, pos1);
            double odemeYapilan = stod(satir.substr(pos2 + 1));

            cout << "Isim: " << dosyaIsim << ", Yapılan Ödeme: " << odemeYapilan << endl;      // kişinin isimi ile yanına yaptığı ödemeyi yazdırdım
        }
        odemeDosya.close(); // Odeme.txt dosyasını kapattım
    }
};


void mekanMenu() {     //Mekan menüsünü yöneten bir fonksiyon oluşturdum
    int secim;   // kullanıcının seçimini tutacak değişken oluşturdum
    do { // bir do while döngüsü oluşturdum çünkü menü seçeneklerinin kullanıcıya en az bir kez gösterilmesini istiyorum.
        cout << "\n1. Mekan Ekle\n2. Mekan Sil\n3. Mekan Düzelt\n4. Mekan Listele\n5. Ana Menüye Dön\nSeçiminizi yapınız: ";  // Menü seçeneklerini yazdırdım
        cin >> secim; // kullanıcıdan bir seçim sayısı girmesini istedim

        switch (secim) {    //switch / case yapısıyla kullanıcının seçimine göre farklı işlemler yaptırdım

        case 1: { //  kullanıcı eğer 1 girdiyse Mekan Ekle  kısmına girilir
            string ad; // eklenen mekanın adını tutan değişken
            cout << "Eklenecek mekan adı (Daire/Havuz/Fitness): ";
            cin >> ad;  // kullanıcıdan eklenecek mekanın adını istedim
            ofstream mekanDosya("Mekan.txt", ios::app); // Dosyaya ekleme yapmak için dosyayı açtım ve bunu ios::app modunda yaptım çünkü sonuna eklenmeli
            mekanDosya << ad << endl; // Mekan.txt dosyasına girilen adı (Daire/Havuz/Fitness) yazdırdım
            mekanDosya.close(); //Mekan.txt dosyasını kapattım
            break;
        }
        case 2: { //  kullanıcı eğer 2 girdiyse Mekan Sil kısmına girilir
            string silinecek;  // silinen mekan adını tutması için string türünde silinecek değişkenini atadım
            cout << "Silmek istediğiniz mekan adını giriniz: ";
            cin >> silinecek;   //kullanıcıdan silinecek mekanın adını istedim

            ifstream mekanDosya("Mekan.txt"); // Dosyayı okumak için açtım
            ofstream gecicidosya2("Mekantemp.txt");  // Silme işlemi için geçici dosya açtım
            string satir;
            bool silindi = false;   // Silme işleminin başarılı olup olmadığını kontrol etmek için değişken oluşturdum

            while (getline(mekanDosya, satir)) {  // Mekan.txt dosyasını satır satır okuttum
                if (satir == silinecek) {  // eğer girilen mekan adıyla dosyadaki (Mekan.txt) mekan adı eşleşiyorsa silindi değişkeni true olur
                    silindi = true;
                }
                else {
                    gecicidosya2 << satir << endl;    //eşleşmiyorsa geçici dosyaya yazılır 
                }
            }

            mekanDosya.close();  //Mekan.txt dosyası kapatılır
            gecicidosya2.close(); //Geçici dosya kapatılır

            remove("Mekan.txt");  //eski mekan.txt dosyası silinir
            rename("Mekantemp.txt", "Mekan.txt");   // Güncel mekan dosyasının adı Mekan.txt yapılır

            if (silindi) { // silindi true ise bu mesajı verir
                cout << silinecek << " adlı mekan başarıyla silindi." << endl;
            }
            else { // silindi false ise bu mesajı verir
                cout << "Silmek istediğiniz mekan bulunamadı." << endl;
            }
            break;
        }
        case 3: {   // kullanıcı eğer 3 girdiyse Mekan adı düzeltme kısımına gidilir
            string eskiAd, yeniAd;   //  eski ad ve yeni ad değişkenlerini oluşturdum
            cout << "Düzeltmek istediğiniz mekan adını giriniz: ";
            cin >> eskiAd;  // kullanıcıdan kullanıcının eskiden girdiği mekan adını istedim
            cout << "Yeni mekan adını giriniz: ";
            cin >> yeniAd;  // daha sonrada düzelteceği mekanın yeni adını istedim

            ifstream mekanDosya("Mekan.txt");  // Dosyayı okumak için açtım
            ofstream geciciDosyaduzelt("Mekantemp.txt");  // düzeltme işlemi için geçici dosya açtım 
            string satir;
            bool bulundu = false;  // eski adın dosyada bulunup bulunmadığı ile ilgili bool türünde bulundu değişkenini atadım

            while (getline(mekanDosya, satir)) { // Mekan.txt dosyasını satır satır okuttum
                if (satir == eskiAd) {   // eğer eski ad dosyada var ise 
                    geciciDosyaduzelt << yeniAd << endl;   // geçici dosyaya girilen yeni adı yazdırdım
                    bulundu = true;  // ve bulundu doğru oldu
                }
                else {  // eğer eski ad dosyada yok ise
                    geciciDosyaduzelt << satir << endl;     // satır olduğu gibi geçici dosyaya aktarılır
                }
            }

            mekanDosya.close();    // dosyaları kapattım
            geciciDosyaduzelt.close();

            remove("Mekan.txt");    // eski içerikli Mekan.txt dosyasını sildim
            rename("Mekantemp.txt", "Mekan.txt");   // geçici dosya artık güncel dosyam oludğu için ismini rename ile Mekan.txt yaptım

            if (bulundu) {  // eğer bulundu true ise bu mesajı verir
                cout << eskiAd << " adlı mekan " << yeniAd << " olarak güncellendi." << endl;
            }
            else {   // eğer bulundu false ise bu mesajı verir
                cout << "Düzeltmek istediğiniz mekan bulunamadı." << endl;
            }
            break;
        }
        case 4: { //  kullanıcı eğer 4 girdiyse Mekan Listele kısmına gidilir
            ifstream mekanDosya("Mekan.txt"); // Mekan.txt açtım
            string satir;

            cout << "Mevcut Mekanlar:\n";
            while (getline(mekanDosya, satir)) { //Dosyadaki her satır okuttum ve mevcut mekanların bir listesi olarak ekrana yazdırdım
                cout << "- " << satir << endl;
            }
            mekanDosya.close();  //dosyayı kapattım
            break;
        }
        case 5:  // eğer kullanıcı 5 girerse menüden çıkılır
            cout << "Mekan menüsünden çıkılıyor." << endl;
            break;
        default:   // kullanıcı 1,2,3,4,5 harici bir şey girerse bu hata mesajı verilir
            cout << "Geçersiz seçim!" << endl;
        }
    } while (secim != 5); // kullanıcının 5 girene kadar menü döngüsü devam etmesi için bir while a böyle bir koşul atadım
}


// Kişi Menüsü
void KisiMenu() {    //Kişi menüsü için bir void türünde fonksiyon oluşturdum
    int secim;
    do { // do while döngüsü oluşturdum çünkü kullanıcı işlem yaparken en az bir kere çalışmasını istedim hem de kullanıcı 5'i seçerek çıkmak istemezse çalışmaya devam etmesi için 
        cout << "\n1. Kişi Ekle\n2. Kişi Sil\n3. Kişi Listele\n4. Kişi Düzelt\n5. Ana Menüye Dön\nSeçiminizi yapınız: ";
        cin >> secim;   // kullanıcıdan 1,2,3,4,5 arasında bir seçim yapmasını istedim 

        switch (secim) { // seçime göre işlemleri switch/case ile gerçekleştirdim
        case 1: { // Kullanıcı 1 girerse Kişi Ekle kısmına gidilir
            string isim, daireNo, oturanTuru;  // kişinin ismi , daire no'su ve oturan türü(Aile reisi , Misafir) için değişken atadım
            cout << "Eklemek istediğiniz Kişi ismini giriniz: ";
            cin >> isim; // kullanıcıdan kişinin ismini girmesini istedim
            cout << "Daire numarasını giriniz: ";
            cin >> daireNo; // kullanıcıdan kişinin daire numarasını girmesini istedim

            // Kullanıcı türünü belirle
            cout << "Kişi türünü seçiniz (Aile Reisi: 1, Misafir: 2): ";
            int turSecimi;
            cin >> turSecimi; // kullanıcıdan kişinin ailereisi mi misafir mi seçimini istedim

            if (turSecimi == 1) {     //eğer kullanıcı 1 girerse 
                oturanTuru = "Aile Reisi";  // kişi aile reisi olarak kaydedilir
            }
            else if (turSecimi == 2) {   // eğer kullanıcı 2 seçerse
                oturanTuru = "Misafir";   // kişi misafir olarak kaydedilir
            }
            else {    // eğer 1 ve 2 den farklı bir sayı girilirse bu mesaj verilir
                cout << "Geçersiz seçim! Kullanıcı türü belirlenemedi." << endl;
                break;
            }

            // Dosyaya kullanıcıyı ekleme bölümü 
            ofstream dataDosya("Data.txt", ios::app);  // data.txt dosaysını ekleme modunda açtım ,ios:: app sona ekleme modudur
            dataDosya << isim << "," << daireNo << "," << oturanTuru << endl;  // ve data.txt dosyasına oturanın ismini ,daire numarasını ve oturan türünü sırayla yazdım
            dataDosya.close();  // dosyayı kapadım
            cout << "Kişi başarıyla eklendi." << endl;   // ve bu mesajı verdirdim
            break;
        }
        case 2: { // Kullanıcı 2 girerse Kişi Sil kısımına gider
            string silinecek;
            cout << "Silmek istediğiniz kişinin ismini giriniz: ";
            cin >> silinecek;  // kullanıcıdan kaydı silinecek kişinin ismini istedim

            ifstream dataDosya("Data.txt");   // dosyayı verileri okumak için açtım
            ofstream geciciDosya_kisisilme("Datatemp.txt"); // Data.txt dosyasını güncelleyebilmek için geçici bir dosya oluşturdum
            string satir;
            bool silindi = false; //silindi değişkeni, silme işleminin başarılı olup olmadığını kontrol etmek için kullandım

            while (getline(dataDosya, satir)) {  //Dosyadaki her satır okuttum
                size_t pos = satir.find(',');   //find ,  ve substr 'ı virgül ile ayrıştırılması için kullandım pos ise bunlar için bir değişken
                string isim = satir.substr(0, pos);

                if (isim == silinecek) { // dosyadaki isim ile silinecek isim uyuşuyor ise silindi true olur
                    silindi = true;
                }
                else {  // kişi uyuşmuyorsa satır geçiçi dosyaya yazılmaz yani eski satır aynen dosyada kalır
                    geciciDosya_kisisilme << satir << endl;
                }
            }

            dataDosya.close(); // dosyaları kapadım 
            geciciDosya_kisisilme.close();

            remove("Data.txt");   // eski data.txt dosyasını siliyorum çünkü şuan güncel dosya geçici dosya
            rename("Datatemp.txt", "Data.txt");  // geçici dosyanın ismini ana dosya olan Data.txt yapıyorum

            if (silindi) {   // eğer silindi true ise bu mesaj verilir
                cout << silinecek << " adlı kişi başarıyla silindi." << endl;
            }
            else {   //silindi false ise bu mesaj verilir
                cout << "Silmek istediğiniz kişi bulunamadı." << endl;
            }
            break;
        }
        case 3: { // eğer kullanıcı 3 girerse Kişi Listele kısmına gidilir
            ifstream dataDosya("Data.txt"); // dosyayı okumak amaçlı açtım
            string satir;

            cout << "Mevcut Kullanıcılar:\n";
            while (getline(dataDosya, satir)) {   // dosyayı satır satır okuttum
                size_t pos1 = satir.find(',');    // kişinin ismi daire no'su ve oturan türü karışmaması için find ve substr kullandım
                size_t pos2 = satir.find_last_of(',');   // pos1 ve pos2 de onların bir değişkeni

                string isim = satir.substr(0, pos1);
                string daireNo = satir.substr(pos1 + 1, pos2 - pos1 - 1);
                string kullaniciTuru = satir.substr(pos2 + 1);

                // Kişinin sırsıyla ismini ,daire numarasını ve oturan türünü yazdırdım
                cout << "- İsim: " << setw(15) << left << isim // düzgün gözükmesi için setw ile 15 karakterlik boşluk verdim ve left ile de metni sol tarafa hizaladım 
                    << " | Daire No: " << daireNo
                    << " | Kişi Türü: " << kullaniciTuru << endl;
            }
            dataDosya.close(); // dosyayı kapadım
            break;
        }
        case 4: { // kullanıcı 4'ü seçerse Kişi Düzelt bölümüne gidilir 

            //Kullanıcıdan sırasıyla oturanın eski ismini , yeni ismini , ve yeni daire numarasını istedim 
            string eskiIsim, yeniIsim, yeniDaireNo, yeniOturanTuru;
            cout << "Düzeltmek istediğiniz kişinin ismini giriniz: ";
            cin >> eskiIsim;
            cout << "Yeni isim giriniz: ";
            cin >> yeniIsim;
            cout << "Yeni daire numarasını giriniz: ";
            cin >> yeniDaireNo;

            // kullanıcıdan oturanın yeni oturan türünü belirlemesini istedim
            cout << "Yeni kişi türünü seçiniz (Aile Reisi: 1, Misafir: 2): ";
            int turSecimi;
            cin >> turSecimi;

            if (turSecimi == 1) {    //kullanıcı 1 seçerse aile reisi olarak kaydedilir
                yeniOturanTuru = "Aile Reisi";
            }
            else if (turSecimi == 2) {  // kullanıcı 2 seçerse misafir olarak kaydedilir
                yeniOturanTuru = "Misafir";
            }
            else { // 1 veya 2 seçilmemesi halinde bu mesaj verilir
                cout << "Geçersiz seçim! Kişi türü belirlenemedi." << endl;
                break;
            }

            ifstream dataDosya("Data.txt");   // Data.txt dosyasını okumak için açtım
            ofstream geciciDosya_kisiduzelt("Datatemp.txt");  // eski dosyayı güncelleyebilmek için yeni bir geçici dosya oluşturdum
            string satir;
            bool bulundu = false;   // kişinin dosyada olup olmadığının kontrolü için bool türünde bir değişken oluşturdum

            while (getline(dataDosya, satir)) {  //dosyayı satır satır okuttum
                size_t pos = satir.find(',');   // düzgün bir görüntü için virgül ile ayırma işlemini find ve substr kullanarak yaptım
                string isim = satir.substr(0, pos);

                if (isim == eskiIsim) { // dosyada eski isim ile girilen yeni isim eşleşirse geçici dosyaya yeni isim ile yeni daire numarası ve oturan türü yazılır
                    geciciDosya_kisiduzelt << yeniIsim << "," << yeniDaireNo << "," << yeniOturanTuru << endl;
                    bulundu = true;
                }
                else {  // eşleşme yok ise satırı eski hali ile geçici dosyaya aktardım
                    geciciDosya_kisiduzelt << satir << endl;
                }
            }

            dataDosya.close();   // Dosyaları kapattım
            geciciDosya_kisiduzelt.close();

            remove("Data.txt");   //eski dosyayı sildim
            rename("Datatemp.txt", "Data.txt");  // geçici dosya artık güncel dosya olduğu için onun ismini Data.txt dosyası yaptım

            if (bulundu) {  // bulundu true ise bu mesajı verir
                cout << eskiIsim << " kişisi güncellendi." << endl;
            }
            else { // bulundu false ise bu mesajı verir
                cout << "Düzeltmek istediğiniz  kişi bulunamadı." << endl;
            }
            break;
        }
        case 5:  // kullanıcı 5'i seçerse menüden çıkılır
            cout << "Oturan menüsünden çıkılıyor." << endl;
            break;
        default:   //1,2,3,4,5 harici bir şey girilirse geçersiz seçim uyarısı verilir
            cout << "Geçersiz seçim!" << endl;
        }
    } while (secim != 5); // 5 giilene kadar çalışması için while'a böyle bir koşul atadım
}


void havuzVeFitnessKayit(const string& isim, const string& mekan, bool borcuVar) {  // oturanın Havuz ve fitness kontrolü için bu fonksiyonu oluşturdum 
    string dosyaAdi;
    if (mekan == "Havuz") {  // seçilen mekan havuz ise Havuzkul.txt dosyasına yazılır
        dosyaAdi = "HavuzKul.txt";
    }
    else {   // eğer fitness girildiyse Fitness.txt Dosyasına yazılır
        dosyaAdi = "Fitness.txt";
    }
    ofstream mekanDosya(dosyaAdi, ios::app);   // Dosyayı (HavuzKul veya Fitness) ios::app ekleme modunda açtım

    if (borcuVar) { //Eğer ödeme menüsündeki borcu var true ise bu mesaj verilir ve dosyaya yazılır
        mekanDosya << isim << " - " << mekan << " kullandırılmadı (Borç mevcut).\n";
        cout << isim << " borcu olduğu için " << mekan << " kullanamaz." << endl;
    }
    else { // eğer borcuvar false ise bu mesaj verilir ve dosayaya yazılır
        mekanDosya << isim << " - " << mekan << " kullandırıldı.\n";
        cout << isim << " " << mekan << " kullanabilir." << endl;
    }

    mekanDosya.close();  //dosyayı kapadım
}

void havuzVeFitnessMenu() {       //Havuz ve Fitness menüsü için bir fonksiyon oluşturdum
    int secim;
    do {
        cout << "\n1. Fitness Kullanımı\n2. Havuz Kullanımı\n3. Ana Menüye Dön\nSeçiminizi yapınız: ";
        cin >> secim;   // kullanıcıdan 1,2,3 seçmesini istedim
        string isim;

        switch (secim) {
        case 1:
        case 2: {  // 2 yi seçerse 
            // kısa if else karar yapısı ile 1 seçilirse fitness seçilmezse havuz kısmına gidilir
            cout << (secim == 1 ? "Fitness" : "Havuz") << " kullanacak kişinin ismini giriniz: ";
            cin >> isim;   //kullanıcıda fitneess ve havuz kullanımı için kişinin ismini istedim 

            bool borcuVar = Odeme::borcKontrol(isim);  //Kullanıcının ismini Odeme sınıfındaki borcKontrol fonksiyonuna gönderdim
            //havuz ve kayıt fonksiyonuna göre hangi kısım seçildiyse (havuz,fitness) kullanıcını ismi gönderilir ve dosyaya yazdırılır
            havuzVeFitnessKayit(isim, secim == 1 ? "Fitness" : "Havuz", borcuVar);
            break;
        }
        case 3: // 3 seçilirse menüden çıkılır
            cout << "Çıkılıyor..." << endl;
            break;
        default:  //1,2,3 harici seçimlerde hata verir
            cout << "Geçersiz seçim!" << endl;
        }
    } while (secim != 3);   //do while ın koşulu 3 şeçilmedikçe dön olarak belirledim
}

// Ana Menü
int main() {  //Başlangıç fonksiyonu
    setlocale(LC_ALL, "Turkish");  //Türkçe harfler için komut
    int secim;
    Odeme::dosyaOlustur();   // Ödeme sınıfından dosya oluşturma fonksiyonunu çağırdım

    do {   // Ana menü için seçim yaparken çıkış yapana kadar döndürmesi için bir do while döngüsü oluşturdum
        cout << "\n1. Mekan Menü\n2. Oturan Menü\n3. Ödeme ve Borç Menü\n4. Havuz ve Fitness Kullanımı Menü\n5. Çıkış\nSeçiminizi yapınız: ";
        cin >> secim;   // kullanıcıdan hangi menüye girmek istiyorsa seçsin diye 1-5 arası bir seçim istedim

        switch (secim) {  // bu seçim değişkenine göre menü işlemleri için switch/case yapısı oluşturdum
        case 1:  // 1 seçilirse mekan menüsü fonksiyonu çağrılır ve oradaki mekan ekle ,mekan sil, mekan düzelt, mekan listele ve çık işlemleri yapılır
            mekanMenu();
            break;
        case 2:// 2 seçilirse Kişi(Oturan) Menü fonksiyonu çağrılır ve o işlemler yapılır
            KisiMenu();
            break;
        case 3:  // 3 seçilirse Ödeme menüsüne gidilir
            int odemeSecim;
            do {
                cout << "\n1. Borç Ekle\n2. Ödeme Yap\n3. Borç Durumunu Kontrol Et\n4. Ödeme Sil\n5. Ödeme Düzelt\n6. Borç Listele\n7. Ödeme Listele\n8. Ana Menüye Dön\nSeçiminizi yapınız: ";
                cin >> odemeSecim;  // kullanıcı hangi işlemi isterse onu seçer

                string isim;
                double tutar;

                switch (odemeSecim) {   // Ödeme işlemleri için bir switch/case yapısı oluşturdum
                case 1:   // kullanıcı 1 seçerse borç ekle kısmına gidilir ve kullanıcıya borç eklenecek kişi ve borç tutarı sorulur
                    cout << "Borç eklemek istediğiniz kişinin ismini giriniz: ";
                    cin >> isim;
                    cout << "Eklenecek tutarı giriniz: ";
                    cin >> tutar;
                    Odeme::borcEkle(isim, tutar);    // ödeme sınıfına gidilerek borcekle gonksiyonu çalışır
                    break;

                case 2:   // kullanıcı 2 seçerse ödeme yapan kişinin ismi ve ödeme tutarı kullanıcı tarafından girilir  
                    cout << "Ödeme yapmak istediğiniz kişinin ismini giriniz: ";
                    cin >> isim;
                    cout << "Ödenecek tutarı giriniz: ";
                    cin >> tutar;
                    Odeme::odemeYap(isim, tutar); //ve ödeme sınıfından odemeyap fonksiyonu çağrılır
                    break;

                case 3: // kullanıcı 3 seçerse kullanıcıdan borç durumu kontrol edilecek isim istenir 
                    cout << "Borç durumu kontrol etmek istediğiniz kişinin ismini giriniz: ";
                    cin >> isim;
                    if (Odeme::borcKontrol(isim)) {     //eğer ödeme seınıfındaki borç kontrol fonksiyonu true dondürürse borcu var olarak gözükür
                        cout << isim << " borcu var." << endl;
                    }
                    else {  // false döndürürse borcu yok gözükür
                        cout << isim << " borcu yok." << endl;
                    }
                    break;

                case 4:   // Kullanıcıdan ödemesinin silinmesi istenen kişiyi istedim 
                    cout << " Ödemesini silmek istediğiniz kişinin ismini giriniz: ";
                    cin >> isim;
                    Odeme::odemeSil(isim);  // Ödeme sınıfından ödeme sil fonksiyonu çağrılır
                    break;

                case 5: // kullanıcı 5 seçerse Ödemesi düzeltilecek kişi ismi istenir ve yeni ödeme istenir
                    cout << " Ödemesi Düzeltilecek istediğiniz kişinin ismini giriniz: ";
                    cin >> isim;
                    cout << "Yeni Ödeme miktarını giriniz: ";
                    cin >> tutar;
                    Odeme::odemeDuzelt(isim, tutar);  // Ödeme sınıfından odemeDuzelt fonksiyonu çağrılır
                    break;
                case 6:  // Kullanıcı 6 seçerse Ödeme sınıfından borclistele fonksiyonu çağrılır
                    Odeme::borcListele();
                    break;
                case 7:  // Kullanıcı 7 seçerse Ödeme sınıfından odemelistele fonksiyonu çağrılır
                    Odeme::odemeListele();
                    break;
                case 8: // Kullanıcı 8 seçerse Ödeme menüsünden çıkılır
                    cout << "Ödeme menüsünden çıkılıyor." << endl;
                    break;
                default:  // eğer 1-8 arası bir sayı seçilmeyip başka bir komut girilirse bu hata mesajını verir
                    cout << "Geçersiz seçim!" << endl;
                }
            } while (odemeSecim != 8); // while'ın komutunu da 8 seçene kadar döndürmesi için bu şekilde yaptım
            break;

        case 4:  // Eğer ana menüde 4 seçilirse havuz ve fitness fonksiyonu çalıştırılır ve içindeki işlemler yapılır
            havuzVeFitnessMenu();
            break;

        case 5: // kullanıcı ana menüde 5 seçerse programdan çıkılır
            cout << "Çıkılıyor..." << endl;
            break;
        default: //1-5 arası seçim olmaz ise farklı komut girilirse hata mesajını verdirttim
            cout << "Geçersiz seçim!" << endl;
        }
    } while (secim != 5); //Ana menünün do while döngüsündeki while komutunu da 5 seçilmediği sürece döndürmesi için bu şekilde yaptım

    return 0;
}
