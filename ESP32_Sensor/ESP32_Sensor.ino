#include <SPI.h>
#include <MFRC522.h>
#include "HardwareSerial.h"
#include "DFRobotDFPlayerMini.h"
#include <esp_now.h>
#include <WiFi.h>

// ---------------- ESP-NOW ----------------
uint8_t broadcastAddress[] = {0x44, 0x1D, 0x64, 0xFA, 0x5E, 0x30}; // MAC corregida

typedef struct struct_message {
  char tipo[20];        // "animal" o "color"
  char contenido[20];   // nombre del animal/color
  int numero;           // número para imagen
} struct_message;

struct_message myData;

// ---------------- RFID ----------------
#define RST_PIN 21
#define SS_PIN 5
MFRC522 rfid(SS_PIN, RST_PIN);

// ---------------- DFPLAYER ----------------
HardwareSerial mySerial(2);  // UART2
DFRobotDFPlayerMini myDFPlayer;

// ---------------- POTENCIÓMETRO ----------------
#define POT_PIN 34
int volumenActual = -1;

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

// ---------------- TARJETAS Y SONIDOS ----------------
const String tarjetasUID[] = {
  "1D630E05", "C394BECD", "B3DAFECD", "E31D68F4", "930F64F4",
  "B38D7BF4", "F3FD64F4", "03F9F4CD", "938A6CF4", "830978F4",
  "63D5E9CD", "E318C4CD", "D331F9CD", "83E0F7CD", "5383CACD"
};

const char* nombresAnimales[] = {
  "Vaca", "Perro", "Caballo", "Elefante", "Gallo",
  "Tigre", "Pajaro", "Cabra", "Cerdo", "Mono",
  "Piano", "Trompeta", "Guitarra", "Tambores", "Acordeon"
};

const int sonidos[] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
const int NUM_TARJETAS = 15;

// ---------------- VARIABLES ESP-NOW ----------------
bool espNowListo = false;

// ---------------- CALLBACK ESP-NOW ----------------
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("📡 Estado envio: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "✅" : "❌");
}

// ---------------- CONFIGURACIÓN ----------------
void setup() {
  Serial.begin(115200);

  // Inicializar DFPlayer PRIMERO (lo más importante)
  mySerial.begin(9600, SERIAL_8N1, 25, 26);
  Serial.println("🎵 Inicializando DFPlayer...");
  if (!myDFPlayer.begin(mySerial)) {
    Serial.println("❌ DFPlayer Mini no detectado!");
    while (1);
  }
  Serial.println("✅ DFPlayer Mini listo!");
  myDFPlayer.volume(20);

  // Inicializar RFID
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("💳 Acerca una tarjeta RFID al lector...");

  // Configurar pines
  pinMode(POT_PIN, INPUT);
  for (int i = 0; i < numBotones; i++) {
    pinMode(botones[i].pinBoton, INPUT_PULLUP);
    pinMode(botones[i].pinLed, OUTPUT);
    digitalWrite(botones[i].pinLed, LOW);
  }

  // INICIALIZAR ESP-NOW (después de todo lo crítico)
  inicializarESP_NOW();
}

// ---------------- INICIALIZAR ESP-NOW ----------------
void inicializarESP_NOW() {
  WiFi.mode(WIFI_STA);
  
  // Obtener y mostrar MAC address
  Serial.print("📡 MAC Address Local: ");
  Serial.println(WiFi.macAddress());
  
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ Error inicializando ESP-NOW");
    espNowListo = false;
    return;
  }

  // Configurar peer de forma más simple
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Error agregando peer ESP-NOW");
    Serial.println("⚠️  Funcionará sin pantalla, pero botones y RFID SÍ funcionarán");
    espNowListo = false;
  } else {
    Serial.println("✅ ESP-NOW listo y peer agregado");
    espNowListo = true;
  }
}

// ---------------- FUNCIÓN ENVIAR DATOS ----------------
void enviarDatosESP_NOW(String tipo, String contenido, int numero) {
  if (!espNowListo) {
    Serial.println("⚠️  ESP-NOW no disponible, omitiendo envío a pantalla");
    return;
  }
  
  // Convertir String a char array para ESP-NOW
  tipo.toCharArray(myData.tipo, 20);
  contenido.toCharArray(myData.contenido, 20);
  myData.numero = numero;
  
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  
  if (result == ESP_OK) {
    Serial.print("📡 Enviado: ");
    Serial.print(tipo);
    Serial.print(" - ");
    Serial.println(contenido);
  } else {
    Serial.println("❌ Error enviando datos ESP-NOW");
  }
}

// ---------------- LOOP PRINCIPAL ----------------
void loop() {
  // ---- Control de volumen con potenciómetro ----
  int lecturaPot = analogRead(POT_PIN);
  int volumenMapeado = map(lecturaPot, 0, 4095, 0, 30);
  if (volumenMapeado != volumenActual) {
    volumenActual = volumenMapeado;
    myDFPlayer.volume(volumenActual);
    Serial.print("🔊 Volumen: ");
    Serial.println(volumenActual);
  }

  // ---- Detección de tarjeta RFID ----
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String uidLeido = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      if (rfid.uid.uidByte[i] < 0x10) uidLeido += "0";
      uidLeido += String(rfid.uid.uidByte[i], HEX);
    }
    uidLeido.toUpperCase();

    Serial.print("💡 UID detectado: ");
    Serial.println(uidLeido);

    bool tarjetaEncontrada = false;
    for (int i = 0; i < NUM_TARJETAS; i++) {
      if (uidLeido == tarjetasUID[i]) {
        tarjetaEncontrada = true;
        Serial.print("🎶 Reproduciendo: ");
        Serial.println(nombresAnimales[i]);
        
        myDFPlayer.play(sonidos[i]);
        
        // ENVIAR A PANTALLA TFT (si ESP-NOW está listo)
        enviarDatosESP_NOW("animal", nombresAnimales[i], i+1);
        
        break;
      }
    }

    if (!tarjetaEncontrada) {
      Serial.println("🚫 Tarjeta no autorizada.");
    }

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    delay(1000);
  }

  // ---- Lectura de botones ----
  for (int i = 0; i < numBotones; i++) {
    if (digitalRead(botones[i].pinBoton) == LOW) {
      digitalWrite(botones[i].pinLed, HIGH);
      Serial.print("🎨 Botón presionado: ");
      Serial.println(botones[i].nombre);
      
      myDFPlayer.play(botones[i].archivoSonido);
      
      // ENVIAR COLOR A PANTALLA TFT (si ESP-NOW está listo)
      enviarDatosESP_NOW("color", botones[i].nombre, i+16);

      unsigned long tiempoInicio = millis();
      while (millis() - tiempoInicio < 2000) {
        // Anti-rebote y permitir control de volumen mientras tanto
        int lecturaPot = analogRead(POT_PIN);
        int volTemp = map(lecturaPot, 0, 4095, 0, 30);
        if (volTemp != volumenActual) {
          volumenActual = volTemp;
          myDFPlayer.volume(volumenActual);
        }
        delay(10);
      }

      digitalWrite(botones[i].pinLed, LOW);

      // Espera a que se suelte el botón para evitar múltiples lecturas
      while (digitalRead(botones[i].pinBoton) == LOW);
      delay(100);
    }
  }
}