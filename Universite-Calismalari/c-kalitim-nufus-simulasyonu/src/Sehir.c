#include "Sehir.h"
#include "Ilce.h"
#include <stdlib.h>

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 03.05.2026 
* * Yerleşimden kalıtım alan, hiyerarşinin en üst birimi olan ve ilçeleri yöneten, 
* 1000 nüfus eşiğinde bölünme kapasitesine sahip ana yerleşim sınıfı.
* */

// Bellek yönetimi adına hiyerarşik temizlik metodumu içten dışa olacak şekilde yazdım
void _sehirBellektenTemizle(Sehir this) {
    if (this != NULL) {
        if (this->ilceler != NULL) {
            // Şehre ait tüm ilçelerin kendi yıkıcı metotlarını döngüyle çağırdım
            for (int i = 0; i < this->ilceSayisi; i++) {
                this->ilceler[i]->bellektenTemizle(this->ilceler[i]);
            }
            // Alt nesneler silindikten sonra onları tutan dizi işaretçisini serbest bıraktım
            free(this->ilceler); 
        }
        
        // Kalıtım zincirini koparmamak için ata sınıfın bellek temizliğini de sağladım
        this->super->bellektenTemizle(this->super);
        
        // En son adımda şehir nesnesinin kendi belleğini de iade ettim
        free(this);
    }
}

//  ilçe ekleme ve bellek büyütme işlerini yaptığım metodum
void _sehirIlceEkle(Sehir this, Ilce yeniIlce) {
    if (this != NULL && yeniIlce != NULL) {
        this->ilceSayisi++;
        // Mevcut verileri kaybetmeden yeni ilçe için dinamik belleği bir birim genişlettim
        this->ilceler = (Ilce*)realloc(this->ilceler, this->ilceSayisi * sizeof(Ilce));
        // Yeni oluşturulan ilçeyi dizinin en sonuna yerleştirdim
        this->ilceler[this->ilceSayisi - 1] = yeniIlce;
    }
}

Sehir yeniSehirOlustur(char* isim, int nufus) {
    // Şehir nesnesi için heap alanında bellek ayırdım
    Sehir this = (Sehir)malloc(sizeof(struct SEHIR));
    
    // Ortak özellikleri tekrar kullanmak için ata sınıfım Yerlesim'in kurucusunu çağırdım
    this->super = yeniYerlesimOlustur(isim, nufus);
    
    // İlçe dizisi simülasyon anında ekleneceği için işaretçiyi ve sayacı başlangıçta sıfırladım
    this->ilceler = NULL; 
    this->ilceSayisi = 0;
    
    // Nesne silinirken çağrılacak yıkıcı metodumu fonksiyon göstericisine atayarak bağladım
    this->bellektenTemizle = &_sehirBellektenTemizle;

    // Nesneye ilçe ekleme metodumu fonksiyon göstericisine atayarak bağladım
    this->ilceEkle = &_sehirIlceEkle;
    
    return this;
}