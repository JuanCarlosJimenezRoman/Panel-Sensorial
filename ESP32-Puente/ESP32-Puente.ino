#include <WiFi.h>
#include <esp_now.h>

// ---------------- ESP-NOW ----------------
typedef struct struct_message {
  char tipo[20];        
  char contenido[30];   
  int numero;           
} struct_message;

struct_message receivedData;

// ---------------- CALLBACK RECEPCIÓN ----------------
void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&receivedData, incomingData, sizeof(receivedData));
  
  // Enviar SOLO el nombre del color/animal al Arduino
  Serial.println(receivedData.contenido);
}

// ---------------- INICIALIZAR ESP-NOW ----------------
void inicializarESP_NOW() {
  WiFi.mode(WIFI_STA);
  
  if (esp_now_init() != ESP_OK) {
    return;
  }
  
  esp_now_register_recv_cb(OnDataRecv);
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);     // Serial para Arduino
  delay(1000);
  
  inicializarESP_NOW();
}
  
// ---------------- LOOP ----------------
void loop() {
  // Nada necesario
}