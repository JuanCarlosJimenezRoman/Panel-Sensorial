#include <SPI.h>
#include <MFRC522.h>
#include "HardwareSerial.h"
#include "DFRobotDFPlayerMini.h"
#include <esp_now.h>
#include <WiFi.h>

// ---------------- ESP-NOW ----------------
uint8_t broadcastAddress[] = {0x6C, 0xC8, 0x40, 0x8B, 0XD1, 0xD8};

typedef struct struct_message {
  char tipo[30];
  char contenido[30];
  int numero;
} struct_message;

struct_message myData;

// ---------------- RFID ----------------
#define RST_PIN 21
#define SS_PIN 5
MFRC522 rfid(SS_PIN, RST_PIN);

// ---------------- DFPLAYER ----------------
HardwareSerial mySerial(2);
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
  {"Rojo",     13,  4, 51},
  {"Azul",     12, 16, 52},
  {"Verde",    14, 17, 53},
  {"Amarillo", 27,  2, 54},
  {"Naranja",  33, 15, 55},
  {"Violeta",  32, 22, 56}
};

const int numBotones = sizeof(botones) / sizeof(botones[0]);

// ---------------- TARJETAS Y SONIDOS ----------------
const String tarjetasUID[] = {
  "1D630E05", "C394BECD", "B3DAFECD", "E31D68F4", "930F64F4",
  "B38D7BF4", "F3FD64F4", "03F9F4CD", "938A6CF4", "830978F4",
  "B34B4ABE", "63717FBE", "23B181BE", "533B77BE", "533586BE",
  "23CA4DBE", "031FE9CD", "1376F7CD", "C339FECD", "136070BE",
  "430FC8CD", "E3F969BE", "832C83BE", "930769BE", "9383F2CD",
  "23FDEBCD", "6376F1CD", "03CDD2CD", "43D876BE", "C3CB79BE",
  "935167BE", "534F67BE", "B3C879BE", "2397FDCD", "938B78BE",
  "63D5E9CD", "E318C4CD", "D331F9CD", "83E0F7CD", "5383CACD",
  "43F186BE", "536F73BE", "435E95BD", "73E97EBE", "F3CB5CBE",
  "53A44CBE", "C34B46BE", "B3A9E9CD", "F35474F4", "B3DF80BE"
};

const char* nombresAnimales[] = {
  "Vaca", "Perro", "Caballo", "Elefante", "Gallo",
  "Tigre", "Pajaro", "Cabra", "Cerdo", "Mono",
  "Gato", "Oveja", "Gallina", "Pato", "Ganso",
  "Toro", "Leon", "Lobo", "Zorro", "Aguila",
  "Buho", "Rana", "Delfin", "Pinguino", "Gorila",
  "GuitarraAcustica", "Violin", "Saxofon", "Bateria", "Trombon",
  "Clarinete", "Ukelele", "Arpa", "Banjo", "Marimba",
  "Piano", "Trompeta", "GuitarraElectrica", "Tambores", "Acordeon",
  "Xilofono", "Bongos", "Congas", "Armonica", "Tuba",
  "Flauta", "BajoElectrico", "Violonchelo", "Maracas", "Pandero"
};

const int sonidos[] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56};
const int NUM_TARJETAS = 56;

// ---------------- VARIABLES ESP-NOW ----------------
bool espNowListo = false;

// ---------------- VARIABLES DE CONTROL ----------------
bool dfplayerListo = false;
unsigned long ultimaReproduccion = 0;
const unsigned long DELAY_MINIMO_REPRODUCCION = 500; // ms entre reproducciones

// ---------------- CALLBACK ESP-NOW ----------------
void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  Serial.print("📡 Estado envio: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "✅" : "❌");
}

