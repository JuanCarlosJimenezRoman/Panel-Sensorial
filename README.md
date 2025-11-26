# Panel Multisensorial

## Descripción
Proyecto único: un panel multisensorial compuesto por tres partes:
- Arduino-Pantalla: Arduino conectado a la pantalla; recibe información por puerto serie y la muestra.
- ESP32_puente: ESP32 que actúa de puente; recibe datos via ESP-NOW desde ESP_sensor y los reenvía por serie al Arduino.
- ESP_sensor: (remoto) ESP32 con botones y sensores que envía datos mediante ESP-NOW.

## Estructura del repositorio
- /Arduino-Pantalla/          — código .ino para la placa que controla la pantalla
- /ESP32_puente/              — código para el puente ESP-NOW → Serial
- /ESP_sensor/                — código para el nodo sensor (botones, sensores)
- /docs/                      — esquemas de conexión y notas
- README.md                   — este archivo

## Requisitos
- Arduino (Uno compatible con la pantalla)
- ESP32 (para ESP32_puente y ESP_sensor)
- Pantalla compatible (TFT)
- Arduino IDE o PlatformIO
- Librerías: Adafruit/GFX, la librería del controlador de pantalla, esp_now (ESP32 SDK) y WiFi para ESP

## Instalación y uso rápido
1. Clonar el repositorio:
```bash
git clone https://github.com/usuario/proyectos-arduino.git
cd proyectos-arduino
```
2. Abrir y compilar cada proyecto en Arduino IDE o PlatformIO:
- Cargar /Arduino-Pantalla/ al Arduino que controla la pantalla.
- Cargar /ESP32_puente/ en el ESP32 que hará de puente.
- Cargar /ESP_sensor/ en el/los nodos sensores.

3. Conectar hardware según /docs/esquemas.md y configurar parámetros (baud rate, MAC peers).

## Comunicación: protocolos y formatos
- Serie entre ESP32_puente y Arduino-Pantalla:
    - Baud recomendado: 115200
    - Formato por línea (ejemplo JSON): {"id":"node1","btn":1,"temp":23.5}
    - El Arduino parsea cada línea completa terminada en '\n' y actualiza la pantalla.

- ESP-NOW entre ESP_sensor y ESP32_puente:
    - ESP_sensor envía paquetes cortos con los estados (botones, valores ADC/IMU).
    - ESP32_puente debe registrar la MAC de cada sensor como peer y reenviar el payload al Arduino por Serial.

Ejemplo simple (conceptual):
- ESP_sensor -> ESP-NOW -> payload: [id, tipo, valor]
- ESP32_puente -> Serial -> linea JSON: {"id":"n1","btn":0,"val":512}

Ajusta el schema de datos en los archivos de código si cambias sensores o nombres de campos.

## Configuración ESP-NOW (resumen)
- En ESP32_puente: inicializar WiFi en modo STA, usar esp_now_init(), registrar callback de recepción, agregar peers (MACs) con esp_now_add_peer().
- En ESP_sensor: inicializar esp_now, usar esp_now_send(peer_mac, payload, len).
- Manejo de reintentos y ACKs: implementar en los callbacks según necesidad.

## Conexiones / Esquemas
- Ver /docs/esquemas.md para diagramas:
    - Pines de la pantalla al Arduino (SDA/SCL o SPI según modelo).
    - UART entre ESP32_puente (TX/RX) y Arduino (RX/TX) con nivel lógico compatible (3.3V vs 5V; usar conversor si es necesario).
    - Alimentaciones compartidas y GND común.

## Depuración
- Usar Monitor Serie en Arduino y en ESP para ver mensajes y errores.
- Habilitar logs básicos en ESP32_puente para ver paquetes ESP-NOW recibidos y líneas serial enviadas.

## Contribuir
- Abrir issues para bugs y PRs para mejoras. Documenta cambios en /docs y actualiza formatos de mensaje si los modificas.

## Licencia
MIT

