#include <WiFi.h>
#include <esp_now.h>

// ---------------- ESP-NOW ----------------
typedef struct struct_message {
  char tipo[30];        
  char contenido[30];   
  int numero;           
} struct_message;

struct_message receivedData;

// ---------------- MAPEO DE NOMBRES A CÓDIGOS ----------------
struct MapeoImagen {
  const char* nombre;
  int codigo;
};

// Lista completa de todos los elementos con sus códigos
MapeoImagen mapeo[] = {
  // Animales (001-025)
  {"Vaca", 1}, {"Perro", 2}, {"Caballo", 3}, {"Elefante", 4}, {"Gallo", 5},
  {"Tigre", 6}, {"Pajaro", 7}, {"Cabra", 8}, {"Cerdo", 9}, {"Mono", 10},
  {"Gato", 11}, {"Oveja", 12}, {"Gallina", 13}, {"Pato", 14}, {"Ganso", 15},
  {"Toro", 16}, {"Leon", 17}, {"Lobo", 18}, {"Zorro", 19}, {"Aguila", 20},
  {"Buho", 21}, {"Rana", 22}, {"Delfin", 23}, {"Pinguino", 24}, {"Gorila", 25},
  
  // Instrumentos (026-050)
  {"GuitarraAcustica", 26}, {"Violin", 27}, {"Saxofon", 28}, {"Bateria", 29}, {"Trombon", 30},
  {"Clarinete", 31}, {"Ukelele", 32}, {"Arpa", 33}, {"Banjo", 34}, {"Marimba", 35},
  {"Piano", 36}, {"Trompeta", 37}, {"GuitarraElectrica", 38}, {"Tambores", 39}, {"Acordeon", 40},
  {"Xilofono", 41}, {"Bongos", 42}, {"Congas", 43}, {"Armonica", 44}, {"Tuba", 45},
  {"Flauta", 46}, {"BajoElectrico", 47}, {"Violonchelo", 48}, {"Maracas", 49}, {"Pandero", 50},
  
  // Colores (051-056)
  {"Rojo", 51}, {"Azul", 52}, {"Verde", 53}, {"Amarillo", 54}, {"Naranja", 55}, {"Violeta", 56}
};

const int totalElementos = sizeof(mapeo) / sizeof(mapeo[0]);

// ---------------- FUNCIÓN BUSCAR CÓDIGO ----------------
int obtenerCodigo(const char* nombre) {
  for (int i = 0; i < totalElementos; i++) {
    if (strcasecmp(mapeo[i].nombre, nombre) == 0) {  // Comparación sin distinguir mayúsculas
      return mapeo[i].codigo;
    }
  }
  return -1; // No encontrado
}

// ---------------- CALLBACK RECEPCIÓN ----------------
void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&receivedData, incomingData, sizeof(receivedData));
  
  // Buscar el código correspondiente al nombre recibido
  int codigo = obtenerCodigo(receivedData.contenido);
  
  if (codigo != -1) {
    // Enviar código con formato de 3 dígitos (001, 002, 156, etc.)
    Serial.println(codigo);
  }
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
  Serial.begin(9600);
  delay(1000);
  
  inicializarESP_NOW();
}
  
// ---------------- LOOP ----------------
void loop() {
  // Nada necesario
}