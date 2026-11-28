# Validación del montaje cerrado

Fecha: 28-11-2026. Perfil: `MusicBox_Bebe`, ESP32-WROOM-32 a 80 MHz,
UART hardware, dos DS18B20 con OneWire 2.3.8 y alimentación desde V75 cerrado.

| Comprobación | Resultado |
|---|---|
| Pruebas CMake/CTest | 614/614 aprobadas localmente |
| Reglas térmicas | Tres lecturas antes de habilitar; ambos sensores; frío/calor; NaN/inf; pérdida/caducidad; no reanudación automática; rollover |
| Reglas de padres/RGB/timeout | Aprobadas |
| JavaScript del panel | `node --check` correcto |
| BOM CSV y enlaces relativos | Comprobados |
| Formato del diff | `git diff --check` correcto |
| Compilación ESP32 | En ejecución; se actualiza esta fila con el resultado observado |

Las pruebas térmicas son de la política independiente del hardware. La compilación verifica
la integración y los tipos, no simula sensores reales ni sus tiempos de respuesta física.

No se ha realizado ensayo físico del aparato, medición de autonomía ni ajuste final del CAD.
Los límites externos de 40 °C/0 °C son umbrales de actuación del firmware, no garantía sobre
la temperatura de las celdas o de superficies accesibles. Las protecciones internas del V75
funcionan por su propia electrónica y no han sido modificadas por este firmware.

Antes de uso deben comprobarse tensiones/polaridad, sujeción y contacto de ambas sondas,
lectura de tarjetas dentro de su carcasa, audio, despertar y apagado térmico por simulación
segura. Para comprobar fallo se puede desconectar una sonda con el montaje de banco apagado;
no se debe calentar ni cortocircuitar una batería real para ensayar protecciones.

La versión final no incluye microrruptor, control de carga por web, acceso a NTC interna,
indicador de porcentaje por el ESP32, subida de MP3 por wifi ni desconexión física por GPIO.
El pack cerrado, sus puertos indicados y el regulador seleccionado forman parte de la BOM;
no se ha validado cualquier powerbank o cargador alternativo.
