#define L_ESQ 3 // D3
#define L_DIR 2 // D2
#define SHRP A2 // A2
#define PWMDIR 10 // D10
#define PWMESQ 11 // D11
#define ESQ_1 7 // D7
#define ESQ_2 8 // D8
#define DIR_1 12 // D12
#define DIR_2 4 // D4
#define liga A1 //A1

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

bool sensorSHRP(int v1)
{
  return(analogRead(v1)>310);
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

void fugirBordaDeLadinho()
{
  
}

void fugirBordaNaRezinha()
{
  
}

void ModoFullPistola()
{
  
}

void loop()
{
  int linha = digitalRead(L_DIR) + digitalRead(L_ESQ)*2;
  int sensor = sensorSHRP(SHRP);
  // estado 0 - padrão(procura) | estado 1 - esquerdo fora | estado 2 - direito fora | estado 3 - dois foras | estado 4 - modo ataque
  // pensando em executar ações baseado no estado do froggers e usar condições com millis() para definir um tempo para cada ação
  short int estadoFroggers = 0;
  // usar essas variáveis para o caso de usar millis()
  long int tempoRecuo = 0;
  long int tempoGiro = 0;
  long int tempoAtaque = 0;
  
  Serial.println(linha);
  
  switch (linha)
  {
    case 1: //esquerdo fora
      motorEsqRecuar(255,0);
      motorDirRecuar(127,0);
    break;
    case 2: // direito fora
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
