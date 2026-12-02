package veriuretici;

import com.github.javafaker.Faker;
import java.io.FileWriter;
import java.io.IOException;

public class Main {

    public static void main(String[] args) {
        Faker faker = new Faker();
        
        // 10.000 adet rastgele kisi verisi uretimini sağladığım kısım
        try (FileWriter kisiYazici = new FileWriter("kisiler.txt")) {
            for (int i = 0; i < 10000; i++) {
                String ad = faker.name().firstName();
                String soyad = faker.name().lastName();
                
                kisiYazici.write(ad + " " + soyad + "\n"); 
            }
        } catch (IOException e) {
            System.err.println("Kisi verileri yazilirken bir hata olustu: " + e.getMessage());
        }

        // 2.000 adet rastgele yerlesim yeri verisi uretimi yaptığım kısım
        try (FileWriter yerlesimYazici = new FileWriter("yerlesimler.txt")) {
            for (int i = 0; i < 2000; i++) {
                String sehirAdi = faker.address().cityName();
                yerlesimYazici.write(sehirAdi + "\n");
            }
        } catch (IOException e) {
            System.err.println("Yerlesim verileri yazilirken bir hata olustu: " + e.getMessage());
        }
    }
}