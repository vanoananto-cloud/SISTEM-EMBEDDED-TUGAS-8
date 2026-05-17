/**
 * ESP32 Dual LCD I2C Control
 * Program untuk mengontrol dua LCD 16x2 I2C pada shared bus
 * 
 * Spesifikasi:
 * - LCD 1: Alamat I2C 0x27 (LCD Master)
 * - LCD 2: Alamat I2C 0x3F (LCD Slave)
 * - Shared Bus: SDA = GPIO 21, SCL = GPIO 22
 * - Menampilkan counter sederhana yang bertambah setiap detik
 */

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

/* ---- Konfigurasi Pin I2C ----
 * Pin SDA (Serial Data) digunakan untuk transmisi data bidirectional
 * Pin SCL (Serial Clock) digunakan untuk sinkronisasi komunikasi
 * Alamat I2C memungkinkan dua perangkat berbeda pada bus yang sama
 */
#define SDA_PIN 21    // GPIO 21 - Serial Data line
#define SCL_PIN 22    // GPIO 22 - Serial Clock line

/* ---- Alamat I2C Kedua LCD ----
 * Pada shared bus I2C, setiap perangkat memiliki alamat unik
 * LCD Master menggunakan alamat 0x27
 * LCD Slave menggunakan alamat 0x3F
 * Dengan alamat berbeda, ESP32 dapat mengakses keduanya secara terpisah
 */
#define LCD1_ADDRESS 0x27  // Alamat LCD Master (baris pertama)
#define LCD2_ADDRESS 0x3F  // Alamat LCD Slave (baris kedua)

#define LCD_COLUMNS 16     // Jumlah kolom LCD
#define LCD_ROWS 2         // Jumlah baris LCD

// Inisialisasi objek LiquidCrystal_I2C untuk kedua LCD
// Konstruktor: LiquidCrystal_I2C(address, columns, rows)
LiquidCrystal_I2C lcd1(LCD1_ADDRESS, LCD_COLUMNS, LCD_ROWS);  // LCD Master
LiquidCrystal_I2C lcd2(LCD2_ADDRESS, LCD_COLUMNS, LCD_ROWS);  // LCD Slave

// Variabel counter untuk menampilkan nilai yang bertambah
unsigned long counter = 0;
unsigned long lastUpdateTime = 0;

/**
 * setup()
 * Fungsi inisialisasi yang dijalankan sekali saat ESP32 boot
 * - Inisialisasi komunikasi serial untuk debugging
 * - Inisialisasi bus I2C dengan pin SDA dan SCL
 * - Inisialisasi kedua LCD
 * - Tampilkan pesan awal pada kedua LCD
 */
void setup() {
  // Inisialisasi Serial untuk debugging (baud rate 115200)
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n\n=== ESP32 Dual LCD I2C Control ===");
  
  // Inisialisasi bus I2C dengan pin yang telah ditentukan
  // Wire.begin(SDA, SCL) - Menggunakan I2C default (Wire instance)
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("I2C Bus initialized on GPIO 21 (SDA) and GPIO 22 (SCL)");
  
  // Inisialisasi LCD Master (0x27)
  Serial.println("Initializing LCD Master at address 0x27...");
  lcd1.init();                    // Inisialisasi LCD 1
  lcd1.backlight();               // Nyalakan backlight
  lcd1.print("LCD Master");        // Tampilkan identitas
  Serial.println("LCD Master initialized and displaying message");
  
  // Delay sebentar untuk terlihat
  delay(2000);
  
  // Inisialisasi LCD Slave (0x3F)
  Serial.println("Initializing LCD Slave at address 0x3F...");
  lcd2.init();                    // Inisialisasi LCD 2
  lcd2.backlight();               // Nyalakan backlight
  lcd2.print("LCD Slave");         // Tampilkan identitas
  Serial.println("LCD Slave initialized and displaying message");
  
  // Delay sebentar untuk terlihat
  delay(2000);
  
  // Clear layar dan siapkan untuk menampilkan counter
  lcd1.clear();
  lcd2.clear();
  
  // Tampilkan label awal
  lcd1.setCursor(0, 0);
  lcd1.print("Counter:");
  lcd1.setCursor(0, 1);
  lcd1.print("Value: ");
  
  lcd2.setCursor(0, 0);
  lcd2.print("Counter:");
  lcd2.setCursor(0, 1);
  lcd2.print("Value: ");
  
  Serial.println("Setup complete! Starting counter...\n");
  lastUpdateTime = millis();
}

/**
 * loop()
 * Fungsi utama yang berjalan secara berulang
 * - Update counter setiap 1 detik
 * - Tampilkan nilai counter di kedua LCD secara bersamaan (shared bus)
 * - Menampilkan nilai counter di Serial untuk verifikasi
 */
void loop() {
  unsigned long currentTime = millis();
  
  // Check apakah 1 detik telah berlalu (1000 milliseconds)
  if (currentTime - lastUpdateTime >= 1000) {
    lastUpdateTime = currentTime;
    
    // Increment counter
    counter++;
    
    // Update LCD 1 (Master) - Menampilkan nilai counter di baris kedua
    lcd1.setCursor(7, 1);           // Set cursor ke kolom 7, baris 1 (baris kedua)
    lcd1.print("       ");           // Clear area dengan spasi
    lcd1.setCursor(7, 1);           // Kembali ke posisi
    lcd1.print(counter);            // Tampilkan nilai counter
    
    // Update LCD 2 (Slave) - Menampilkan nilai counter di baris kedua
    // Ini membuktikan bahwa shared bus I2C bekerja dengan baik
    lcd2.setCursor(7, 1);           // Set cursor ke kolom 7, baris 1 (baris kedua)
    lcd2.print("       ");           // Clear area dengan spasi
    lcd2.setCursor(7, 1);           // Kembali ke posisi
    lcd2.print(counter);            // Tampilkan nilai counter
    
    // Print ke Serial untuk debugging
    Serial.print("Counter: ");
    Serial.println(counter);
    Serial.println("-> Both LCD updated simultaneously (Shared Bus working!)");
  }
  
  // Small delay untuk mengurangi beban CPU
  delay(100);
}
