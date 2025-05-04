#include <IRremote.h>
#include <Wire.h>
#include <VL53L0X.h>

#define QRE_ESQ A0
#define QRE_DIR A1
#define SHRP A2
#define PWMDIR 5 // 
#define PWMESQ 6 // 
#define ESQ_1 8 // 
#define ESQ_2 7 // 
#define DIR_1 4 //  
#define DIR_2 3//
#define SENSOR_IR 12
#define STDBY_DRIVER 2

#define XSHUT_Sensor1 10

VL53L0X VLesq, VLdir;

#define Sensor1_endereco 42
#define Sensor2_endereco 43

// **** VLX **** //
int dir = 1;
int esq = 0;
// ************* //

// **** mot **** //
int velEsq = 0;
int velDir = 0;
// ************* //

// **** logicaFuga **** //
unsigned long baseMillis = 0;
int start = 1;
int modoFuga = 0;
// ******************** //

void mot(int v_dir,int v_esq)
{
 	if (v_dir>=0)
 	{
 		
    digitalWrite(DIR_1,LOW);
 		digitalWrite(DIR_2,HIGH);
 		analogWrite(PWMDIR,v_dir);
 	}
 	else if (v_dir<0)
 	{
 		digitalWrite(DIR_1,HIGH);
 		digitalWrite(DIR_2,LOW);
 		analogWrite(PWMDIR,(-1)*v_dir);
 	}
 	if (v_esq>=0)
 	{	
 		digitalWrite(ESQ_1,HIGH);
 		digitalWrite(ESQ_2,LOW);
 		analogWrite(PWMESQ,v_esq);
 	}
 	else if (v_esq<0)
 	{
    digitalWrite(ESQ_1,LOW);
 		digitalWrite(ESQ_2,HIGH);
 		analogWrite(PWMESQ,(-1)*v_esq);
	}
}

// ******************************************************************** //
// Controla a lógica de fuga quando o robô detecta a borda da arena
// Parâmetros:
// - modoFuga: Ponteiro para indicar se o robô está no modo de fuga
// - ladoSensor: Indica qual sensor de linha detectou a borda (0: ambos, 1: esquerda, 2: direita)
// - last_memoria: Ponteiro para armazenar a última direção de fuga
void LogicaFuga(int ladoSensor, int* last_memoria)
{
	static int linha = 0;
	if (start == 1) // só restarta o timer quando start == 1
	{
		baseMillis = millis();
		linha = ladoSensor;
		start = 0; // não vai voltar aqui a não ser que start volte a ser 1
    modoFuga = 1;
	}
	unsigned long tempoDecorrido = millis() - baseMillis;

	//Serial.print("TEmpo decorrido: ");
	//Serial.println(tempoDecorrido);
	//Serial.print("linha: ");
	//Serial.println(ladoSensor);

  if (tempoDecorrido < 280)  //200 tava bom
	{
    velDir = -220;
    velEsq = -220;
		modoFuga = 1;
	}
	else if (tempoDecorrido < 600) // 650 ta bom
	{
		if (linha == 0) // dois foras
		{
      velDir = 120;
      velEsq = -120;
			*last_memoria = 1;
		}
		else if (linha == 1) // esquerda fora
		{
      velDir = 140;
      velEsq = -80;
			*last_memoria = 2;
		}
		else if (linha == 2) // direita fora
		{
			velDir = -90;
      velEsq = 140;
      *last_memoria = 1;
		}
		modoFuga = 1;
	}
	else
	{
		start = 1; // start volta a ser 1
		modoFuga = 0; // sai do modo fuga
		velDir = velDir/2;
    velEsq = velEsq/2;
	}
}

void setup()
{// config VL
	Serial.begin(115200);
  Serial.println("iniciando");
  Wire.begin();
  
  pinMode(XSHUT_Sensor1, OUTPUT);
  //Serial.println("antes do setadress");
  delay(10);
  VLdir.setAddress(Sensor2_endereco);
  //Serial.println("antes do xshut");
  pinMode(XSHUT_Sensor1, INPUT);
  delay(10);
  
  VLesq.setAddress(Sensor1_endereco);
  //Serial.println("antes do vl init");
  VLdir.init();
  VLesq.init();
  //Serial.println("dps vl init");
  VLdir.setTimeout(15);
  VLesq.setTimeout(15);

  VLdir.startContinuous();
  VLesq.startContinuous();
  
  // setup sensores 
	pinMode(QRE_ESQ,INPUT);
	pinMode(QRE_DIR,INPUT);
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
  Serial.println("fim do setup");
}
/*
void lerSensores() {
  int measure1 = VLesq.readRangeContinuousMillimeters() * 0.1;
  int measure2 = VLdir.readRangeContinuousMillimeters() * 0.1;

  Serial.print("Sensor 1: ");
  Serial.print(measure1);
  Serial.println(" cm");

  Serial.print("Sensor 2: ");
  Serial.print(measure2);
  Serial.println(" cm");
}*/

