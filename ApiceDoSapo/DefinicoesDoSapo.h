#ifndef DEFINICOESDOSAPO_H
#define DEFINICOESDOSAPO_H

#include <IRremote.h>
#include <Wire.h>
#include <VL53L0X.h>

// **** Config motores **** //
#define PWMDIR 5  
#define PWMESQ 6  
#define ESQ_1 8  
#define ESQ_2 7  
#define DIR_1 4   
#define DIR_2 3
#define STDBY_DRIVER 2
// ************************ //

// ***** Sensores *****  //
#define QRE_ESQ A0
#define QRE_DIR A1
#define SHRP A2
#define RECEPTOR_IR 12

// ******* Config VLs ******* //
VL53L0X VLesq, VLdir;
#define XSHUT_Sensor1 10
#define Sensor1_endereco 42
#define Sensor2_endereco 43

// **** VLX() **** //
int dir = 1;
int esq = 0;
// ************* //

// **** mot() **** //
int velEsq = 0;
int velDir = 0;
// ************* //

// ******** logicaFuga() ******** //
unsigned long baseMillis = 0;
int start = 1;
int modoFuga = 0;
int linha = 3;
int last_memoria = 1;
// **************************** //
#endif
