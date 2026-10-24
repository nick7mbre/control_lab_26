/*
  Test motori + servo - Arduino Engineering Kit Rover
  Scheda: MKR WiFi 1010 + MKR Motor Carrier
  Libreria: MKRMotorCarrier (Gestione librerie -> "Arduino MKR Motor Carrier")

  Cosa fa:
   1) Motore M1 avanti, indietro, stop
   2) Motore M2 avanti, indietro, stop
   3) Servo (porta SERVO3) da 0 a 180 gradi e ritorno

  IMPORTANTE:
   - Alimenta il carrier con la batteria (il solo USB non basta per i motori)
   - Solleva il rover da terra durante il test (ruote libere)
   - Se il servo e' collegato a un'altra porta, cambia servo3 in servo1/2/4
   - Se un motore e' su un'altra porta, cambia M1/M2 in M3/M4
*/

#include <MKRMotorCarrier.h>

const int VELOCITA = 40;  // duty cycle da -100 a 100 (parti basso)
const int PAUSA = 2000;   // ms

void setup() {
  Serial.begin(115200);
  unsigned long t = millis();
  while (!Serial && millis() - t < 3000)
    ;  // attende il monitor seriale max 3 s

  Serial.println("Avvio test rover...");

  if (controller.begin()) {
    Serial.println("MKR Motor Carrier connesso");
    Serial.print("Versione firmware: ");
    Serial.println(controller.getFWVersion());
  } else {
    Serial.println("Impossibile collegarsi al Motor Carrier! Controlla il montaggio e la batteria.");
    while (1)
      ;
  }

  // Reset dei controller (consigliato dopo begin)
  controller.reboot();
  delay(500);

  Serial.print("Tensione batteria: ");
  Serial.println(battery.getRaw() / 77);  // valore approssimato in V
}

// Imposta la velocita' del motore 1 o 2 (senza dipendere dal nome del tipo della libreria)
void impostaMotore(int numero, int duty) {
  if (numero == 1) {
    M1.setDuty(duty);
  } else {
    M2.setDuty(duty);
  }
}

void provaMotore(int numero) {
  Serial.print("Motore M");
  Serial.print(numero);
  Serial.println(" avanti");
  impostaMotore(numero, VELOCITA);
  delay(PAUSA);

  Serial.print("Motore M");
  Serial.print(numero);
  Serial.println(" stop");
  impostaMotore(numero, 0);
  delay(1000);

  Serial.print("Motore M");
  Serial.print(numero);
  Serial.println(" indietro");
  impostaMotore(numero, -VELOCITA);
  delay(PAUSA);

  Serial.print("Motore M");
  Serial.print(numero);
  Serial.println(" stop");
  impostaMotore(numero, 0);
  delay(1000);
}

void loop() {
  // --- Motori ---
 // provaMotore(1);
  provaMotore(2);

  /* --- Servo ---
  Serial.println("Servo: 0 -> 180 gradi");
  for (int angolo = 0; angolo <= 180; angolo += 10) {
    servo3.setAngle(angolo);
    delay(150);
  }
  delay(500);

  Serial.println("Servo: 180 -> 0 gradi");
  for (int angolo = 180; angolo >= 0; angolo -= 10) {
    servo3.setAngle(angolo);
    delay(150);
  }
*/
  Serial.println("--- Ciclo completato, ricomincio tra 5 secondi ---");
  delay(5000);
}
