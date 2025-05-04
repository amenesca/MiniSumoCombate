#include "DefinicoesDoSapo.h"

// *************** full debug zilmer edition ***************** //
void debugSensoresSapo()
{
  Serial.print((String)"TestarQREDir" + testarQRE(QRE_DIR) + "\t TestarQreESQ" + testarQRE(QRE_ESQ) + "\tVLEsq " + VLesq.readRangeContinuousMillimeters() + "\tSHARP " + analogRead(SHRP) + "\tVLdir " + VLdir.readRangeContinuousMillimeters() +"\n");
  delay(150);
}
// *********************************************************** //


// ************* Debug logicaFuga() ***************** //

void debugLogicaFuga(unsigned long tempoDecorrido, int lado) 
{
  Serial.print("Tempo decorrido: ");
  Serial.println(tempoDecorrido);
  Serial.print("linha: ");
  Serial.println(lado);
}
// *************************************************** //

// ************** Debug IrReceiver() **************** //
void debugIrReceiver(int botao)
{
  Serial.print("Botao recebido: ");
  Serial.println(botao);
}