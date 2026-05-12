#pragma once

#ifdef MATLAB_MEX_FILE

    // Contador global accesible desde Simulink
    extern long encoderCount;

    // Prototipos
    long  readCount();
    void initEncoderSommer();
    void  resetCount();

#else

    #include <Arduino.h>

    // Pines del encoder
    //const uint8_t ENC_PIN_A = 2;
    //const uint8_t ENC_PIN_B = 3;

    // Contador global accesible desde Simulink
    extern volatile long encoderCount;

    // Estados previos
    extern volatile uint8_t prevA;
    extern volatile uint8_t prevB;

    // Tabla de Sommer (X4)
    extern const int8_t sommerTable[16];

    // Prototipos
    void updateSommer();
    long readCount();
    void resetCount();
    void initEncoderSommer();

    void handleA();
    void handleB();

#endif