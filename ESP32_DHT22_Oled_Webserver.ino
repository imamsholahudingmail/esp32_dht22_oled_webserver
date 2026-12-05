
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
