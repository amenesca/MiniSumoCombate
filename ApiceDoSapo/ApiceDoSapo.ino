#include "DefinicoesDoSapo.h"

// *********** Servo *********** //
Servo Bandeiras;
// *********** Servo *********** //

void setup()
{
	Serial.begin(115200);
  Serial.println("iniciando"); // debug
  
// ********************** SETUP VLs ********************** //
  Wire.begin();
  
  pinMode(XSHUT_Sensor1, OUTPUT);
  //Serial.println("antes do setadress"); // debug
  delay(10);
  VLdir.setAddress(Sensor2_endereco);
  //Serial.println("antes do xshut"); // debug
  pinMode(XSHUT_Sensor1, INPUT);
  delay(10);
  
  VLesq.setAddress(Sensor1_endereco);
  //Serial.println("antes do vl init"); // debug
  VLdir.init();
  VLesq.init();
  //Serial.println("dps vl init"); // debug
  VLdir.setTimeout(10);
  VLesq.setTimeout(10);

  VLdir.startContinuous();
  VLesq.startContinuous();
// *********************** SETUP Vls ********************** //
  
// ****** SETUP SENSORES ****** //
	pinMode(QRE_ESQ,INPUT);
	pinMode(QRE_DIR,INPUT);
	pinMode(SHRP,INPUT);
// ****** SETUP SENSORES ****** //

// ******* INICIAR RECEPTOR IR ******* //
  IrReceiver.begin(RECEPTOR_IR);
// ******* INICIAR RECEPTOR IR ******* //
	 
// ****** SETUP DRIVER MOTOR ****** //
  pinMode(STDBY_DRIVER, OUTPUT);
  pinMode(PWMESQ,OUTPUT);
	pinMode(ESQ_1,OUTPUT);
	pinMode(ESQ_2,OUTPUT);
  pinMode(PWMDIR,OUTPUT);
	pinMode(DIR_1,OUTPUT);
	pinMode(DIR_2,OUTPUT);
  digitalWrite(STDBY_DRIVER, LOW); // iniciar com os motores desligados
// ****** SETUP DRIVER MOTOR ****** //

// *********** Servo *********** //
  Bandeiras.attach(PINO_SERVO);
  Bandeiras.write(0);
// *********** Servo *********** //

  Serial.println("fim do setup");
}

void loop()
{
  // ******** variaveis logicaFuga() ******** //
  static int modoFuga = 0;
  static int linha = 3;
  static int last_memoria = 1;
  // *************************************** //
  linha = testarQRE(QRE_DIR) + testarQRE(QRE_ESQ)*2;
  
  IRreceiver(&Bandeiras);
  //debugSensoresSapo();

    if (modoFuga == 1 || linha != 3) //modo fuga = 1 ou linha = 3 significa borda
      LogicaFuga(&modoFuga, &linha, &last_memoria);
    else //dentro da arena, ativar busca ou ataque
    {
      switch (sensorSHRP(SHRP)) // a depender da detecção do sensor central (prioridade)
      {
        case 1: //positive to cocaine
          if (modoFuga == 0) // só faz algo se estiver fora da borda
          {
            if(analogRead(SHRP)>420){ //aumenta a velocidade quando perto do alvo
              velDir = 255;
              velEsq = 255;
            }
            else if(analogRead(SHRP)>200){ //ataca em velocidade baixa de longe para evitar cair
              velDir = 170;
              velEsq = 170;
            }
          }
        //  start = 1;
        //  modoFuga = 0;
        break;
        case 0: //negative to cocaine
          if (modoFuga == 0) // só faz algo se estiver fora da borda talvez não precise pelo if modofuga == 1
          {
            int VLESQ = VLX(esq);
            int VLDIR = VLX(dir);
            int VLX =  VLDIR + VLESQ*2;
            switch(VLX){
              case 1://VL direito detectando, ir pra direita
                velDir = 120;
                velEsq = -120;
              break;
              case 2://VL esquerdo detectando, ir pra esquerda
                velDir = -120;
                velEsq = 120;
              break;
              case 3:
                if(VLESQ> VLDIR){//menor distancia na direita, ir para direita
                  velDir = -120;
                  velEsq = 120;
                }
                else{//menor distancia na esquerda, ir para esquerda
                  velDir = 120;
                  velEsq = -120;
                }
              break;
              default://nenhuma detecção pelos VLs, modo de busca
                if(last_memoria == 1){//buscar para a direita, linha vista pela ultima vez na esquerda
                velDir = 100;
                velEsq = 150;
                  }
                else if(last_memoria == 2){//buscar para a esquerda, linha vista pela ultima vez na direita
                velDir = 150;
                velEsq = 100;
                  }
                break;
            }
          }
        break;
      }
    }
    mot(velDir,velEsq);
}