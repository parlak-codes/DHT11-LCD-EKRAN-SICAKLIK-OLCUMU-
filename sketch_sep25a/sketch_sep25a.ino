/*Bu projemizde DHT-11 sıcaklık sensörü sayesinde 
ortamdaki sıcaklık ve nem değerlerini ölçüyoruz. Ölçtüğümüz değerleri 
16x2 LCD ekranımıza yazdırıp değerleri görebiliyoruz.
*/

//GitHub: https://github.com/parlak-codes
//LinkedIn: https://www.linkedin.com/in/mehmet-ali-parlak-a55a7a321/
//E-Mail: mehmetaliprlk06@gmail.com 

#include <LiquidCrystal.h>         // LCD ekran kütüphanemiz
#include <DHT.h>                   // DHT sensörünün kütüphanesi
 
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);    // LCD pin ayarları: RS, E, D4, D5, D6, D7

// DHT ayarları
#define DHTPIN 8           // Digital pwm pin 8
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {

  lcd.begin(16, 2);                // 16x2 LCD başlat
  dht.begin();                     // DHT başlat
  lcd.print("Sicaklik Olcucu");    // Sistem başlayınca LCD ekrana "Sıcaklık Olcucu" yazdır.
  delay(2000);                     // 2 saniye bekleme süresi
  lcd.clear();                     // LCD ekranı temizler
}

void loop() {

  float sicaklik = dht.readTemperature();   // Sıcaklık değerini oku
  float nem = dht.readHumidity();           // Nem değerini oku

  if (isnan(sicaklik) || isnan(nem)) {      // Eğer sıcaklık ve nem değeri okunmazsa,
    lcd.setCursor(0, 0);                    // LCD 0,0 aralığı
    lcd.print("DHT Hatasi!");               // "DHT HATASI" yazdır
    return;                                 // Döngüyü tekrarla
  }

  lcd.setCursor(0, 0);                      // LCD 0,0 aralığı
  lcd.print("Sicaklik: ");                  // Sıcaklık değerini yazdır
  lcd.print(sicaklik);                      
  lcd.print((char)223);                     // Derece sembolü
  lcd.print("C");

  lcd.setCursor(0, 1);                      // LCD 0,1 aralığı
  lcd.print("Nem: ");                       // Nem değerini yazdır
  lcd.print(nem);
  lcd.print("%");

  delay(2000);                              // Son olarak sistem için 2 saniye bekleme süresi
}
