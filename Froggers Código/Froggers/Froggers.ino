#include <IRremote.h>

#define L_ESQ 3 // D3
#define L_DIR 2 // D2
#define SHRP A2 // A2
#define PWMDIR 10 // D10
#define PWMESQ 11 // D11
#define ESQ_1 7 // D7
#define ESQ_2 8 // D8
#define DIR_1 12 // D12
#define DIR_2 4 // D4
#define SENSOR_IR A1 //A1
#define STDBY_DRIVER 6 // D6

unsigned long baseMillis = 0;

struct Velocidades
{
	int Esq;
	int Dir;
};

Velocidades Vels;

// inicialização ir
IRrecv irrecv(SENSOR_IR);
decode_results results;

void motor(int vdir,int vesq)
{
	if (vdir>0)
	{
		digitalWrite(DIR_1, 0);
		digitalWrite(DIR_2, 1);
		analogWrite(PWMDIR, vdir);
	}
	else if (vdir < 0)
	{
		digitalWrite(DIR_1, 1);
		digitalWrite(DIR_2, 0);
		analogWrite(PWMDIR, (-1)*vdir);
	}
	if (vesq>0)
	{	
		digitalWrite(ESQ_1, 0);
		digitalWrite(ESQ_2, 1);
		analogWrite(PWMESQ, vesq);
	}
	else if (vesq < 0)
	{
		digitalWrite(ESQ_1, 1);
		digitalWrite(ESQ_2, 0);
		analogWrite(PWMESQ, (-1)*vesq);
	}
}

// qual motor tá andando // potencia // direção // delay
// 1 direita // 0 esquerda // 1 frente // 0 recuar
bool sensorSHRP(int v1)
{
	return(analogRead(v1)>310);
}

void LogicaFuga(bool* modoFuga, int ladoSensor)
{
	static bool start = 1; // static faz com que essa variavel só receba 1 uma vez aqui
	if (start == 1) // só restarta o timer quando start == 1
	{
		baseMillis = millis();
		start = 0; // não vai voltar aqui a não ser que start volte a ser 1
	}
	unsigned long tempoDecorrido = millis() - baseMillis;

	// para a condição lógica funcionar é necessário que o primeiro tempo seja sempre menor
	if (tempoDecorrido < 500)  // testar velocidades depois, testar tempo tbm 
	{
		Vels.Esq = -255;
		Vels.Dir = -255;
		*modoFuga = 1;
	}
	else if (tempoDecorrido < 1000)
	{
		if (ladoSensor == 0) // dois foras
		{
			Vels.Esq = -255; 
			Vels.Dir = 255;
		}
		else if (ladoSensor == 1) // esquerda fora
		{
			Vels.Esq = -255;
			Vels.Dir = 155;
		}
		else if (ladoSensor == 2) // direita fora
		{
			Vels.Esq = 155;
			Vels.Dir = -255;
		}
		*modoFuga = 1;
	}
	else
	{
		start = 1; // start volta a ser 1
		*modoFuga = 0; // sai do modo fuga
	}
}

void setup()
{
  // setup sensores 
	pinMode(L_ESQ,INPUT);
	pinMode(L_DIR,INPUT);
	pinMode(SHRP,INPUT);

  // iniciar sensor ir
  IrReceiver.begin(SENSOR_IR);
	 
  // setup driver motor
  pinMode(STDBY_DRIVER, OUTPUT);
  pinMode(PWMESQ,OUTPUT);
	pinMode(ESQ_1,OUTPUT);
	pinMode(ESQ_2,OUTPUT);
  pinMode(PWMDIR,OUTPUT);
	pinMode(DIR_1,OUTPUT);
	pinMode(DIR_2,OUTPUT);
	
  // iniciar com o driver desligado
  digitalWrite(STDBY_DRIVER, LOW);

	Serial.begin(9600);

  Vels.Esq = 0;
  Vels.Dir = 0;
}

void loop()
{
  static bool ligado = 0;
  int botao;
	
  int linha = digitalRead(L_DIR) + digitalRead(L_ESQ)*2;
	int sensor = sensorSHRP(SHRP);
  
	static int last_memoria = 0;
	static bool modoFuga = 0;

  /* debugar sensor ir
    if (IrReceiver.decode()) 
    {
      Serial.println("Received IR signal:");
      Serial.print("Protocol: ");
      Serial.println(IrReceiver.decodedIRData.protocol);
      Serial.print("Botao: ");
      Serial.println(IrReceiver.decodedIRData.command);
      Serial.print("Address: ");
      Serial.println(IrReceiver.decodedIRData.address);
      Serial.println();
      IrReceiver.resume();
    }
  */

  if (IrReceiver.decode())
  {
    if (IrReceiver.decodedIRData.protocol != UNKNOWN)
    {
      botao = IrReceiver.decodedIRData.command;
      Serial.print("Botao recebido: ");
      Serial.println(botao);

      if (botao == 1 || botao == 12)
      {
        ligado = 1;
        digitalWrite(STDBY_DRIVER, HIGH); // testando se o stdby vai ligar o motor
      }
      else if (botao == 2 || botao == 24)
      {
        ligado = 0;
        digitalWrite(STDBY_DRIVER, LOW); // testando se o stdby vai desligar o motor
      }
    }
    IrReceiver.resume(); // Liberar para o próximo sinal 
  }
	Serial.println(linha);

	if (ligado)
  {
    if (modoFuga == 1 || linha != 3)
        LogicaFuga(&modoFuga, linha);
    else
    {
      switch (sensorSHRP(SHRP)) // chamar a função aqui ?
      {
        case 1: //positive to cocaine
          if (modoFuga == 0) // só faz algo se estiver fora da borda
          {
            Vels.Esq = 255;
            Vels.Dir = 255;
          }
        break;
        case 0: //negative to cocaine
          if (modoFuga == 0) // só faz algo se estiver fora da borda
          {
            Vels.Dir = 200; // velocidades de teste
            Vels.Esq = -200;
            if(last_memoria == 1)  // falta implementar essa ideia
            {
              //ultima dectecção na esquerda, buscar na direita
            }
            else if(last_memoria == 2)
            {
              //ultima dectecção na direita, buscar na esquerda
            }
          }
        break;
      }
    }
  }
  else
  {
    Vels.Esq = 0;
    Vels.Dir = 0;
  }
   motor(Vels.Dir,Vels.Esq);
}
