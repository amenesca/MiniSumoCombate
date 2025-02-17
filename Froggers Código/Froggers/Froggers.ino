#define MDIR_A 9
#define MDIR_B 10
#define MESQ_A 5
#define MESQ_B 6
#define L_ESQ A1
#define L_DIR A2
#define SHRP A3


void setup() {
pinMode(MDIR_A,OUTPUT);
pinMode(MDIR_B,OUTPUT);
pinMode(MESQ_A,OUTPUT);
pinMode(MESQ_B,OUTPUT);
Serial.begin(9600);
}

void mov(int VDIR_A,int VDIR_B,int VESQ_A,int VESQ_B, int t){
analogWrite(MDIR_A,VDIR_A);
analogWrite(MDIR_B,VDIR_B);
analogWrite(MESQ_A,VESQ_A);
analogWrite(MESQ_B,VESQ_B);
delay(t);
}

bool sensor() {
  return(analogRead(SHRP)>310);
}

void loop() {
int linha = digitalRead(L_DIR) + digitalRead(L_ESQ)*2;
int sensor = digitalRead(SHRP);
Serial.println(linha);

switch (linha){
case 1://esquerdo fora
mov(0,0,0,0,10);

break;
case 2:// direito fora
mov(0,0,0,0,10);

break;
case 3:// todos na arena, felicidade

mov(255,0,255,0,10);
    /*digitalWrite(ledv,LOW);
      switch (sensor) {
      case 1://positive to cocaine
      break;
      case 0: //negative to cocaine
      break;
      }*/
break;
default://FUnDEU
mov(0,0,0,0,10);

break;
}
}