// ---------------- FUNCIÓN PARA REINICIAR DFPLAYER ----------------
bool reiniciarDFPlayer() {
  Serial.println("🔄 Reiniciando DFPlayer...");
  
  myDFPlayer.reset();
  delay(2000); // Esperar a que el módulo se reinicie completamente
  
  if (!myDFPlayer.begin(mySerial)) {
    Serial.println("❌ Error reiniciando DFPlayer");
    return false;
  }
  
  delay(100);
  myDFPlayer.volume(20);
  delay(50);
  myDFPlayer.EQ(DFPLAYER_EQ_NORMAL);
  delay(50);
  myDFPlayer.outputDevice(DFPLAYER_DEVICE_SD);
  delay(50);
  
  Serial.println("✅ DFPlayer reiniciado correctamente");
  return true;
}

// ---------------- CONFIGURACIÓN ----------------
void setup() {
  Serial.begin(115200);
  delay(1000); // Esperar estabilización del puerto serie
  
  Serial.println("\n\n🚀 Iniciando sistema...");

  // Configurar pines ANTES de inicializar periféricos
  pinMode(POT_PIN, INPUT);
  for (int i = 0; i < numBotones; i++) {
    pinMode(botones[i].pinBoton, INPUT_PULLUP);
    pinMode(botones[i].pinLed, OUTPUT);
    digitalWrite(botones[i].pinLed, LOW);
  }

  // Inicializar DFPlayer con reintentos
  mySerial.begin(9600, SERIAL_8N1, 25, 26);
  delay(500); // Dar tiempo al puerto serial
  
  Serial.println("🎵 Inicializando DFPlayer...");
  
  int intentos = 0;
  dfplayerListo = false;
  
  while (!dfplayerListo && intentos < 5) {
    intentos++;
    Serial.print("Intento ");
    Serial.print(intentos);
    Serial.println("/5");
    
    if (myDFPlayer.begin(mySerial)) {
      dfplayerListo = true;
      Serial.println("✅ DFPlayer Mini listo!");
      
      delay(100);
      myDFPlayer.volume(20);
      delay(50);
      myDFPlayer.EQ(DFPLAYER_EQ_NORMAL);
      delay(50);
      myDFPlayer.outputDevice(DFPLAYER_DEVICE_SD);
      delay(50);
      
      // Verificar que hay archivos
      int numArchivos = myDFPlayer.readFileCounts();
      Serial.print("📁 Archivos en SD: ");
      Serial.println(numArchivos);
      
      if (numArchivos <= 0) {
        Serial.println("⚠️  No se detectaron archivos en la SD");
      }
      
    } else {
      Serial.println("❌ Intento fallido, esperando...");
      delay(1000);
    }
  }
  
  if (!dfplayerListo) {
    Serial.println("❌ DFPlayer Mini no pudo inicializarse!");
    Serial.println("⚠️  Verifica:");
    Serial.println("   - Tarjeta SD insertada");
    Serial.println("   - Archivos MP3 en carpeta /mp3/");
    Serial.println("   - Conexiones TX/RX correctas");
  }

  // Inicializar SPI para RFID
  SPI.begin();
  delay(100);
  
  // Inicializar RFID
  rfid.PCD_Init();
  delay(100);
  
  // Verificar versión del RFID
  byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
  Serial.print("💳 RFID Versión: 0x");
  Serial.println(version, HEX);
  
  if (version == 0x00 || version == 0xFF) {
    Serial.println("⚠️  RFID no detectado correctamente");
  } else {
    Serial.println("✅ RFID listo");
  }
  
  Serial.println("💳 Acerca una tarjeta RFID al lector...");

  // INICIALIZAR ESP-NOW al final
  delay(500);
  inicializarESP_NOW();
  
  Serial.println("\n✅ Sistema inicializado completamente\n");
}

// ---------------- INICIALIZAR ESP-NOW ----------------
void inicializarESP_NOW() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(); // Asegurar que WiFi está desconectado
  delay(100);
  
  Serial.print("📡 MAC Address Local: ");
  Serial.println(WiFi.macAddress());
  
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ Error inicializando ESP-NOW");
    espNowListo = false;
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Error agregando peer ESP-NOW");
    Serial.println("⚠️  Funcionará sin pantalla");
    espNowListo = false;
  } else {
    Serial.println("✅ ESP-NOW listo");
    espNowListo = true;
  }
}

