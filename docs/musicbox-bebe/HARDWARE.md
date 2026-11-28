# Hardware del montaje final MusicBox_Bebe

La referencia vigente y el cableado completo están en [FINAL_BUILD.md](FINAL_BUILD.md).
La compra está en [SHOPPING.md](SHOPPING.md) y [BOM.csv](BOM.csv).

El montaje usa ESP32-WROOM-32, DFRobot DFR0299 a 5 V, RC522 a 3,3 V, dos DS18B20 en
GPIO15, RGB discreto de cátodo común, cinco pulsadores y pack cerrado Voltaic V75 Always On.

Se retiran la batería desnuda de 20 Ah, el cargador MCP73871/BQ25606, la NTC externa de
carga, el divisor ADC de batería, el circuito de corte externo y el microrruptor de ranura.
No forman parte de la configuración que se compila y documenta como montaje final.

La protección de carga es del V75. El firmware lee dos sondas de superficie y detiene audio
por temperatura/fallo; no modifica ni controla el cargador del pack. No abrir el V75.

Alimentación: USB-A Always On del V75 a distribución de 5 V; DFPlayer a 5 V; Pololu S7V8F3
a 3,3 V para ESP32/RC522/sondas. Compartir GND. Programar el ESP32 separado de esta fuente.
GPIO35 y GPIO13 quedan sin conectar. No activar medición de celda, SPKONOFF o pin de carga.

La caja cúbica anterior es un concepto, no un STL ajustado para esta batería y estos botones.
Los componentes se retienen por dentro y la batería mantiene íntegra su carcasa original.
