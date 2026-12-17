#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include "redes.h" 

WiFiMulti wifiMulti;

void conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  Serial.println("Cargando Lista VIP de redes WiFi...");
  
  // --- LISTA REDES ---
  // wifiMulti.addAP("FanchinRed", "Kira_Luna_Jagger");
  // wifiMulti.addAP("FanchinRed_EXT", "Kira_Luna_Jagger");
  // wifiMulti.addAP("Fibertel WiFi086 2.4GHz", "01424983816");
  wifiMulti.addAP("iPhone13Lucas", "unacerveza");
  // -------------------------------

  Serial.println("Buscando la mejor red disponible...");

  while (wifiMulti.run() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("\n Conexion WiFi Exitosa!");
  Serial.print("Conectado a la red: ");
  Serial.println(WiFi.SSID());
  Serial.print("Direccion IP: ");
  Serial.println(WiFi.localIP());
}