// ---------------- FUNCIÓN ENVIAR DATOS ----------------
void enviarDatosESP_NOW(String tipo, String contenido, int numero) {
  if (!espNowListo) return;
  
  tipo.toCharArray(myData.tipo, sizeof(myData.tipo));
  contenido.toCharArray(myData.contenido, sizeof(myData.contenido));
  myData.numero = numero;
  
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  
  if (result == ESP_OK) {
    Serial.print("📡 Enviado: ");
    Serial.print(tipo);
    Serial.print(" - ");
    Serial.println(contenido);
  }
}

// ---------------- FUNCIÓN PARA REPRODUCIR AUDIO ----------------
bool reproducirAudio(int numeroArchivo) {
  if (!dfplayerListo) {
    Serial.println("⚠️  DFPlayer no está listo");
    return false;
  }
  
  // Evitar reproducciones muy rápidas
  unsigned long tiempoActual = millis();
  if (tiempoActual - ultimaReproduccion < DELAY_MINIMO_REPRODUCCION) {
    Serial.println("⏳ Esperando antes de reproducir...");
    return false;
  }
  
  myDFPlayer.play(numeroArchivo);
  ultimaReproduccion = tiempoActual;
  
  delay(50); // Pequeña pausa para estabilizar
  
  // Verificar estado del DFPlayer
  if (myDFPlayer.available()) {
    uint8_t type = myDFPlayer.readType();
    if (type == DFPlayerError) {
      Serial.println("⚠️  Error en DFPlayer, intentando reiniciar...");
      dfplayerListo = reiniciarDFPlayer();
      return false;
    }
  }
  
  return true;
}

// ---------------- LOOP PRINCIPAL ----------------
void loop() {
  // Verificar estado del DFPlayer periódicamente
  if (myDFPlayer.available()) {
    uint8_t type = myDFPlayer.readType();
    int value = myDFPlayer.read();
    
    if (type == DFPlayerError) {
      Serial.print("❌ Error DFPlayer: ");
      Serial.println(value);
      
      // Intentar reiniciar en caso de error
      dfplayerListo = reiniciarDFPlayer();
    }
  }

  // ---- Control de volumen con potenciómetro ----
  int lecturaPot = analogRead(POT_PIN);
  int volumenMapeado = map(lecturaPot, 0, 4095, 0, 30);
  
  if (abs(volumenMapeado - volumenActual) > 1) { // Filtro para evitar cambios mínimos
    volumenActual = volumenMapeado;
    if (dfplayerListo) {
      myDFPlayer.volume(volumenActual);
      Serial.print("🔊 Volumen: ");
      Serial.println(volumenActual);
    }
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
        
        if (reproducirAudio(sonidos[i])) {
          enviarDatosESP_NOW("animal", nombresAnimales[i], i+1);
        }
        
        break;
      }
    }

    if (!tarjetaEncontrada) {
      Serial.println("🚫 Tarjeta no autorizada.");
    }

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    delay(800); // Delay para evitar lecturas múltiples
  }

  // ---- Lectura de botones ----
  for (int i = 0; i < numBotones; i++) {
    if (digitalRead(botones[i].pinBoton) == LOW) {
      digitalWrite(botones[i].pinLed, HIGH);
      Serial.print("🎨 Botón presionado: ");
      Serial.println(botones[i].nombre);
      
      if (reproducirAudio(botones[i].archivoSonido)) {
        enviarDatosESP_NOW("color", botones[i].nombre, i+16);
      }

      unsigned long tiempoInicio = millis();
      while (millis() - tiempoInicio < 2000) {
        int lecturaPot = analogRead(POT_PIN);
        int volTemp = map(lecturaPot, 0, 4095, 0, 30);
        if (abs(volTemp - volumenActual) > 1 && dfplayerListo) {
          volumenActual = volTemp;
          myDFPlayer.volume(volumenActual);
        }
        delay(10);
      }

      digitalWrite(botones[i].pinLed, LOW);
      while (digitalRead(botones[i].pinBoton) == LOW);
      delay(100);
    }
  }
}