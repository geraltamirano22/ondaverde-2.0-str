#include <SoftwareSerial.h>

// === CONFIGURACIÓN POR NODO ===
// Cambiá SOLO estos tres defines en cada Arduino:
#define NODE_ID  2        // 1,2,3,4
#define RX_PIN   2        // pin que recibe del vecino izquierdo
#define TX_PIN   3        // pin que envía al vecino derecho

// === LEDS DEL SEMÁFORO ===
const int LED_VERDE   = 7;
const int LED_AMAR    = 6;
const int LED_ROJO    = 5;

// Duraciones (ms) – podés tunear
const unsigned long T_VERDE = 5000;
const unsigned long T_AMAR  = 2000;
const unsigned long T_ROJO  = 4000;

// Token de sincronización
const char TOKEN = 'Q';

SoftwareSerial link(RX_PIN, TX_PIN); // RX, TX

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMAR,  OUTPUT);
  pinMode(LED_ROJO,  OUTPUT);

  // Estado inicial: rojo
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMAR,  LOW);
  digitalWrite(LED_ROJO,  HIGH);

  Serial.begin(9600);
  link.begin(9600);

  Serial.print("Nodo ");
  Serial.print(NODE_ID);
  Serial.println(" listo.");

  // El nodo 1 inyecta el token al arrancar
  if (NODE_ID == 1) {
    delay(500);           // pequeño respiro
    sendToken();
    Serial.println("Nodo 1 -> envió TOKEN inicial");
  }
}

void loop() {
  if (link.available()) {
    char c = link.read();
    if (c == TOKEN) {
      Serial.println("TOKEN recibido -> inicio ciclo");
      runCycle();     // hace V->A->R
      sendToken();    // pasa el token al siguiente
    }
    while (link.available()) {
    int b = link.read();
    Serial.print("RX byte: ");
    Serial.println(b);   // debería mostrar 81 si llega 'Q'
    }
  }
}

// --- Helpers ----
void runCycle() {
  // Verde
  digitalWrite(LED_ROJO,  LOW);
  digitalWrite(LED_VERDE, HIGH);
  delay(T_VERDE);

  // Amarillo
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMAR,  HIGH);
  delay(T_AMAR);

  // Rojo
  digitalWrite(LED_AMAR, LOW);
  digitalWrite(LED_ROJO, HIGH);
  delay(T_ROJO);
}

void sendToken() {
  link.write(TOKEN);
  Serial.println("TOKEN enviado");
}