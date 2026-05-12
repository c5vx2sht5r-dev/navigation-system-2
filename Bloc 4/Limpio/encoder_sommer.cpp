#ifdef MATLAB_MEX_FILE

      /* ===== SIMULATION MODE (MinGW) ===== */
      /* Todo vacío. Solo stubs válidos para Simulink. */

      long encoderCount = 0;


      void initEncoderSommer() {encoderCount = 0; }
      long  readCount() {  (*count) = encoderCount; }
      void  resetCount() {  encoderCount = 0; }

#else

      #include "encoder_sommer.h"  // Si lo incluyo en headers de SImulink Custom Codes --- da multiple definitions, si no lo incluyo aquí no compila

      // Pines del encoder
      const uint8_t ENC_PIN_A = 2;
      const uint8_t ENC_PIN_B = 3;

      // Variables globales
      volatile long encoderCount = 0;
      volatile uint8_t prevA = 0;
      volatile uint8_t prevB = 0;

      // Tabla Sommer (X4)
      const int8_t sommerTable[16] = {
      0, +1, -1,  0,
      -1,  0, +1,  0,
      +1,  0,  0, -1,
      0, -1, +1,  0
      };

      long  readCount() { 
            noInterrupts();
            long current = encoderCount;
            interrupts();

      return current;
      }

      void  resetCount() { 
            noInterrupts();
            encoderCount = 0;
            interrupts();
      }

      void  updateSommer() { 
            uint8_t A = digitalRead(ENC_PIN_A);
            uint8_t B = digitalRead(ENC_PIN_B);

            uint8_t index = (A << 3) | (B << 2) | (prevA << 1) | prevB;
            int8_t delta = sommerTable[index];

            encoderCount += delta;

            prevA = A;
            prevB = B;
      }

      void handleA() { updateSommer(); } 
      void  handleB() { updateSommer(); } 

      void initEncoderSommer() {
            pinMode(ENC_PIN_A, INPUT);
            pinMode(ENC_PIN_B, INPUT);

            prevA = digitalRead(ENC_PIN_A);
            prevB = digitalRead(ENC_PIN_B);

            attachInterrupt(digitalPinToInterrupt(ENC_PIN_A), handleA, CHANGE);
            attachInterrupt(digitalPinToInterrupt(ENC_PIN_B), handleB, CHANGE);
      }

#endif