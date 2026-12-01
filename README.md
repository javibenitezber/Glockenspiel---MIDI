# 🎹 Glockenspiel Robótico con Arduino y Python (MIDI)

Sistema electromecánico automatizado capaz de interpretar melodías y archivos MIDI reales sobre un glockenspiel fabricado a medida en aluminio templado, accionado mediante microservomotores y controlado por Arduino.

---

## 📋 Descripción del Proyecto

Este proyecto combina acústica física, fabricación mecánica y control embebido en tiempo real para construir un instrumento de percusión robotizado de una octava diatónica (**Do6 a Do7**). 

El sistema está dividido en dos capas principales:
1. **Capa de Control en Tiempo Real (Arduino Uno):** Gestiona los 8 servomotores de forma asíncrona (sin bloqueos mediante `millis()`), permitiendo interpretar notas rápidas y acordes simultáneos con latencia mínima.
2. **Capa de Lectura MIDI (Python):** Procesa archivos `.mid` estándar desde el ordenador, mapea las notas musicales y envía los comandos de disparo a través del puerto Serie (USB).

---

## 🔩 Acústica y Fabricación de las Láminas

Las barras vibrantes están mecanizadas a partir de pletina de aluminio **EN AW-6060 T6/T66** de **25 × 5 mm** (ancho × grosor). El tratamiento térmico T6 aporta la dureza y elasticidad necesarias para obtener un timbre brillante y un sostenimiento (*sustain*) prolongado.

### Cálculo Físico
La longitud ($L$) de cada barra libre en ambos extremos se determina mediante la teoría de vigas de Euler-Bernoulli para su modo fundamental de vibración transversal:

$$L = \sqrt{1,028 \cdot \frac{h}{f} \cdot \sqrt{\frac{E}{\rho}}}$$

Donde:
* $h = 0,005\text{ m}$ (grosor de la lámina)
* $f =$ frecuencia fundamental de la nota ($\text{Hz}$)
* $E \approx 69\text{ GPa}$ (módulo de Young del aluminio 6060)
* $\rho \approx 2700\text{ kg/m}^3$ (densidad del material)

### Tabla de Dimensiones y Puntos Nodales (Octava 6)
Para permitir la vibración libre sin amortiguar el sonido, los soportes aislantes (fieltro/goma) se colocan estrictamente en los nodos del primer modo, situados a **$0,224 \times L$** desde cada extremo.

| Nota | Frecuencia ($f$) | Longitud Afinada ($L$) | Distancia Nodos ($0,224 \times L$) | Pin Arduino |
| :--- | :---: | :---: | :---: | :---: |
| **Do 6** (C6) | $1046,5\text{ Hz}$ | $15,8\text{ cm}$ | $3,5\text{ cm}$ | `D2` |
| **Re 6** (D6) | $1174,7\text{ Hz}$ | $14,8\text{ cm}$ | $3,3\text{ cm}$ | `D3` |
| **Mi 6** (E6) | $1318,5\text{ Hz}$ | $14,0\text{ cm}$ | $3,1\text{ cm}$ | `D4` |
| **Fa 6** (F6) | $1396,9\text{ Hz}$ | $13,6\text{ cm}$ | $3,0\text{ cm}$ | `D5` |
| **Sol 6** (G6) | $1567,9\text{ Hz}$ | $12,8\text{ cm}$ | $2,9\text{ cm}$ | `D6` |
| **La 6** (A6) | $1760,0\text{ Hz}$ | $12,1\text{ cm}$ | $2,7\text{ cm}$ | `D7` |
| **Si 6** (B6) | $1975,5\text{ Hz}$ | $11,4\text{ cm}$ | $2,5\text{ cm}$ | `D8` |
| **Do 7** (C7) | $2093,0\text{ Hz}$ | $11,1\text{ cm}$ | $2,5\text{ cm}$ | `D9` |

---

## 🛠️ Hardware y Componentes

* **Microcontrolador:** Arduino Uno (ATmega328P).
* **Actuadores:** 8 × Microservos de 9g con engranajes metálicos y recorrido posicional de **180°** (Miuzei MF90 / MG90S).
* **Alimentación:** Fuente externa regulada de **5V / 3A** dedicada exclusivamente a los servomotores (evita caídas de tensión y reinicios en Arduino).
* **Estructura y Mecánica:** 
  * Bastidor de madera con aislamiento acústico elástico en los apoyos.
  * Baquetas ligeras de 6–8 cm acopladas al balancín (*servo horn*) con punta rígida no metálica.

---

## 🔌 Esquema de Conexiones

> ⚠️ **Importante:** Nunca alimentes los servomotores desde el pin `5V` del Arduino. Utiliza la fuente externa de 5V y asegúrate de unir las masas (**GND común**) entre la fuente externa y el Arduino.

```text
[ Fuente 5V 3A ] ──(+)──> Línea VCC Servos (Protoboard)
       │
      (-)
       ├────────────────> Línea GND Servos (Protoboard)
       └────────────────> Pin GND (Arduino Uno)

[ Arduino Uno ]
   ├── Pin D2 ──────────> Señal Servo 0 (Do 6)
   ├── Pin D3 ──────────> Señal Servo 1 (Re 6)
   ├── Pin D4 ──────────> Señal Servo 2 (Mi 6)
   ├── Pin D5 ──────────> Señal Servo 3 (Fa 6)
   ├── Pin D6 ──────────> Señal Servo 4 (Sol 6)
   ├── Pin D7 ──────────> Señal Servo 5 (La 6)
   ├── Pin D8 ──────────> Señal Servo 6 (Si 6)
   └── Pin D9 ──────────> Señal Servo 7 (Do 7)
```

*(Los pines `D0` y `D1` se dejan libres para evitar interferencias con la comunicación USB/Serie).*

---

## 💻 Instalación y Uso

### 1. Firmware de Arduino
1. Abre el archivo `arduino/glockenspiel_midi.ino` en el IDE de Arduino.
2. Ajusta el array `ANGULO_GOLPE[]` si necesitas recalibrar la altura de impacto individual de alguna baqueta.
3. Sube el código a la placa **Arduino Uno** y cierra el Monitor Serie antes de ejecutar el script de Python.

### 2. Reproductor MIDI en Python
1. Instala las dependencias necesarias:
   ```bash
   pip install mido pyserial
   ```
2. Coloca tu archivo `.mid` en la carpeta del proyecto y edita las variables de configuración en `python/reproducir_midi.py`:
   ```python
   PUERTO = 'COM9'              # Puerto asignado a tu Arduino
   ARCHIVO_MIDI = 'cancion.mid' # Ruta del archivo MIDI
   ```
3. Ejecuta el reproductor:
   ```bash
   python python/reproducir_midi.py
   ```

---

## 📁 Estructura del Repositorio

```text
├── arduino/
│   └── glockenspiel_midi.ino   # Firmware de control asíncrono de servos
├── python/
│   └── reproducir_midi.py      # Lector de archivos MIDI y puente Serie
├── docs/
│   └── tabla_medidas.md        # Cálculos acústicos y frecuencias
└── README.md
```

---

## 🚀 Posibles Mejoras Futuras
* **Ampliación cromática (13 notas):** Incorporar los 5 semitonos (notas negras) en un segundo nivel elevado utilizando un controlador PWM I2C **PCA9685** de 16 canales.
* **Control en directo:** Añadir soporte para entrada MIDI en tiempo real desde un teclado controlador USB.
