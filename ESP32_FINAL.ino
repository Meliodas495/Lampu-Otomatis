#define BLYNK_TEMPLATE_ID "TMPL6Ww7_ECII"
#define BLYNK_TEMPLATE_NAME "RASPBERRY PI PICO 2W LAMPU OTOMATIS"
#define BLYNK_AUTH_TOKEN    "4tqZDs6DeW6jGTru3_TF3C9xrP8P7dJZ"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// ===== PIN ESP32 (GANTI DOANG) =====
#define PIR_PIN    4
#define LED_PIN    2
#define RELAY_PIN  5

char ssid[] = "Punya pajar";
char pass[] = "12345678";

bool manualMode = false;
bool emailSent  = false;

unsigned long lastMotion  = 0;
unsigned long relayOnTime = 0;

const unsigned long HOLD_TIME  = 10000; // lampu mati otomatis
const unsigned long EMAIL_TIME = 10000; // 10 detik kirim email

// ================= BUTTON MANUAL =================
BLYNK_WRITE(V7)
{
  if (param.asInt())
  {
    manualMode = true;              // aktifkan mode paksa
    digitalWrite(RELAY_PIN, LOW);   // MATI PAKSA (SAMA PERSIS)
    emailSent = false;
  }
  else
  {
    manualMode = false;             // kembali ke mode otomatis
  }
}

// ================= SETUP =================
void setup()
{
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);     // SAMA PERSIS
  digitalWrite(LED_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// ================= LOOP =================
void loop()
{
  Blynk.run();

  int pir = digitalRead(PIR_PIN);

  // LED fisik indikator PIR
  digitalWrite(LED_PIN, pir);

  // ===== INDIKATOR BLYNK =====
  Blynk.virtualWrite(V5, pir);                     // indikator PIR
  Blynk.virtualWrite(V6, digitalRead(RELAY_PIN)); // indikator LED/Relay

  if (!manualMode)
  {
    // ===== GERAKAN TERDETEKSI =====
    if (pir)
    {
      if (!digitalRead(RELAY_PIN))
      {
        relayOnTime = millis(); // pertama kali nyala
        emailSent = false;
      }

      digitalWrite(RELAY_PIN, HIGH); // SAMA PERSIS
      lastMotion = millis();
    }

    // ===== MATI OTOMATIS =====
    if (digitalRead(RELAY_PIN) && millis() - lastMotion > HOLD_TIME)
    {
      digitalWrite(RELAY_PIN, LOW);
      emailSent = false;
    }
  }

  // ===== EMAIL JIKA NYALA LAMA =====
  if (digitalRead(RELAY_PIN) &&
      !emailSent &&
      millis() - relayOnTime >= EMAIL_TIME)
  {
    Blynk.logEvent(
      "lamp_on_long",
      "Lampu menyala lebih dari 10 detik. Periksa kondisi ruangan."
    );

    emailSent = true;
  }
}
