# Tavuk Çiftliği Simülasyonu (C++ / OOP)

Nesne yönelimli programlama (OOP) prensipleriyle geliştirilmiş, bir tavuk çiftliğinin günlük üretim, yem stoğu ve mali durumunu takip eden C++ konsol simülasyonu.

## Öne Çıkan Özellikler
- **Sınıf Mimarisi:** Bireysel davranışlar (`yumurtla`, `yemYe`, `kesimZamani`) için `Tavuk` sınıfı; toplu yönetim ve mali hesaplamalar için `Çiftlik` sınıfı.
- **Dinamik Üretim & Stok Yönetimi:** Günlük rastgele yumurta üretimi (0–2) ve yem tüketimi (100–120g), stok azaldığında otomatik yem alımı.
- **Verimlilik & İflas Kontrolü:** Toplam 100 yumurtayı geçen veya üst üste 3 gün yumurtlamayan tavukların yenilenmesi; sermaye sıfırın altına düştüğünde simülasyonun iflasla sonlanması.
- **Tablo Formatında Raporlama:** `<iomanip>` kullanılarak günlük gelir, gider ve stok verilerinin düzenli çıktısı.