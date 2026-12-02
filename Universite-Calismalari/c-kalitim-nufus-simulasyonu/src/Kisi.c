#include "Kisi.h"
#include <stdlib.h>
#include <string.h>


/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 24.04.2026 
* * Bireylerin isim, yaş ve statik bir sayaç üzerinden atanan benzersiz ID 
* bilgilerini kapsülleyen ve yaşlandırma işlemlerini yürüten sınıf yapısı.
* */

// eşsiz ID için sağlamak için statik bir sayaç değişkeni tanımladım
static int globalKisiID = 1; 

// Her tur sonunda yaşı artırmak için metodum
void _kisiYasiIlerlet(Kisi this) {
    if (this != NULL) {
        this->yas++;
    }
}

// memory leak önlemek adına önce ismi sonra nesneyi serbest bıraktım
void _kisiBellektenTemizle(Kisi this) {
    if (this != NULL) {
        if (this->isimSoyisim != NULL) {
            free(this->isimSoyisim);
        }
        free(this);
    }
}

Kisi yeniKisiOlustur(char* isimSoyisim, int yas) {
    // Kişi nesnemi dinamik olarak oluşturdum
    Kisi this = (Kisi)malloc(sizeof(struct KISI));
    
    // eşsiz bir ID atayıp sayacı bir sonraki nesne için artırdım
    this->id = globalKisiID++; 
    this->yas = yas;
    
    // İsme tam yetecek kadar bellek ayırıp kopyalama işlemiyle güvenliği sağladım
    this->isimSoyisim = (char*)malloc(strlen(isimSoyisim) + 1);
    strcpy(this->isimSoyisim, isimSoyisim);
    
    // Nesne yönelimli yapıyı simüle etmek için metotları fonksiyon göstericilerine bağladım
    this->yasiIlerlet = &_kisiYasiIlerlet;
    this->bellektenTemizle = &_kisiBellektenTemizle;
    
    return this;
}