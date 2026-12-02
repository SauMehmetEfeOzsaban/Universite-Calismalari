#ifndef KISI_H
#define KISI_H

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 24.04.2026 
* * Bireylerin isim, yaş ve statik bir sayaç üzerinden atanan benzersiz ID 
* bilgilerini kapsülleyen ve yaşlandırma işlemlerini yürüten sınıf yapısı.
* */

// struct ismini her seferinde yazmamak için tip tanımı oluşturdum
typedef struct KISI* Kisi;

struct KISI {
    // her kişi nin eşsiz id sini tutacak değişken 
    int id;               
    
    // İsimleri dinamik bellekten çekeceğim için pointer kullandım
    char* isimSoyisim;    
    
    // kişilerin yaşını tutan değişken
    int yas;              
    
    
    // kişiyi yaşlandıracak fonksiyonu  pointer olarak bu yapının içine bağladım
    void (*yasiIlerlet)(Kisi); 
    
  
    // bellekte sızıntı kalmaması için yıkıcı metodum
    void (*bellektenTemizle)(Kisi);
};

// Yeni bir kişi nesnesi oluşturup bellekte yer ayıracak kurucu  metodum
Kisi yeniKisiOlustur(char* isimSoyisim, int yas);

#endif