#include "DefinicoesDoSapo.h"

// dir == 1;
// esq == 0;

bool VLX(int vl)
{
  if(vl == 1)
  {
    return(VLdir.readRangeContinuousMillimeters()<220);
  }
  if(vl == 0)
  {
    return(VLesq.readRangeContinuousMillimeters()<250);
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

void IRreceiver(Servo* bandeiras)
{
  if (IrReceiver.decode())
  {
    if (IrReceiver.decodedIRData.protocol != UNKNOWN)
    {
      int botao = IrReceiver.decodedIRData.command;
      // debugIrReceiver(botao);

      if (botao == 1 || botao == 12)
      {
        digitalWrite(STDBY_DRIVER, HIGH); // testando se o stdby vai ligar o motor
        bandeiras->write(90);
      }
      else if (botao == 2 || botao == 24)
      {
        digitalWrite(STDBY_DRIVER, LOW); // testando se o stdby vai desligar o motor
        bandeiras->write(0);
      }
    }
    IrReceiver.resume(); // Liberar para o próximo sinal 
  }
}