# Montaje final: componentes, funciones y límites comprobables

Revisión de 28-11-2026. Esta lista sustituye las propuestas previas de batería desnuda de
20 Ah y cargador genérico. El perfil es `MusicBox_Bebe` del fork, no ESPuino.
La compatibilidad electrónica se ha contrastado con documentación y se verifica la
compilación del firmware; no equivale a una prueba física del aparato ni a una certificación.

## Configuración única

- ESP32 DevKit V1 WROOM-32 de 30 pines y USB-C, a 80 MHz.
- DFPlayer Mini **DFRobot DFR0299** original, a 5 V, con microSD FAT32 de 16 GB.
- Un altavoz de 8 Ω/2 W/28 mm a las salidas SPK1 y SPK2.
- RC522 SPI a 3,3 V, etiquetas NTAG213 encapsuladas en tarjetas impresas.
- Tres pulsadores infantiles y dos traseros para padres, todos momentáneos.
- RGB discreto de cátodo común de cuatro patas y tres resistencias de 1 kΩ.
- Dos DS18B20 alimentados a 3,3 V en un bus GPIO15 con pull-up de 4,7 kΩ.
- Voltaic V75 actual **20.100 mAh / 72 Wh**, cerrado, con salida USB-A Always On.
- Pololu S7V8F3 para generar los 3,3 V desde la salida de 5 V del V75.
- Fuente oficial Raspberry Pi USB-C 5,1 V/3 A para la entrada lateral de carga del V75.

Los 72 Wh son la energía declarada del pack, no 20.100 mAh disponibles a 5 V.
El V75 actual mide aproximadamente 155×82×24 mm y pesa 502 g según el fabricante.
Los botones arcade tienen 66 mm de fondo: reservar el espacio antes de imprimir la caja.
El CAD anterior no es un recinto validado para esta revisión.

## Por qué se cierra la alimentación con un pack completo

El V75 documenta protección frente a cortocircuito, sobrecarga, sobredescarga y temperaturas
altas y bajas. Declara corte de entrada por encima de 45 °C y por debajo de 0 °C, y corte de
salida a temperaturas más extremas. Estas funciones pertenecen al pack y actúan sin ESP32.
También declara ensayos UN38.3 e IEC62133 para el pack, no para la caja musical completa.

Se usa un USB-A Always On para alimentar el reproductor: no corta por bajo consumo durante
el reposo. Para mantener Always On al cargar, usar **la entrada USB-C lateral de 5 V**, no
el puerto USB-C PD situado entre los USB-A. No hace falta negociar PD ni añadir un cargador
1S. El V75 no se abre, no se accede a sus celdas ni se cambia su electrónica.

Los sensores externos no miden las celdas internas y no controlan el cargador del V75.
Uno se coloca contra la carcasa del pack y el otro en contacto con la zona del regulador.
Son una supervisión adicional del reproductor mientras está encendido. Ambos se someten al
mismo límite; su orden de enumeración A/B no cambia la protección.

El consumo propio Always On publicado es de unos 26 mW. El apagado de padres es reposo
profundo del ESP32 y sueño del DFPlayer/RC522, no desconexión galvánica ni consumo cero.
Para servicio o almacenamiento prolongado, desconectar la salida USB del pack o su cable
DC de la distribución. La recarga permanece dentro del pack, protegida por su electrónica.

## Cableado de alimentación

1. USB-A Always On del V75 → cable USB-A/5,5×2,1 mm → adaptador jack de distribución.
   Comprobar positivo central con multímetro antes de conectar módulos.
2. Distribuir los 5 V a VCC del DFPlayer y VIN del Pololu. Unir las masas.
3. VOUT 3,3 V del Pololu → pin **3V3** del ESP32, VCC del RC522 y VDD de los dos DS18B20.
   No llevar 5 V al pin 3V3 ni alimentar el DFPlayer desde esta salida.
