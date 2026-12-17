#include "telegram.h"
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// --- CREDENCIALES DE TELEGRAM ---
const String TOKEN = "8374547757:AAGvL_1qpHme4DrYPBHDNf1xr3afkgqX7T8";

// --- LISTA DE CHAT IDs ---
const String CHAT_IDS[] = {
  "8835212494",       // Chat ID Fanchin
  "5941966898",       // Chat ID Barotto
};

const int NUM_CHATS = sizeof(CHAT_IDS) / sizeof(CHAT_IDS[0]);

void enviarMensajeTelegram(String mensaje) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure(); // Conexión rápida sin verificar certificados SSL

    HTTPClient https;
    
    // Telegram requiere que los espacios en el mensaje sean reemplazados por %20
    String mensajeURL = mensaje;
    mensajeURL.replace(" ", "%20"); 

    // Bucle FOR: Recorremos la lista y disparamos el mensaje a cada Chat ID
    for (int i = 0; i < NUM_CHATS; i++) {
      String url = "https://api.telegram.org/bot" + TOKEN + "/sendMessage?chat_id=" + CHAT_IDS[i] + "&text=" + mensajeURL;
      
      Serial.print("Enviando aviso a Chat ID ");
      Serial.print(CHAT_IDS[i]);
      Serial.print("... ");
      
      if (https.begin(client, url)) {
        int httpCode = https.GET(); // Enviamos la petición
        if (httpCode > 0) {
          Serial.println("[ÉXITO]");
        } else {
          Serial.print("[ERROR] Código HTTP: ");
          Serial.println(httpCode);
        }
        https.end();
      } else {
        Serial.println("[ERROR] No se pudo conectar al servidor.");
      }
    }
  } else {
    Serial.println("No se pudo enviar a Telegram. WiFi desconectado.");
  }
}