# Detector de lluvia con aviso Wi-Fi

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![RISC-V Assembly](https://img.shields.io/badge/RISC--V_Assembly-283272?style=for-the-badge&logo=riscv&logoColor=white)
![ESP32-C3](https://img.shields.io/badge/ESP32--C3-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00878F?style=for-the-badge&logo=arduino&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-F5822A?style=for-the-badge&logo=platformio&logoColor=white)
![Telegram Bot API](https://img.shields.io/badge/Telegram_Bot_API-26A5E4?style=for-the-badge&logo=telegram&logoColor=white)
![IoT](https://img.shields.io/badge/IoT-Sistemas_embebidos-2E7D32?style=for-the-badge)

Sistema embebido con **ESP32-C3** y sensor **FC-37** que detecta el inicio y el fin de la lluvia, lo indica con un LED y avisa por **Telegram**.

Proyecto 16 · Organización de las Computadoras · Ingeniería Informática · FICH-UNL
Autores: Lucas Fanchin y Felipe Barotto

## Características

- Muestreo del sensor cada 1 s con `millis()`.
- Filtro de confirmación: el estado cambia solo tras 15 lecturas consecutivas.
- Un único aviso por cambio de estado, a uno o varios chats.
- Registro por monitor serie con tiempo desde el arranque y duración de cada estado.
- Tres rutinas en ensamblador RISC-V.

## Hardware

- ESP32-C3 SuperMini
- Sensor de lluvia FC-37 con módulo comparador LM393
- LED verde y resistencia de 330 Ω
- Protoboard y cables

| ESP32-C3 | Conexión |
|---|---|
| GPIO 1 | Salida `DO` del módulo (LOW: mojado, HIGH: seco) |
| GPIO 9 | LED verde con resistencia de 330 Ω a GND |
| GPIO 8 | LED azul integrado (encendido mientras conecta al Wi-Fi) |
| 3V3 | `VCC` del módulo |
| GND | `GND` del módulo y retorno del LED |

![Diagrama de conexiones](docs/diagrama_conexiones.png)

## Estructura

```
├── src/
│   ├── main.cpp       # Muestreo, máquina de estados y LEDs
│   ├── redes.cpp      # Conexión Wi-Fi
│   ├── telegram.cpp   # Envío de avisos
│   └── filtro.S       # Rutinas en ensamblador RISC-V
├── include/           # Cabeceras
├── docs/              # Informe, diagrama y registro de pruebas
└── platformio.ini
```

## Instalación

Requisitos: [Visual Studio Code](https://code.visualstudio.com/) con la extensión [PlatformIO](https://platformio.org/).

1. Clonar el repositorio:
   ```bash
   git clone https://github.com/LuKyTa14/Sensor_Lluvia_WIFI.git
   cd Sensor_Lluvia_WIFI
   ```
2. En `src/redes.cpp`, cargar el nombre y la clave de la red (2,4 GHz):
   ```cpp
   wifiMulti.addAP("TU_RED", "TU_CLAVE");
   ```
3. Crear un bot con [@BotFather](https://t.me/BotFather) y enviarle un mensaje desde cada cuenta que vaya a recibir avisos.
4. En `src/telegram.cpp`, completar `TOKEN` y `CHAT_IDS`.
5. Compilar, cargar y abrir el monitor serie (115200 baudios):
   ```bash
   pio run -t upload
   pio device monitor
   ```

> **No subas tu token ni tus claves al repositorio.**

## Funcionamiento

1. Al arrancar, se conecta al Wi-Fi con el LED azul encendido.
2. Lee el sensor una vez y define el estado inicial, sin enviar avisos.
3. Con 15 lecturas mojadas seguidas pasa a **Lloviendo**: enciende el LED verde y avisa.
4. Con 15 lecturas secas seguidas vuelve a **Seco**: apaga el LED y avisa.

El umbral y el intervalo se cambian en `src/main.cpp` (`MUESTRAS_CONFIRMACION`, `INTERVALO_MUESTREO`).

## Rutinas en ensamblador

| Rutina | Función |
|---|---|
| `incrementarContador` | Suma 1 a un contador |
| `convertirASegundos` | Convierte milisegundos a segundos |
| `validarConfirmacion` | Devuelve 1 si el contador alcanzó el umbral |

## Limitaciones

- El sensor detecta agua sobre la placa, no la lluvia en sí: la duración informada incluye el secado.
- Sin Wi-Fi al arrancar, el monitoreo no comienza.
- Los avisos que fallan no se reintentan.
- La conexión HTTPS no valida el certificado del servidor (`setInsecure()`).

## Mejoras futuras

- Reconexión y reintento de avisos.
- Credenciales en un archivo excluido del repositorio.
- Validación del certificado TLS.
- Estimar el tiempo de secado con una API meteorológica.

## Documentación

- [Informe del proyecto](docs/Informe_Proyecto16.pdf)
- [Registro de pruebas en terminal](docs/Terminal_Prubeas.txt)
