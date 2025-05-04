#include "DefinicoesDoSapo.h"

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