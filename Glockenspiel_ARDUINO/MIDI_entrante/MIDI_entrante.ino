#include <Servo.h>

const int NUM_SERVOS = 8;
Servo servos[NUM_SERVOS];

// Orden: DO, RE, MI, FA, SOL, LA, SI, DO2 -> Pines 9 al 2
const int PINES[NUM_SERVOS] = {9, 8, 7, 6, 5, 4, 3, 2};

// Tus ángulos calibrados para cada nota
const int ANGULO_GOLPE[NUM_SERVOS] = {3, 55, 40, 0, 0, 45, 0, 0};

const int REPOSO = 135;
const int TIEMPO_GOLPE = 130; // ms en bajar y golpear antes de volver a subir

unsigned long tiempoInicio[NUM_SERVOS] = {0};
bool golpeando[NUM_SERVOS] = {false};

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].write(REPOSO);
    servos[i].attach(PINES[i]);
  }
}

void loop() {
  // 1. Recibir órdenes desde Python ('0' = DO ... '7' = DO2)
  while (Serial.available() > 0) {
    char dato = Serial.read();
    if (dato >= '0' && dato <= '7') {
      int idx = dato - '0';//Aqui convertimos del ASCII que recibimos a umero decimal nommal
      servos[idx].write(ANGULO_GOLPE[idx]);
      tiempoInicio[idx] = millis();
      golpeando[idx] = true;
    }
  }

  // 2. Levantar cada servo de forma independiente al terminar su golpe
  unsigned long ahora = millis();
  for (int i = 0; i < NUM_SERVOS; i++) {
    if (golpeando[i] && (ahora - tiempoInicio[i] >= TIEMPO_GOLPE)) {
      servos[i].write(REPOSO);
      golpeando[i] = false;
    }
  }
}