# Revisión de 20 Ah sustituida por el montaje final

La propuesta de pack 1S a medida con cargador BQ25606 no se incluye en la lista final:
no se había cerrado una referencia con NTC, límites, temporizador y protecciones verificados.

La solución seleccionada es el pack cerrado **Voltaic V75 actual de 20.100 mAh/72 Wh**,
con su electrónica original de carga/protección y salida USB-A Always On. Se alimenta el
reproductor desde esa salida; no se conectan celdas ni termistores al cargador por cuenta propia.

Ver [FINAL_BUILD.md](FINAL_BUILD.md) para fuentes, límites de protección publicados, pinout,
supervisión adicional con dos DS18B20, funciones implementadas y exclusiones.
La lectura de sensores y el apagado por fallo están implementados en el firmware del perfil;
no se presenta el diseño anterior como hardware disponible ni como protección ya instalada.

El pack documenta protecciones autónomas de carga y descarga. Los DS18B20 del reproductor
son externos: no miden sus celdas ni pueden interrumpir la carga del V75 por software.
La certificación del pack no certifica el juguete ni la carcasa que se monte alrededor.
