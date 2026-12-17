#include <Servo.h>

Servo DO, RE, MI, FA, SOL, LA, SI, DO2;

const int REPOSO = 135;
const int TIEMPO_BAJADA = 130; // ms que tarda el servo en bajar y golpear (ajustable entre 110 y 150)

// Ajusta estos dos valores en milisegundos para clavar la velocidad que buscas
const int PAUSA_CORTA = 550;   // Tiempo entre la 1ª nota y LA
const int PAUSA_LARGA = 900;   // Tiempo después de LA antes de repetir el par

void setup() {
  DO.write(REPOSO);  DO.attach(9);
  RE.write(REPOSO);  RE.attach(8);
  MI.write(REPOSO);  MI.attach(7);
  FA.write(REPOSO);  FA.attach(6);
  SOL.write(REPOSO); SOL.attach(5);
  LA.write(REPOSO);  LA.attach(4);
  SI.write(REPOSO);  SI.attach(3);
  DO2.write(REPOSO); DO2.attach(2);

  delay(1000);
}

void tocar(Servo &motor, int anguloGolpe, int pausaRitmo) {
  motor.write(anguloGolpe); // Baja rápido a golpear
  delay(TIEMPO_BAJADA);     // Espera el impacto
  motor.write(REPOSO);      // Sube rápido para dejar vibrar la lámina
  delay(pausaRitmo);        // Espera el tiempo musical antes de la siguiente nota
}

void loop() {
  tocar(RE, 50, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(RE, 50, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(MI, 40, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(MI, 40, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(FA, 0, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(FA, 0, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(SOL, 0, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_LARGA);

  tocar(SOL, 0, PAUSA_CORTA);
  tocar(LA, 45, PAUSA_CORTA);
  tocar(MI, 40, PAUSA_CORTA); // Pausa antes de volver a empezar la melodía
}