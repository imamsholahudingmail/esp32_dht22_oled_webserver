Berikut program **ESP32 + DHT22 + OLED 0.96 inci + Access Point Web Server**. Program ini memungkinkan ESP32 membuat jaringan WiFi sendiri (Access Point), sehingga HP atau laptop dapat terhubung langsung untuk memantau suhu dan kelembaban melalui browser tanpa router atau koneksi internet.

## **1. Komponen dan konfigurasi pin**

| Komponen  | Pin Komponen | Pin ESP32 |
| --------- | ------------ | --------- |
| DHT22     | VCC          | 3V3       |
| DHT22     | DATA         | GPIO 14   |
| DHT22     | GND          | GND       |
| OLED 0.96 | VCC          | 3V3       |
| OLED 0.96 | GND          | GND       |
| OLED 0.96 | SDA          | GPIO 21   |
| OLED 0.96 | SCL          | GPIO 22   |

[สอน Wokwi บทที่ 5 ESP32 อ่านค่าเซนเซอร์ DHT22 แสดงผลจอ OLED 0.96" | by Narin Damnuy (KruRin) | Medium](https://images.openai.com/static-rsc-4/dNajJOf5_NMMaMZPnEFkoVmsJN8vYSmqjccmlqMhP4kGlJM1DIeT_NMureDNHpxRlspGYd5DEMTQsupewST3xtNmNiLB9tmZGz7nvWU4trZFDn_3ckHaBhro3SGtryo2EvcXZ1QutavSYp6TAHlXFM3v2kSbmNVQVBm9NhTyc-w?purpose=inline)

[medium.com](https://medium.com/%40KruRin/%E0%B8%AA%E0%B8%AD%E0%B8%99-wokwi-%E0%B8%9A%E0%B8%97%E0%B8%97%E0%B8%B5%E0%B9%88-5-esp32-%E0%B8%AD%E0%B9%88%E0%B8%B2%E0%B8%99%E0%B8%84%E0%B9%88%E0%B8%B2%E0%B9%80%E0%B8%8B%E0%B8%99%E0%B9%80%E0%B8%8B%E0%B8%AD%E0%B8%A3%E0%B9%8C-dht22-%E0%B9%81%E0%B8%AA%E0%B8%94%E0%B8%87%E0%B8%9C%E0%B8%A5%E0%B8%88%E0%B8%AD-oled-0-96-4c6540830e05?utm_source=chatgpt.com)

## **2. Library yang digunakan**

Instal melalui Arduino IDE Library Manager:

1. Adafruit GFX Library
2. Adafruit SSD1306
3. DHT sensor library by Adafruit
4. Adafruit Unified Sensor

Library WiFi dan WebServer sudah tersedia pada board ESP32.

## **3. Kode program ESP32**

Fitur program:

- ESP32 membuat Access Point WiFi.
- Web Server menampilkan suhu dan kelembaban.
- OLED menampilkan suhu dan kelembaban.
- Data diperbarui otomatis setiap 2 detik.
- Web Server dapat diakses melalui HP atau laptop.

```

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ===============================
// KONFIGURASI WIFI ACCESS POINT
// ===============================

const char* ssid = "ESP32_MONITORING";
const char* password = "12345678";

// Membuat Web Server port 80
WebServer server(80);

// ===============================
// KONFIGURASI OLED
// ===============================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ===============================
// KONFIGURASI SENSOR DHT22
// ===============================

#define DHTPIN 14
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Variabel sensor
float suhu = 0;
float kelembaban = 0;

// ===============================
// MEMBACA SENSOR
// ===============================

void bacaSensor() {

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h)) {
    suhu = t;
    kelembaban = h;
  }

}

// ===============================
// TAMPILAN OLED
// ===============================

void tampilOLED() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  // Judul
  display.setTextSize(1);
  display.setCursor(10, 0);
  display.println("MONITORING IoT");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  // Suhu
  display.setCursor(5, 19);
  display.println("SUHU");

  display.setTextSize(2);
  display.setCursor(5, 29);
  display.print(suhu, 1);
  display.print(" C");

  // Kelembaban
  display.setTextSize(1);
  display.setCursor(5, 52);
  display.print("Humidity: ");
  display.print(kelembaban, 1);
  display.print(" %");

  display.display();

}

// ===============================
// HALAMAN WEB SERVER
// ===============================

void handleRoot() {

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Monitoring Suhu ESP32</title>

    <style>
      body {
        font-family: Arial;
        background: #eaf2f8;
        text-align: center;
        margin: 0;
      }

      .header {
        background: #1565c0;
        color: white;
        padding: 20px;
      }

      .container {
        display: flex;
        justify-content: center;
        flex-wrap: wrap;
        gap: 20px;
        margin: 30px 10px;
      }

      .card {
        background: white;
        width: 230px;
        padding: 25px;
        border-radius: 15px;
        box-shadow: 0 3px 10px #aaa;
      }

      .value {
        font-size: 42px;
        font-weight: bold;
        color: #1565c0;
      }

      .label {
        font-size: 20px;
        color: #555;
      }

      .footer {
        margin-top: 30px;
        color: #555;
      }
    </style>
  </head>

  <body>

    <div class="header">
      <h2>MONITORING LINGKUNGAN</h2>
      <p>ESP32 + DHT22 + OLED</p>
    </div>

    <div class="container">

      <div class="card">
        <div class="label">SUHU</div>
        <p class="value">
          <span id="suhu">--</span> &deg;C
        </p>
      </div>

      <div class="card">
        <div class="label">KELEMBABAN</div>
        <p class="value">
          <span id="hum">--</span> %
        </p>
      </div>

    </div>

    <div class="footer">
      <p>ESP32 ACCESS POINT WEB SERVER</p>
      <p>Data diperbarui setiap 2 detik</p>
    </div>

    <script>

      function updateData() {

        fetch('/data')
        .then(response => response.json())
        .then(data => {

          document.getElementById("suhu").innerHTML =
            data.suhu;

          document.getElementById("hum").innerHTML =
            data.kelembaban;

        })
        .catch(error => console.log(error));

      }

      updateData();
      setInterval(updateData, 2000);

    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);

}

// ===============================
// DATA SENSOR KE WEB
// ===============================

void handleData() {

  String json = "{";

  json += "\"suhu\":" + String(suhu, 1) + ",";
  json += "\"kelembaban\":" + String(kelembaban, 1);

  json += "}";

  server.send(200, "application/json", json);

}

// ===============================
// SETUP
// ===============================

void setup() {

  Serial.begin(115200);

  // Inisialisasi DHT22
  dht.begin();

  // Inisialisasi OLED
  Wire.begin(21, 22);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED tidak ditemukan!");

    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 20);
  display.println("ESP32 STARTING...");
  display.display();

  // Membuat Access Point
  WiFi.mode(WIFI_AP);

  WiFi.softAP(ssid, password);

  // Menampilkan IP Address
  IPAddress IP = WiFi.softAPIP();

  Serial.println();
  Serial.println("ACCESS POINT AKTIF");
  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Password: ");
  Serial.println(password);

  Serial.print("IP Address: ");
  Serial.println(IP);

  // Konfigurasi Web Server
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Web Server Aktif!");

  delay(2000);

}

// ===============================
// LOOP
// ===============================

void loop() {

  server.handleClient();

  static unsigned long waktuBaca = 0;

  if (millis() - waktuBaca >= 2000) {

    waktuBaca = millis();

    bacaSensor();

    tampilOLED();

    Serial.print("Suhu: ");
    Serial.print(suhu);
    Serial.print(" C | Kelembaban: ");
    Serial.print(kelembaban);
    Serial.println(" %");

  }

}

```

## **4. Cara mengakses Web Server**

Setelah program di-upload ke ESP32, lakukan langkah berikut:

1. **Upload program ke ESP32**

   Hubungkan ESP32 ke komputer menggunakan kabel USB dan upload program melalui Arduino IDE.
2. **Hubungkan HP atau laptop ke WiFi ESP32**

   **ESP32_MONITORING**

   Password WiFi

   `12345678`
3. **Buka browser**

   Masukkan alamat IP berikut:
   # **192.168.4.1**
   &#x20;Salin
4. **Monitoring suhu dan kelembaban**

   Browser akan menampilkan data suhu dan kelembaban yang diperbarui otomatis setiap 2 detik.

## **5. Contoh tampilan Web Server**

# **MONITORING LINGKUNGAN**

ESP32 + DHT22 + OLED

# **29.5 °C**

**SUHU**

# **75.2 %**

**KELEMBABAN**

ESP32 ACCESS POINT AKTIF

Ilustrasi tampilan halaman Web Server.

## **6. Alur kerja sistem**

<img width="534" height="448" alt="image" src="https://github.com/user-attachments/assets/e80d0646-8762-4203-afed-c48ad55d69df" />


**Catatan penting:**

- OLED menggunakan alamat I2C `0x3C`. Jika tidak tampil, periksa alamat I2C modul.
- DHT22 memiliki interval pembacaan minimal sekitar 2 detik.
- HP/laptop harus tetap terhubung ke WiFi ESP32 ketika membuka halaman monitoring.
- Access Point ini tidak membutuhkan internet maupun router tambahan.

Program ini cocok dijadikan praktikum **IoT kelas X SMK**, karena siswa dapat mempelajari sensor input, komunikasi WiFi Access Point, Web Server, dan visualisasi data secara bersamaan.
