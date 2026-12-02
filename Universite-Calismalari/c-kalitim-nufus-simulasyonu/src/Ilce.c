#include "Ilce.h"
#include "Mahalle.h"
#include <stdlib.h>

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 30.04.2026 
* * Yerleşimden kalıtım alan, bağlı mahalleleri dinamik bellekte yöneten ve 
* simülasyonun orta ölçekli yerleşim birimini temsil eden hiyerarşik yapı.
* */

// memory leak önlemek için yıkıcı metodu içten dışa hiyerarşik şekilde yaptım
void _ilceBellektenTemizle(Ilce this) {
    if (this != NULL) {
        if (this->mahalleler != NULL) {
            // Öncelikle ilçeye bağlı tüm mahallelerin kendi kendini temizlemesini sağladım
            for (int i = 0; i < this->mahalleSayisi; i++) {
                this->mahalleler[i]->bellektenTemizle(this->mahalleler[i]);
            }
            // Alt nesneler silindikten sonra mahalleleri tutan dizi işaretçisini serbest bıraktım
            free(this->mahalleler); 
        }
        
        // Kalıtım zincirini bozmamak adına ata sınıfın bellek temizliğini başlattım
        this->super->bellektenTemizle(this->super);
        
        // Son adım olarak ilçe nesnesinin kendi belleğini sisteme iade ettim
        free(this);
    }
}

// mahalle ekleme ve bellek büyütme işlerini yaptığım metodum
void _ilceMahalleEkle(Ilce this, Mahalle yeniMahalle) {
    if (this != NULL && yeniMahalle != NULL) {
        this->mahalleSayisi++;
        // Mevcut verileri kaybetmeden yeni mahalle için dinamik belleği bir birim genişlettim
        this->mahalleler = (Mahalle*)realloc(this->mahalleler, this->mahalleSayisi * sizeof(Mahalle));
        // Yeni oluşturulan mahalleyi dizinin en sonuna yerleştirdim
        this->mahalleler[this->mahalleSayisi - 1] = yeniMahalle;
    }
}

Ilce yeniIlceOlustur(char* isim, int nufus) {
    // İlçe nesnesi için heap te yer ayırdım
    Ilce this = (Ilce)malloc(sizeof(struct ILCE));
    
    // ata sınıfın kurucusunu çağırdım
    this->super = yeniYerlesimOlustur(isim, nufus);
    
// Başlangıçta mahalleler henüz atanmadığı için pointer ı ve sayacı  sıfırladım
    this->mahalleler = NULL; 
    this->mahalleSayisi = 0;
    
    // Yıkıcı metodumu nesne içindeki fonksiyon göstericisine atayarak bağlantıyı kurdum
    this->bellektenTemizle = &_ilceBellektenTemizle;

    // Nesneye mahalle ekleme metodumu fonksiyon göstericisine atayarak bağladım
    this->mahalleEkle = &_ilceMahalleEkle;
    
    return this;
}