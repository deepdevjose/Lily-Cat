# 🐈‍⬛ LILYGO PET — gato

**Una pequeña mascota virtual de bolsillo.** Acaricia a gato, descubre sus
expresiones y juega con su ovillo en la pantalla táctil de tu LILYGO T-Pico2.
Un proyecto hecho por diversión, con mucho pixel art y sin necesidad de una
cuenta ni conexión a internet.

<p align="center">
  <img src="artifacts/home.png" alt="Gato en la pantalla principal" width="222">
  &nbsp;&nbsp;
  <img src="artifacts/play.png" alt="Gato jugando con un ovillo" width="222">
</p>

<p align="center"><em>La pantalla de mascota y el patio de juegos.</em></p>

## ✨ Conoce a gato

- **Acarícialo:** los toques y caricias afectan a su felicidad y cariño.
- **Juega:** arrastra y lanza el ovillo; rebota, deja una estela y permite
  encadenar combos.
- **Descubre sus expresiones:** gato duerme, se estira, baila, se acicala y
  reacciona a tus gestos, entre otros estados.
- **Cuida su energía:** se recupera mientras está despierto y más rápido cuando
  duerme. Tras 90 segundos sin actividad, gato se queda dormido.
- **Ajusta tu experiencia:** cambia el brillo y las expresiones autónomas desde
  Settings.

<details>
<summary>Ver las 14 expresiones de gato</summary>

![Las 14 expresiones de gato](artifacts/animation-contact-sheet.png)

</details>

Las imágenes son capturas generadas por el renderizador del proyecto, no fotos
de la pantalla física.

## 🎮 Qué necesitas

- Una **LILYGO T-Pico2** con RP2350 y pantalla táctil ST7796S / CST226SE
  de 222 × 480.
- Un cable USB-C que permita transferir datos y una computadora.
- Para compilar desde el código: Python 3, PlatformIO y acceso a internet para
  descargar las herramientas.

El juego corre en el RP2350; el ESP32-C6 permanece en reset. No necesitas LVGL,
Wi-Fi ni servicios en la nube.

## 🚀 Instalar y jugar

### Opción rápida: firmware listo para copiar

1. Descarga [`lilygo-pet-rp2350.uf2`](artifacts/lilygo-pet-rp2350.uf2) desde
   GitHub (abre el archivo y usa el botón de descarga) o desde la carpeta
   `artifacts` si ya descargaste el proyecto.
2. Conecta la placa por USB. El conector USB-C reversible selecciona el
   procesador: si la computadora detecta el ESP32-C6 en vez del RP2350,
   desconecta el cable y gira **180° el extremo conectado a la placa**.
3. Mantén pulsado **BOOT** del RP2350, pulsa y suelta **RESET** y después
   suelta **BOOT**. Debería aparecer una unidad USB de arranque del RP2350.
4. Copia el archivo `.uf2` a esa unidad. La placa se reiniciará para arrancar
   gato. Si la unidad no aparece, consulta la guía de
   [solución de problemas](docs/TROUBLESHOOTING.md).

Este archivo corresponde a la versión 1.1 documentada en
[validación](docs/VALIDATION.md). Instalar firmware reemplaza el programa
actual de la placa; conserva una copia si quieres recuperarlo después.

### Opción para desarrolladores: compilar y cargar

Descarga o clona este proyecto y abre una terminal en su carpeta. Por ejemplo,
en Fedora:

```bash
sudo dnf install git python3 python3-pip gcc-c++
python3 -m venv .venv
source .venv/bin/activate
pip install platformio==6.1.19
pio run -e lilygo_pet_rp2350
```

La primera compilación descarga la plataforma Arduino-Pico y las herramientas
ARM fijadas por el proyecto. Los controladores de pantalla y táctil están
incluidos con sus licencias.

Para cargar por puerto serie en Linux, identifica primero el RP2350 y sustituye
el puerto por el que corresponda:

```bash
lsusb
pio run -e lilygo_pet_rp2350 -t upload --upload-port /dev/ttyACM0
pio device monitor -p /dev/ttyACM0 -b 115200
```

El RP2350 con Arduino aparece como `2e8a:f00f`; `303a:1001` identifica el
dispositivo Espressif. Si falla el reinicio automático, usa BOOT + RESET como
en la instalación rápida. Para generar tu propio UF2 después de compilar:

```bash
~/.platformio/packages/tool-picotool-rp2040-earlephilhower/picotool uf2 convert .pio/build/lilygo_pet_rp2350/firmware.elf .pio/build/lilygo_pet_rp2350/firmware.uf2 --platform rp2350
```

Copia ese UF2 a la unidad de arranque del RP2350. No uses ESP32 esptool para
este firmware.

## 🕹️ Cómo jugar

| Acción | Qué ocurre |
| --- | --- |
| Tocar o acariciar la cabeza | Gato responde y gana cariño; también se despierta. |
| Doble toque en la cabeza | ¡Sorpresa! |
| Mantener la cabeza | Una muestra de cariño. |
| Tocar la barriga | Gato se estira. |
| Doble toque en la barriga o en un espacio vacío | Hora de bailar. |
| Mantener la barriga | Una siesta. |
| Deslizar | Juega con gato. |
| En **PLAY**, arrastrar y soltar el ovillo | Muévelo en cualquier dirección y lánzalo; gato lo sigue con la mirada y las patitas. |

La barra inferior permite cambiar entre **PET**, **STATS**, **PLAY** y
**SET**. En Play, una vez capturado el ovillo, el arrastre no selecciona las
pestañas. Las recompensas están limitadas a una cada 1,4 segundos y los combos
llegan hasta 9; mantener el dedo quieto no suma puntos continuamente.

## 💾 Guardado y estado del proyecto

El guardado utiliza una partición reservada de 1 MiB. Si Settings muestra
`HOLD TO FORMAT 1MB`, mantén pulsada esa fila para inicializarla
deliberadamente. **Esto formatea la partición reservada**; el arranque nunca
la formatea automáticamente. Si hay registros corruptos, se detiene el
guardado para permitir su diagnóstico.

Los puntos de guardado se realizan como máximo cada cinco minutos y después de
dos segundos sin tocar la pantalla; un corte de energía puede perder el progreso
reciente. El tiempo solo avanza mientras la mascota está encendida.

La barra superior muestra tiempo encendido y un icono de desconexión. Por
ahora no hay porcentaje de batería, Wi-Fi/BLE, audio ni reloj sincronizado.
La compilación, la carga y las pruebas en computadora están documentadas; la
alineación táctil, la apariencia en la pantalla física y el juego con el
ovillo todavía necesitan aceptación en hardware.

## 🛠️ Pruebas y documentación

Para ejecutar las pruebas de lógica en una computadora Linux con `g++`:

```bash
bash scripts/test-host.sh
```

- [Validación y pruebas pendientes](docs/VALIDATION.md)
- [Solución de problemas](docs/TROUBLESHOOTING.md)
- [Hardware y conexiones](docs/HARDWARE.md)
- [Arquitectura](docs/ARCHITECTURE.md)
