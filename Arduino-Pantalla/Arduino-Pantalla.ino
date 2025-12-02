#include <MCUFRIEND_kbv.h>
#include <SD.h>
#include <SPI.h>

MCUFRIEND_kbv tft;
#define SD_CS 10

// ===============================
//    CONFIGURACIÓN
// ===============================
const int CODIGO_MIN = 1;
const int CODIGO_MAX = 56;

// ===============================
//    SETUP
// ===============================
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

  mostrarBMP("/img1.bmp");

  Serial.println(">> Sistema listo. Esperando codigos...");
}

// ===============================
//    LOOP
// ===============================
void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    if (cmd.length() > 0) {
      int codigo = cmd.toInt();
      
      if (codigo >= CODIGO_MIN && codigo <= CODIGO_MAX) {
        Serial.print(">> Codigo recibido: ");
        Serial.println(codigo);
        mostrarImagenPorCodigo(codigo);
      } else if (codigo > 0) {
        Serial.print(">> Codigo fuera de rango (");
        Serial.print(CODIGO_MIN);
        Serial.print("-");
        Serial.print(CODIGO_MAX);
        Serial.print("): ");
        Serial.println(codigo);
      } else {
        Serial.print(">> Comando invalido: ");
        Serial.println(cmd);
      }
    }
  }
}

// ===============================
//    MOSTRAR IMAGEN POR CÓDIGO
// ===============================
void mostrarImagenPorCodigo(int codigo) {
  // Generar nombre de archivo dinámicamente
  char filename[13]; // Suficiente para "/0001.bmp" + null terminator
  
  if (codigo < 10) {
    sprintf(filename, "/000%d.bmp", codigo);
  } else if (codigo < 100) {
    sprintf(filename, "/00%d.bmp", codigo);
  } else {
    sprintf(filename, "/0%d.bmp", codigo);
  }
  
  mostrarBMP(filename);
}

// ... resto de las funciones (mostrarBMP, leer16, leer32, mostrarError) permanecen igual

// ===============================
//    FUNCIÓN MOSTRAR BMP
// ===============================
void mostrarBMP(const char *filename) {
  Serial.print(">> Intentando abrir: ");
  Serial.println(filename);
  
  File bmpFile = SD.open(filename);
  if (!bmpFile) {
    Serial.println(">> ERROR: No se pudo abrir el archivo");
    return;
  }

  if (bmpFile.read() != 'B' || bmpFile.read() != 'M') {
    Serial.println(">> ERROR: No es un archivo BMP válido");
    bmpFile.close();
    return;
  }

  bmpFile.seek(10);
  uint32_t offset = leer32(bmpFile);
  bmpFile.seek(18);
  int bmpWidth = leer32(bmpFile);
  int bmpHeight = leer32(bmpFile);
  
  Serial.print(">> Dimensiones: ");
  Serial.print(bmpWidth);
  Serial.print("x");
  Serial.println(bmpHeight);
  
  bmpFile.seek(28);
  if (leer16(bmpFile) != 24) {
    Serial.println(">> ERROR: Solo BMP de 24 bits son soportados");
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
  Serial.print(">> Exito: Mostrando ");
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