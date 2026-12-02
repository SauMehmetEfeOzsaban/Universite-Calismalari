#include "Mahalle.h"
#include <stdlib.h>

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 27.04.2026 
* * Yerleşim yapısından kalıtım alan, içerisinde Kisi yapılarını dinamik işaretçi dizisi 
* olarak barındıran ve hiyerarşik nüfus yönetimini sağlayan yerleşim birimi.
* */

// Bellek temizliğini içten dışa hiyerarşik şekilde yapmak için metodum
void _mahalleBellektenTemizle(Mahalle this) {
    if (this != NULL) {
        if (this->kisiler != NULL) {
            // memory leak önlemek için önce mahalledeki kişilerin yıkıcı metotlarını döngüye aldım
            for (int i = 0; i < this->kisiSayisi; i++) {
                this->kisiler[i]->bellektenTemizle(this->kisiler[i]);
            }
            // Alt nesneler silindikten sonra onları tutan pointer dizisini serbest bıraktım
            free(this->kisiler); 
        }
        
        // Kişiler temizlendikten sonra kalıtım zincirini bozmamak için ata sınıfı sildim
        this->super->bellektenTemizle(this->super);
        
        // En son adımda mahalle yapısının kendi belleğini serbest bıraktım
        free(this);
    }
}

//  kişi ekleme ve bellek büyütme işlerini yaptığım fonkisyonum
void _mahalleKisiEkle(Mahalle this, Kisi yeniKisi) {
    if (this != NULL && yeniKisi != NULL) {
        this->kisiSayisi++;
        // Mevcut verileri kaybetmeden yeni kişi için dinamik belleği bir birim genişlettim
        this->kisiler = (Kisi*)realloc(this->kisiler, this->kisiSayisi * sizeof(Kisi));
        // Yeni oluşturulan kişiyi dizinin en sonuna yerleştirdim
        this->kisiler[this->kisiSayisi - 1] = yeniKisi;
    }
}

Mahalle yeniMahalleOlustur(char* isim, int nufus) {
    // Mahalle nesnesi için dinamik bellekte gereken alanı ayırdım
    Mahalle this = (Mahalle)malloc(sizeof(struct MAHALLE));
    
    // Nesne oluşurken kalıtım mantığıyla  Yerlesimsınıfının yani ata sınıfın kurucusunu çağırdım
    this->super = yeniYerlesimOlustur(isim, nufus);
    
    // dinamik diziyi ve sayacı başlangıçta sıfırladım
    this->kisiler = NULL; 
    this->kisiSayisi = 0;
    
    // Bellek yönetimi metodumu nesneye ait bir fonksiyon göstericisine atayarak bağladım
    this->bellektenTemizle = &_mahalleBellektenTemizle;

    // Nesneye kişi ekleme metodumu fonksiyon göstericisine atayarak bağladım
    this->kisiEkle = &_mahalleKisiEkle;
    
    return this;
}