4. Usar cables de alimentación cortos y soldadura/retención en el montaje final.
   Instalar 220 µF/16 V entre 5 V y GND cerca del DFPlayer, respetando polaridad,
   y 100 µF en la distribución. Cada sonda y el RC522 reciben 100 nF de desacoplo.
5. Montar el ESP32 en zócalos. Para programar por USB, retirarlo del montaje o aislar
   completamente su alimentación externa y los periféricos; no conectar ambas fuentes
   a una DevKit genérica sin un circuito de aislamiento documentado.

El jack interno es de alimentación del reproductor, no un conector de batería ni de carga.
La recarga del V75 usa su propio puerto lateral y conserva su carcasa de fábrica.

## Pines: no hay conflictos en este perfil

| Señal | GPIO o conexión | Detalle |
|---|---:|---|
| Pausa | 33 | Pulsador normalmente abierto a GND; pull-up interno |
| Siguiente / volumen + | 25 | Pulsador a GND |
| Anterior / volumen − | 26 | Pulsador a GND |
| Padres: encendido | 32 | Pulsador a GND; despertar RTC |
| Padres: bloqueo | 34 | Pulsador a GND; pull-up externo de 10 kΩ a 3,3 V |
| RGB rojo / verde / azul | 14 / 21 / 27 | 1 kΩ por ánodo; cátodo común a GND |
| RC522 SS / RST | 5 / 22 | SPI; VCC a 3,3 V |
| RC522 SCK / MISO / MOSI | 18 / 19 / 23 | Cables cortos |
| DFPlayer TX → ESP32 RX | 16 | UART hardware, lógica de 3,3 V |
| ESP32 TX → DFPlayer RX | 17 | Resistencia serie de 1 kΩ |
| DFPlayer BUSY | 4 | Activo bajo |
| DS18B20 DQ, ambos | 15 | Pull-up de 4,7 kΩ a 3,3 V; tres hilos, sin alimentación parásita |
| DS18B20 VDD / GND | 3,3 V / GND | Una sonda sobre el pack cerrado y otra junto al regulador |
| Altavoz | SPK1 / SPK2 | Ninguno de sus terminales se conecta a GND |
| GPIO35 y GPIO13 | Sin conectar | Sin medición de celda ni circuito de corte externo en esta versión |

GPIO15 tiene función de arranque MTDO y su nivel alto coincide con el estado predeterminado;
no activar SPKONOFF/JTAG ni conectar otros módulos a ese bus. Las funciones de encoder,
NeoPixel y módulos Bluetooth quedan desactivadas por el perfil y sus comprobaciones.

## Comportamiento térmico implementado

- Solo se admite un bus con exactamente dos sensores DS18B20 (familia 0x28 y ROM con CRC).
- Antes de iniciar reproducción se requieren tres conversiones completas y válidas de ambos.
- Las lecturas no bloquean la reproducción: conversión de 12 bits con espera de 750 ms.
- Cualquier sonda a **40 °C o más**, o a **0 °C o menos**, detiene el reproductor.
  Son límites conservadores para estas sondas externas; no modifican los del pack.
- Una sonda ausente, CRC incorrecto, valor no finito/imposible o ausencia de lecturas durante
  3,5 s provoca fallo y apagado. El fallo queda enclavado en la sesión.
- Al fallar: detener audio, vaciar las colas, guardar causa en NVS, emitir tres destellos rojos
  con brillo mínimo incluso si el usuario había apagado el RGB, apagar wifi y entrar en reposo.
- El encendido exige mantener el botón de padres 3 s **también después de un corte de energía**.
  La recuperación automática de salida del pack no reanuda música por sí sola.
- Un nuevo encendido manual vuelve a validar ambas sondas antes de permitir audio.
- El panel `/musicbox` muestra las dos lecturas externas, el límite fijo y si hay un fallo
  anterior. Los umbrales de protección no se editan por web. El panel refresca sus lecturas
  cada cinco segundos solo mientras está visible; ese sondeo no renueva el timeout wifi.

