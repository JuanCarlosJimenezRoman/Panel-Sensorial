#include <WiFi.h>
#include <esp_now.h>

// ---------------- ESP-NOW ----------------
typedef struct struct_message {
  char tipo[20];        // "ANIMAL", "COLOR", "VOLUMEN"
  char contenido[30];   // nombre del animal/color
  int numero;           // número para imagen o valor de volumen
  uint8_t r, g, b;      // Valores RGB del color
} struct_message;

struct_message receivedData;

// ---------------- ENVIAR POR SERIAL AL ARDUINO ----------------
// ---------------- ENVIAR POR SERIAL AL ARDUINO ----------------
void enviarSerial(const char* contenido) {
  Serial.println(contenido); // Envía directamente el nombre
  
  // Mensaje de depuración
  Serial.print("📤 Enviado a Arduino → ");
  Serial.println(contenido);
}

// ---------------- CALLBACK RECEPCIÓN ----------------
void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&receivedData, incomingData, sizeof(receivedData));
  
  Serial.println("===== ESP-NOW RECEIVED =====");
  Serial.print("Tipo: ");
  Serial.println(receivedData.tipo);
  Serial.print("Contenido: ");
  Serial.println(receivedData.contenido);
  Serial.println("=============================");

  // 👉 ENVIAR DIRECTAMENTE EL NOMBRE AL ARDUINO
  enviarSerial(receivedData.contenido);
}

// ---------------- INICIALIZAR ESP-NOW ----------------
void inicializarESP_NOW() {
  WiFi.mode(WIFI_STA);

  Serial.println("\n════════ ESP32 MAC ════════");
  delay(5000);
  Serial.println(WiFi.macAddress());
  Serial.println("════════════════════════════\n");
  
  if (esp_now_init() != ESP_OK) {
    Serial.println("ERROR: No se pudo iniciar ESP-NOW");
    return;
  }
  
  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("ESP-NOW Listo. Esperando datos...\n");
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);     // Serial al PC y Arduino
  delay(1000);
  
  inicializarESP_NOW();
}

// ---------------- LOOP ----------------
void loop() {
  // Nada necesario aquí
}
