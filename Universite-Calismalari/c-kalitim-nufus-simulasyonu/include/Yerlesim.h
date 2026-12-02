#ifndef YERLESIM_H
#define YERLESIM_H

/** * * @author Mehmet Efe ÖZSABAN mehmet.ozsaban@ogr.sakarya.edu.tr B241210058
* @since 22.04.2026 
* * Simülasyon hiyerarşisindeki Şehir, İlçe ve Mahalle yapıları için ortak özellikleri
* barındıran ve kalıtım  altyapısını sağlayan ata sınıf. 
* */

// sürekli struct kullanmamak adına tip tanımım
typedef struct YERLESIM* Yerlesim;


// bu yapı kalıtım benzetimi için kurduğum Sehir, Ilce ve Mahalle yapilari icin ata sınıf görevini üstleniyor
struct YERLESIM {
 // isimleri tutan dinamik dizim ( isim uzunlukları değişebildiği için dinamik tanımladım)
    char* isim;
    
    // Hiyerarşideki tüm alt sınıfların ortaklaşa kullanacağı nüfus bilgisini tutan değişken
    int nufus;
    
    // yerleşim sınıfının kendi ayırdığı belleği serbest bırakması için metodum
    void (*bellektenTemizle)(Yerlesim);
};

// Alt sınıflar (Şehir  İlçe vs) tarafından kalıtım yoluyla çağrılacak temel kurucu metodum.
Yerlesim yeniYerlesimOlustur(char* isim, int nufus);

#endif