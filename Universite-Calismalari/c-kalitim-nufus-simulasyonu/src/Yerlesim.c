#include "Yerlesim.h"
#include <stdlib.h>
#include <string.h>

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 22.04.2026 
* * Simülasyon hiyerarşisindeki Şehir, İlçe ve Mahalle yapıları için ortak özellikleri 
* barındıran ve kalıtım benzetimi altyapısını sağlayan temel ata sınıf.
* */

// Dışarıdan doğrudan erişimi engelleyen yıkıcı metodum
void _yerlesimBellektenTemizle(Yerlesim this) {
    if (this != NULL) {
        if (this->isim != NULL) {
            // Dinamik karakter dizisinde sızıntı olmaması için önce ismi bellekten sildim.
            free(this->isim); 
        }
        // İsim silindikten sonra nesnenin kendini bellekten güvenle temizlemesini sağladım.
        free(this);           
    }
}

Yerlesim yeniYerlesimOlustur(char* isim, int nufus) {
    //  yerleşim sınıfı nesnesi için heapte yer ayırdım
    Yerlesim this = (Yerlesim)malloc(sizeof(struct YERLESIM));
    
    this->nufus = nufus;
    
    // İsim verisini saklamak için kelime uzunluğu kadar bellekte yer ayırdım
    this->isim = (char*)malloc(strlen(isim) + 1);
    
    // Ayırdığım bellek alanına parametre olarak gelen ismi kopyaladım
    strcpy(this->isim, isim);
    
    // belleği temizleme işlemini fonksiyon göstericisine bağladım
    this->bellektenTemizle = &_yerlesimBellektenTemizle;
    
    return this;
}