No hay apagado de carga por firmware, lectura de NTC interna ni medida de porcentaje de la
batería en el ESP32. La electrónica del V75 gestiona esas protecciones y el nivel se consulta
en su indicador. No conectar un divisor al USB de 5 V para simular la tensión de las celdas.

## Funciones incluidas

| Función | Resultado |
|---|---|
| NFC y carpetas de audio | Implementadas; NTAG213 grabadas por el RC522 |
| Botones de padres y bloqueo | Implementados; las tarjetas siguen funcionando con bloqueo |
| Wifi temporal | Apagada al arrancar; ambos botones 5 s; timeout de 10 min sin actividad |
| RGB frontal y volumen limitado | Implementados |
| Dos sondas y apagado térmico | Implementados en `MusicBox_Bebe` |
| Carga protegida con reproductor dormido | La realiza el pack, sin depender del firmware |
| Subir música por wifi | Excluido: la microSD pertenece al DFPlayer |
| Controlar la carga/NTC interna desde la web | Excluido: no hay interfaz del pack para esa función |
| Microrruptor y ahorro de lectura por inserción | Excluidos de esta lista y de este firmware |
| Corte total por el pulsador de padres | Excluido; el pulsador controla reposo profundo |
| Autonomía o temperatura superficial garantizadas | No se declaran sin ensayos físicos |

## Compilación y configuración

```
pio run -e MusicBox_Bebe
pio run -e MusicBox_Bebe -t upload
```

Las dependencias están fijadas en `platformio.ini`; OneWire 2.3.8 se añade solo al perfil
MusicBox. No se requieren más GPIO ni otro microcontrolador. El perfil ESP32 original sigue
compilándose aparte para verificar regresiones.

Conectar dos sondas es obligatorio: sin ellas el perfil se apaga y muestra tres destellos.
No habilitar BAT_VOLTAGE_MEASUREMENT, LiPo, SPKONOFF ni un pin de carga en este montaje.
La capacidad del pack no se configura en firmware: no hay contador de mAh ni lectura de celda.

Audio: cortar la alimentación del DFPlayer antes de retirar la microSD, copiar las canciones
con ordenador en carpetas `01` a `99` y archivos `001.mp3`, `002.mp3`, etc. El firmware usa
los audios de sistema TonUINO de la versión correspondiente. Después, entrar al panel de padres,
programar la tarjeta y asociarla a una carpeta/modo de reproducción. El panel no copia MP3.

Los nombres de pista/carpetas siguen las reglas de TonUINO/DFPlayer; no son listas arbitrarias
que mezclen archivos de varias carpetas desde una interfaz de subida web.

## Qué se ha comprobado y qué requiere un aparato real

Ver [VALIDATION.md](VALIDATION.md) para los resultados de compilación y pruebas del cambio.
La lista electrónica está cerrada; el ensamblaje y la carcasa necesitan comprobar polaridad,
raíles, lectura NFC, audio, fijación/contacto de sondas, funcionamiento dormido y temperatura
superficial. Ninguna prueba de software sustituye estas comprobaciones ni certifica un juguete.

## Fuentes primarias

- [Voltaic V75: protecciones, Always On, dimensiones y revisiones](https://voltaicsystems.com/v75).
- [Voltaic: puertos PD y Always On](https://blog.voltaicsystems.com/updated-usb-c-pd-and-always-on-for-v25-v50-v75-batteries/).
- [Pololu S7V8F3](https://www.pololu.com/product/2122).
- [DFRobot DFR0299: UART, alimentación y microSD](https://wiki.dfrobot.com/dfr0299).
- [Analog Devices DS18B20](https://www.analog.com/media/en/technical-documentation/data-sheets/DS18B20.pdf).
- [Raspberry Pi 15 W: fuente de alimentación](https://www.raspberrypi.com/products/type-c-power-supply/).
