#include <MCUFRIEND_kbv.h>
#include <SD.h>
#include <SPI.h>

MCUFRIEND_kbv tft;
#define SD_CS 10

// ===============================
//    TABLA DE IMÁGENES POR NOMBRE
// ===============================
const char* imagenes[] = {
  "/vaca.bmp",     // "vaca"
  "/perro.bmp",    // "perro" 
  "/caballo.bmp",  // "caballo"
  "/elefante.bmp", // "elefante"
  "/gallo.bmp",    // "gallo"
  "/tigre.bmp",    // "tigre"
  "/pajaro.bmp",   // "pajaro"
  "/cabra.bmp",    // "cabra"
  "/cerdo.bmp",    // "cerdo"
  "/mono.bmp",     // "mono"
  "/piano.bmp",    // "piano"
  "/trompeta.bmp", // "trompeta"
  "/guitarra.bmp", // "guitarra"
  "/tambores.bmp", // "tambores"
  "/acordeon.bmp", // "acordeon"
  "/rojo.bmp",     // "rojo"
  "/azul.bmp",     // "azul"
  "/verde.bmp",    // "verde"
  "/amarillo.bmp", // "amarillo"
  "/naranja.bmp",  // "naranja"
  "/violeta.bmp"   // "violeta"
};

// ===============================
//    TABLA DE CORRESPONDENCIAS
// ===============================
struct ComandoImagen {
  const char* comando;
  int indice;
};

ComandoImagen correspondencias[] = {
  {"vaca", 0},
  {"perro", 1},
  {"caballo", 2},
  {"elefante", 3},
  {"gallo", 4},
  {"tigre", 5},
  {"pajaro", 6},
  {"cabra", 7},
  {"cerdo", 8},
  {"mono", 9},
  {"piano", 10},
  {"trompeta", 11},
  {"guitarra", 12},
  {"tambores", 13},
  {"acordeon", 14},
  {"rojo", 15},
  {"azul", 16},
  {"verde", 17},
  {"amarillo", 18},
  {"naranja", 19},
  {"violeta", 20}
};

const int totalCorrespondencias = 21;

void setup() {
  Serial.begin(9600);

  // Inicializar TFT
  uint16_t ID = tft.readID();
  if (ID == 0xD3D3) ID = 0x9481;
  tft.begin(ID);
  tft.setRotation(1);
  tft.fillScreen(0x0000);

  // Inicializar SD
  if (!SD.begin(SD_CS)) {
    mostrarError("SD NO DETECTADA");
    while (1);
  }

  mostrarBMP("/imagen1.bmp"); // Imagen inicial
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    // Mostrar en monitor serial lo que se recibe
    Serial.print(">> Recibido: ");
    Serial.println(cmd);
    
    procesarComando(cmd);
  }
}

// ===============================
//    PROCESAR COMANDOS POR TEXTO
// ===============================
void procesarComando(String cmd) {
  // Buscar en la tabla de correspondencias
  for (int i = 0; i < totalCorrespondencias; i++) {
    if (cmd.equalsIgnoreCase(correspondencias[i].comando)) {
      int indice = correspondencias[i].indice;
      mostrarBMP(imagenes[indice]);
      
      Serial.print(">> Mostrando: ");
      Serial.println(imagenes[indice]);
      return;
    }
  }
  
  // Si no se encuentra, mostrar mensaje
  Serial.print(">> Comando no reconocido: ");
  Serial.println(cmd);
}

// ===============================
//    MOSTRAR BMP (sin cambios)
// ===============================
void mostrarBMP(const char *filename) {
  File bmpFile = SD.open(filename);
  if (!bmpFile) {
    Serial.print(">> Error abriendo: ");
    Serial.println(filename);
    return;
  }

  // Leer cabecera
  if (bmpFile.read() != 'B' || bmpFile.read() != 'M') {
    bmpFile.close();
    return;
  }

  bmpFile.seek(10);
  uint32_t offset = leer32(bmpFile);
  bmpFile.seek(18);
  int bmpWidth = leer32(bmpFile);
  int bmpHeight = leer32(bmpFile);
  
  bmpFile.seek(28);
  if (leer16(bmpFile) != 24) {
    bmpFile.close();
    return;
  }

  bmpFile.seek(offset);

  // Mostrar imagen
  tft.setAddrWindow(0, 0, bmpWidth - 1, bmpHeight - 1);
  
  for (int y = bmpHeight - 1; y >= 0; y--) {
    for (int x = 0; x < bmpWidth; x++) {
      uint8_t b = bmpFile.read();
      uint8_t g = bmpFile.read();
      uint8_t r = bmpFile.read();
      
      uint16_t color = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
      tft.pushColors(&color, 1, (x == 0 && y == (bmpHeight - 1)));
    }
  }

  bmpFile.close();
}

// ===============================
//    FUNCIONES AUXILIARES
// ===============================
uint16_t leer16(File &f) {
  return f.read() | (f.read() << 8);
}

uint32_t leer32(File &f) {
  return f.read() | (f.read() << 8) | (f.read() << 16) | (f.read() << 24);
}

void mostrarError(const char* mensaje) {
  tft.setCursor(10, 20);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.print(mensaje);
}