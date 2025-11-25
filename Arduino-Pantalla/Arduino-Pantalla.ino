#include <MCUFRIEND_kbv.h>
#include <SD.h>
#include <SPI.h>

MCUFRIEND_kbv tft;
#define SD_CS 10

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
  Serial.println(">> Sistema listo. Esperando comandos...");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    Serial.print(">> Recibido: ");
    Serial.println(cmd);
    
    mostrarImagenSegunComando(cmd);
  }
}

// ===============================
//    SWITCH-CASE SIMPLE
// ===============================
void mostrarImagenSegunComando(String comando) {
  comando.toLowerCase(); // Convertir a minúsculas
  
  if (comando == "vaca") {
    mostrarBMP("/vaca.bmp");
  }
  else if (comando == "perro") {
    mostrarBMP("/perro.bmp");
  }
  else if (comando == "caballo") {
    mostrarBMP("/caballo.bmp");
  }
  else if (comando == "elefante") {
    mostrarBMP("/elefante.bmp");
  }
  else if (comando == "gallo") {
    mostrarBMP("/gallo.bmp");
  }
  else if (comando == "tigre") {
    mostrarBMP("/tigre.bmp");
  }
  else if (comando == "pajaro") {
    mostrarBMP("/pajaro.bmp");
  }
  else if (comando == "cabra") {
    mostrarBMP("/cabra.bmp");
  }
  else if (comando == "cerdo") {
    mostrarBMP("/cerdo.bmp");
  }
  else if (comando == "mono") {
    mostrarBMP("/mono.bmp");
  }
  else if (comando == "piano") {
    mostrarBMP("/piano.bmp");
  }
  else if (comando == "trompeta") {
    mostrarBMP("/trompeta.bmp");
  }
  else if (comando == "guitarra") {
    mostrarBMP("/guitarra.bmp");
  }
  else if (comando == "tambores") {
    mostrarBMP("/tambores.bmp");
  }
  else if (comando == "acordeon") {
    mostrarBMP("/acordeon.bmp");
  }
  else if (comando == "rojo") {
    mostrarBMP("/rojo.bmp");
  }
  else if (comando == "azul") {
    mostrarBMP("/azul.bmp");
  }
  else if (comando == "verde") {
    mostrarBMP("/verde.bmp");
  }
  else if (comando == "amarillo") {
    mostrarBMP("/amarillo.bmp");
  }
  else if (comando == "naranja") {
    mostrarBMP("/naranja.bmp");
  }
  else if (comando == "violeta") {
    mostrarBMP("/violeta.bmp");
  }
  else {
    Serial.print(">> Comando no reconocido: ");
    Serial.println(comando);
  }
}

// ===============================
//    FUNCIÓN MOSTRAR BMP (igual que antes)
// ===============================
void mostrarBMP(const char *filename) {
  File bmpFile = SD.open(filename);
  if (!bmpFile) {
    Serial.print(">> Error abriendo: ");
    Serial.println(filename);
    return;
  }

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
  Serial.print(">> Mostrando: ");
  Serial.println(filename);
}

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