#define L_ESQ 6 // D3
#define L_DIR 5 // D2
#define SHRP 21 // A2
#define PWMDIR 13 // D10
#define PWMESQ 14 // D11
#define ESQ_1 10 // D7
#define ESQ_2 11 // D8
#define DIR_1 15 // D12
#define DIR_2 7 // D4
#define liga 20 //A1 aço

// qual motor tá andando // potencia // direção // delay
// 1 direita // 0 esquerda // 1 frente // 0 recuar
void controlMotor(bool motor, bool direction, int potencia, int delA)
{
  if (motor) // direita
  {
    digitalWrite(DIR_1, direction);
    digitalWrite(DIR_2, !direction);
    analogWrite(PWMDIR, potencia);
      
  }
  else // esquerda
  {
    digitalWrite(ESQ_1, direction);
    digitalWrite(ESQ_2, !direction);
    analogWrite(PWMESQ, potencia);
  }
  delay(delA);
}

void motorEsqAvancar(int potencia,int deLA)
{
  controlMotor(0, 1, potencia, deLA);
}

void motorEsqRecuar(int potencia,int deLA)
{
  controlMotor(0, 0, potencia, deLA);
}

void motorDirAvancar(int potencia, int deLA)
{
  controlMotor(1, 1, potencia, deLA);
}

void motorDirRecuar(int potencia, int deLA)
{
  controlMotor(1, 0, potencia, deLA);
}

void setup()
{
  pinMode(L_ESQ,INPUT);
  pinMode(L_DIR,INPUT);
  pinMode(SHRP,INPUT);
  pinMode(PWMDIR,OUTPUT);
  pinMode(PWMESQ,OUTPUT);
  pinMode(ESQ_1,OUTPUT);
  pinMode(ESQ_2,OUTPUT);
  pinMode(DIR_1,OUTPUT);
  pinMode(DIR_2,OUTPUT);
  pinMode(liga,INPUT);
  Serial.begin(9600);
}

// void mov(int VDIR_A,int VDIR_B,int VESQ_A,int VESQ_B, int t){
// analogWrite(MDIR_A,VDIR_A);
// analogWrite(MDIR_B,VDIR_B);
// analogWrite(MESQ_A,VESQ_A);
// analogWrite(MESQ_B,VESQ_B);
// delay(t);
// }

bool sensorSHRP(int v1)
{
  return(analogRead(v1)>310);
}

void loop()
{
  int linha = digitalRead(L_DIR) + digitalRead(L_ESQ)*2;
  int sensor = sensorSHRP(SHRP);
  Serial.println(linha);

  switch (linha)
  {
    case 1://esquerdo fora
      motorEsqRecuar(255,0);
      motorDirRecuar(127,0);
    break;
    case 2:// direito fora
      motorEsqRecuar(127,0);
      motorDirRecuar(255,0);
    break;
    case 3:// todos na arena, felicidade ATAQUE
      switch (sensorSHRP(SHRP)) // chamar a função aqui ?
      {
        case 1: //positive to cocaine
          motorEsqAvancar(255,0);
          motorDirAvancar(255,0);
        break;
        case 0: //negative to cocaine
          motorEsqAvancar(200,0);
          motorDirAvancar(255,0);
        break;
      }
    break;
    default: // Dois fora da arena, FUNDEU
      motorEsqRecuar(255,0);
      motorDirRecuar(255,0);
    break;
  }
}
