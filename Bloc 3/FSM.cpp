/* --------------------------------------------------
 * 1. Definir los estados
 * -------------------------------------------------- */
enum State {
  STATE_IDLE,
  STATE_BLINK,
  STATE_ERROR
};

/* --------------------------------------------------
 * 2. Estado actual + variables de temporización
 * -------------------------------------------------- */
State currentState = STATE_IDLE;

unsigned long previousMillis = 0;
const unsigned long intervalNormal = 500;  // ms
const unsigned long intervalError  = 150;  // ms

const int ledPin = 13;

/* --------------------------------------------------
 * 3. Setup típico de Arduino
 * -------------------------------------------------- */
void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

/* --------------------------------------------------
 * 4. Máquina de estados dentro de loop()
 * -------------------------------------------------- */
void loop() {

  unsigned long now = millis();

  switch (currentState)
  {
    case STATE_IDLE:
      digitalWrite(ledPin, LOW);
      Serial.println("Estado: IDLE");

      // Ejemplo: cambiar a BLINK a los 3 segundos
      if (now > 3000) {
        currentState = STATE_BLINK;
      }
      break;

    case STATE_BLINK:
      Serial.println("Estado: BLINK");

      if (now - previousMillis >= intervalNormal) {
        previousMillis = now;
        digitalWrite(ledPin, !digitalRead(ledPin)); // toggle
      }

      // Ejemplo: pasar a ERROR a los 10 s
      if (now > 10000) {
        currentState = STATE_ERROR;
      }
      break;

    case STATE_ERROR:
      Serial.println("Estado: ERROR");

      if (now - previousMillis >= intervalError) {
        previousMillis = now;
        digitalWrite(ledPin, !digitalRead(ledPin)); // toggle rápido
      }

      // Ejemplo: volver a IDLE si pulsamos algo o condición
      // currentState = STATE_IDLE;
      break;

    default:
      currentState = STATE_IDLE;
      break;
  }
}