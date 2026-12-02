#include "Oyun.h"
#include <time.h>   // time() fonksiyonu için eklendi
#include <stdlib.h> // srand() fonksiyonu için eklendi

/** * * @author Mehmet Efe ÖZSABAN - B241210058 - mehmet.ozsaban@ogr.sakarya.edu.tr
* @since 07.05.2026 
* * Programın giriş noktası; Oyun nesnesinin oluşturulması ve 
* simülasyon sürecinin başlatıldığı ana kontrol dosyası.
* */

int main() {
    // Yaş atamalarının her çalışmada farklı olması için rastgelelik için kullandım
    srand(time(NULL));
    
    // Tüm sistemi yönetecek ana oyun nesnemi dinamik bellekte oluşturarak başlattım
    Oyun simulasyon = yeniOyunOlustur();
    
    //  tüm  süreçleri oyun nesnesine devrettim
    simulasyon->baslat(simulasyon);
    
    // memory leak önlemek için son olarak tüm belleği zincirleme olarak temizledim
    simulasyon->bellektenTemizle(simulasyon);
    
    return 0;
}