bool VLX(int vl){
  if(vl == 1){
    return(VLdir.readRangeContinuousMillimeters()<220);
  }
  if(vl == 0){
    return(VLesq.readRangeContinuousMillimeters()<250);//180 funcionou
  }
}

bool testarQRE(int qre)
{
	return (analogRead(qre) > 750);
  
}

bool sensorSHRP(int v1)
{
	return(analogRead(v1)>200);//analogRead(v1)>200
}

void loop()
{
	// zilmer debug **********************************
  //Serial.println((String) "QRE_D " + analogRead(QRE_DIR) + "\tQRE_E " + analogRead(QRE_ESQ) + "\tVLEsq " + VLesq.readRangeContinuousMillimeters() + "\tSHARP " + analogRead(SHRP) + "\tVLdir " + VLdir.readRangeContinuousMillimeters() +"\t veldir" + velDir + "\t velesq" + velEsq + "\n");

	//Serial.println((String) "QRE_D " + digitalRead(QRE_DIR) + "\tQRE_E " + digitalRead(QRE_ESQ) + "\tVLEsq " + VLesq.readRangeContinuousMillimeters() + "\tSHARP " + analogRead(SHRP) + "\tVLdir " + VLdir.readRangeContinuousMillimeters() +"\n");
//Serial.print((String) "TestarQREDir" + testarQRE(QRE_DIR) + "\t TestarQreESQ" + testarQRE(QRE_ESQ) + "\n");
 //delay(150);
	// *********************************************
  int botao;
	
  int linha = testarQRE(QRE_DIR) + testarQRE(QRE_ESQ)*2;
	int sensor = sensorSHRP(SHRP);
  
	static int last_memoria = 1;

  if (IrReceiver.decode())
  {
    if (IrReceiver.decodedIRData.protocol != UNKNOWN)
    {
      botao = IrReceiver.decodedIRData.command;
      //Serial.print("Botao recebido: ");
      //Serial.println(botao);

      if (botao == 1 || botao == 12)
      {
        digitalWrite(STDBY_DRIVER, HIGH); // testando se o stdby vai ligar o motor
      }
      else if (botao == 2 || botao == 24)
      {
        digitalWrite(STDBY_DRIVER, LOW); // testando se o stdby vai desligar o motor
      }
    }
    IrReceiver.resume(); // Liberar para o próximo sinal 
  }
    if (modoFuga == 1 || linha != 3)
      LogicaFuga(linha, &last_memoria);
    else //dentro da arena, ativar busca ou ataque
    {
      switch (sensorSHRP(SHRP)) // a depender da detecção do sensor central
      {
        case 1: //positive to cocaine
          if (modoFuga == 0) // só faz algo se estiver fora da borda
          {
            if(analogRead(SHRP)>420){ //aumenta a velocidade quando perto do alvo
              velDir = 255;
              velEsq = 255;
            }
            else if(analogRead(SHRP)>200){ //ataca em velocidade baixa de longe p evitar cair
              velDir = 170;
              velEsq = 10;
            }
          }
        //  start = 1;
        //  modoFuga = 0;
        break;
        case 0: //negative to cocaine
          int detVlEsq = VLX(esq);
          int detVlDir = VLX(dir);
          if (modoFuga == 0) // só faz algo se estiver fora da borda talvez não precise pelo if modofuga == 1
          {
            //Serial.println((String)"Vl esq: " + VLX(esq) + "\t Vl Dir: " + VLX(dir));
            if(detVlEsq == 1 && detVlDir == 0) //100
						{
              //virar p esquerda
							velDir = -120;
              velEsq = 120;
              //Serial.println("entrou aqui esquerda");
							//last_memoria = 1; // esquerda
            }
            if(detVlEsq == 0 && detVlDir == 1) //001
						{
            //virar p direita
              velDir = 120;
              velEsq = -120;
              //Serial.println("entrou aqui direita");

							//last_memoria = 2; // direita
            }
            if(detVlEsq == detVlDir){//101 e 000, os valores dos vls sao iguais
              //busca
              if(last_memoria == 1)
							{
                //Serial.print("\tbusca 1");
              //ultima dectecção na esquerda, buscar na direita
							velDir = 100;
              velEsq = 150;
              }
              else if(last_memoria == 2){
              //ultima dectecção na direita, buscar na esquerda
						  velDir = 150;
              velEsq = 100;
              //Serial.print("\tbusca 2\n");
              }
            }
            /*
            000 busca
            001 virar p direita
            010 ataque
            011 ataque
            100 virar p esq
            101 busca
            110 ataque
            111 ataque
            */
          }
        break;
      }
    }
    mot(velDir,velEsq);
//    delay(20);
}
