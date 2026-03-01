// ============================================
// U1A5 - Seguidor de línea
// ESP32 + Serial USB
// Envía 2 sensores IR analógicos por USB
// ============================================
#include <Arduino.h>

// ── Pines de los sensores ───────────────────
#define PIN_S1 32
#define PIN_S2 35

// ── Variables ───────────────────────────────
unsigned long t_ms    = 0;
unsigned long lastMsg = 0;
const int INTERVALO   = 200; // 5 Hz (cumple requisito ≥2 Hz)

void setup() {
  Serial.begin(115200);
  delay(1000);
}

void loop() {
  unsigned long ahora = millis();
  if (ahora - lastMsg >= INTERVALO) {
    lastMsg = ahora;
    t_ms    = ahora;
    int s1 = analogRead(PIN_S1);
    int s2 = analogRead(PIN_S2);

    // Formato JSON: {"t":123456,"s1":1500,"s2":3800}
    Serial.print("{\"t\":");
    Serial.print(t_ms);
    Serial.print(",\"s1\":");
    Serial.print(s1);
    Serial.print(",\"s2\":");
    Serial.print(s2);
    Serial.println("}");
  }
}