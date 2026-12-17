#include <Arduino.h>
#include "redes.h"     
#include "telegram.h"  

#define LED_WIFI 8     
#define LED_PIN 9      
#define SENSOR_PIN 1   

const unsigned long INTERVALO_MUESTREO = 1000; 
unsigned long tiempoUltimaLectura = 0;
unsigned long inicioEstado = 0; 
const int MUESTRAS_CONFIRMACION = 15; 
int contadorLluvia = 0;
int contadorSeco = 0;

enum EstadoClima { ESTADO_SECO, ESTADO_LLOVIENDO };
EstadoClima estadoActual;

// --- CONEXIÓN CON ASSEMBLY RISC-V ---
extern "C" {
  int incrementarContador(int contador);
  unsigned long convertirASegundos(unsigned long ms);
  int validarConfirmacion(int contador, int limite);
}

void imprimirTiempo(unsigned long ms) {
  unsigned long s = convertirASegundos(ms);
  Serial.printf("%02lu:%02lu:%02lu", s / 3600, (s % 3600) / 60, s % 60);
}

void setup() {
  Serial.begin(115200); 
  delay(2000); 
  
  pinMode(LED_WIFI, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(SENSOR_PIN, INPUT);
  digitalWrite(LED_PIN, LOW); 

  // El FC-37 devuelve LOW (0) cuando detecta agua y HIGH (1) cuando está seco.
  Serial.println("\n--- Iniciando Sistema Detector de Lluvia ---");

  // --- INDICADOR DE WIFI ---
  Serial.println("Buscando WiFi... ");
  digitalWrite(LED_WIFI, LOW); 
  conectarWiFi(); 
  Serial.println("WiFi Conectado. ");
  digitalWrite(LED_WIFI, HIGH); 
  delay(1000); 

  int lecturaInicial = digitalRead(SENSOR_PIN);
  
  // --- LECTURA INICIAL DEL CLIMA ---
  Serial.print("[");
  Serial.print(convertirASegundos(millis())); 
  Serial.print("s] Reporte Inicial: ");
  
  if (lecturaInicial == LOW) {
    estadoActual = ESTADO_LLOVIENDO;
    Serial.println("El sistema arrancó y está MOJADO.");
    digitalWrite(LED_PIN, HIGH); 
  } else {
    estadoActual = ESTADO_SECO;
    Serial.println("El ambiente está SECO.");
    digitalWrite(LED_PIN, LOW); 
  }
  inicioEstado = millis();
}

void loop() {
  if (millis() - tiempoUltimaLectura >= INTERVALO_MUESTREO) {
    tiempoUltimaLectura = millis(); 

    int lecturaMuestra = digitalRead(SENSOR_PIN);

    // --- INCREMENTO DE CONTADORES ---
    if (lecturaMuestra == LOW) { 
      contadorLluvia = incrementarContador(contadorLluvia);
      contadorSeco = 0; 
    } else { 
      contadorSeco = incrementarContador(contadorSeco);
      contadorLluvia = 0;
    }

    Serial.printf("Sensor: %d | Lluvia: %d | Seco: %d | ConfirmLluvia: %d\n", lecturaMuestra, contadorLluvia, contadorSeco, validarConfirmacion(contadorLluvia, MUESTRAS_CONFIRMACION));

    // --- TRANSICIONES Y VALIDACIÓN ---
    // De Seco a Lloviendo
    if (estadoActual == ESTADO_SECO && validarConfirmacion(contadorLluvia, MUESTRAS_CONFIRMACION) == 1) {
      estadoActual = ESTADO_LLOVIENDO;
      digitalWrite(LED_PIN, HIGH); 
      
      Serial.print("[");
      Serial.print(convertirASegundos(millis()));
      Serial.println("s] CAMBIO DE ESTADO: ¡Ha comenzado a llover!");

      unsigned long ahora = millis();
      Serial.print("[");
      imprimirTiempo(ahora);
      Serial.print("] CAMBIO DE ESTADO: SECO -> LLOVIENDO. Estuvo seco durante ");
      imprimirTiempo(ahora - inicioEstado);
      Serial.println();
      inicioEstado = ahora;
      enviarMensajeTelegram("☔ ¡ALERTA! %0A%0A Comenzo a llover, hay que guardar la ropa tendida.");
    }

    // De Lloviendo a Seco
    else if (estadoActual == ESTADO_LLOVIENDO && validarConfirmacion(contadorSeco, MUESTRAS_CONFIRMACION) == 1) {
      estadoActual = ESTADO_SECO;
      digitalWrite(LED_PIN, LOW); 
      
      unsigned long ahora = millis();
      Serial.print("[");
      imprimirTiempo(ahora);
      Serial.print("] CAMBIO DE ESTADO: LLOVIENDO -> SECO. Estuvo lloviendo durante ");
      imprimirTiempo(ahora - inicioEstado);
      Serial.println();
      inicioEstado = ahora;
      enviarMensajeTelegram("🌞 ¡AVISO! %0A%0A La lluvia paró. ");
    }
  }
}