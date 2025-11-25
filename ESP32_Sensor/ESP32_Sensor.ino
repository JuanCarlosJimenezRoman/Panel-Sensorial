#include <esp_now.h>
#include <WiFi.h>

// ---------------- ESP-NOW ----------------
uint8_t broadcastAddress[] = {0x6C, 0xC8, 0x40, 0x8B, 0xD1, 0xD8}; // MAC corregida

typedef struct struct_message {
  char tipo[20];        // "color"
  char contenido[20];   // nombre del color
  int numero;           // número para imagen
} struct_message;

struct_message myData;

// ---------------- BOTONES Y LEDS ----------------
struct BotonColor {
  const char* nombre;
  int pinBoton;
  int pinLed;
  int archivoSonido;
};

BotonColor botones[] = {
  {"Rojo",     13,  4, 20},
  {"Azul",     12, 16, 17},
  {"Verde",    14, 17, 18},
  {"Amarillo", 27,  2, 16},
  {"Naranja",  33, 15, 19},
  {"Violeta",  32, 22, 21}
};

const int numBotones = sizeof(botones) / sizeof(botones[0]);

// ---------------- VARIABLES ESP-NOW ----------------
bool espNowListo = false;

// ---------------- CONFIGURACIÓN ----------------
void setup() {
  Serial.begin(115200);
  Serial.println("🚀 Iniciando prueba ESP-NOW con botones...");

  // Configurar pines de botones y LEDs
  for (int i = 0; i < numBotones; i++) {
    pinMode(botones[i].pinBoton, INPUT_PULLUP);
    pinMode(botones[i].pinLed, OUTPUT);
    digitalWrite(botones[i].pinLed, LOW);
    Serial.print("✅ Configurado botón: ");
    Serial.println(botones[i].nombre);
  }

  // INICIALIZAR ESP-NOW
  inicializarESP_NOW();
}

// ---------------- INICIALIZAR ESP-NOW ----------------
void inicializarESP_NOW() {
  WiFi.mode(WIFI_STA);
  
  // Obtener y mostrar MAC address
  Serial.print("📡 MAC Address Local: ");
  Serial.println(WiFi.macAddress());
  Serial.print("📡 MAC Address Destino: ");
  for(int i = 0; i < 6; i++) {
    Serial.print(broadcastAddress[i], HEX);
    if(i < 5) Serial.print(":");
  }
  Serial.println();
  
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ Error inicializando ESP-NOW");
    espNowListo = false;
    return;
  }

  // NO registrar callback para evitar problemas de compatibilidad
  // esp_now_register_send_cb(OnDataSent);

  // Configurar peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Error agregando peer ESP-NOW");
    espNowListo = false;
  } else {
    Serial.println("✅ ESP-NOW listo y peer agregado");
    espNowListo = true;
  }
}

// ---------------- FUNCIÓN ENVIAR DATOS ----------------
void enviarDatosESP_NOW(String tipo, String contenido, int numero) {
  if (!espNowListo) {
    Serial.println("⚠️  ESP-NOW no disponible");
    return;
  }
  
  // Convertir String a char array para ESP-NOW
  tipo.toCharArray(myData.tipo, 20);
  contenido.toCharArray(myData.contenido, 20);
  myData.numero = numero;
  
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  
  if (result == ESP_OK) {
    Serial.print("📡 Enviado EXITOSAMENTE: ");
    Serial.print(tipo);
    Serial.print(" - ");
    Serial.print(contenido);
    Serial.print(" - Numero: ");
    Serial.println(numero);
  } else {
    Serial.print("❌ Error enviando datos ESP-NOW, código: ");
    Serial.println(result);
  }
}

// ---------------- LOOP PRINCIPAL ----------------
void loop() {
  // ---- Lectura de botones ----
  for (int i = 0; i < numBotones; i++) {
    if (digitalRead(botones[i].pinBoton) == LOW) {
      // Encender LED del botón presionado
      digitalWrite(botones[i].pinLed, HIGH);
      
      Serial.print("🎨 Botón presionado: ");
      Serial.println(botones[i].nombre);
      
      // ENVIAR COLOR A PANTALLA TFT por ESP-NOW
      enviarDatosESP_NOW("color", botones[i].nombre, i+16);

      // Mantener LED encendido por 2 segundos
      unsigned long tiempoInicio = millis();
      while (millis() - tiempoInicio < 2000) {
        delay(10);
      }

      // Apagar LED
      digitalWrite(botones[i].pinLed, LOW);

      // Espera a que se suelte el botón para evitar múltiples lecturas
      while (digitalRead(botones[i].pinBoton) == LOW) {
        delay(10);
      }
      
      delay(100); // Pequeña pausa adicional
    }
  }
  
  delay(50); // Pequeño delay para estabilidad
}