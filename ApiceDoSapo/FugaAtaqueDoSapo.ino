#include "DefinicoesDoSapo.h"

// ******************************************************************** //
// Controla a lógica de fuga quando o robô detecta a borda da arena
// Parâmetros:
// - modoFuga: Ponteiro para indicar se o robô está no modo de fuga
// - linha: sensor que detectou a borda
// - ladoSensor: Indica qual sensor de linha detectou a borda (0: ambos, 1: esquerda, 2: direita)
// - last_memoria: Ponteiro para armazenar a última direção de fuga
void LogicaFuga(int* modoFuga, int* linha, int* last_memoria)
{
	static unsigned long baseMillis = 0;
  static int start = 1;
	static int ladoSensor = 0;

	if (start == 1) // só restarta o timer quando start == 1
	{
		baseMillis = millis();
		ladoSensor = linha;
		start = 0; // não vai voltar aqui a não ser que start volte a ser 1
    *modoFuga = 1;
	}
	unsigned long tempoDecorrido = millis() - baseMillis;

/* ---------------DEBUG ---------------- */
	// debugLogicaFuga(tempoDecorrido, ladoSensor);
/* ---------------DEBUG ---------------- */

  if (tempoDecorrido < 200)  // 280 ta bom
	{
    velDir = -220;
    velEsq = -220;
		*modoFuga = 1;
	}
	else if (tempoDecorrido < 520) // 600 ta bom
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
		*modoFuga = 1;
	}
	else
	{
		start = 1; // start volta a ser 1
		*modoFuga = 0; // sai do modo fuga
		velDir = velDir/2; // transição de velocidade suave
    velEsq = velEsq/2; // transição de velocidade suave
	}
}