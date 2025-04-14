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

unsigned long baseMillis = 0;

struct Velocidades {
	int Esq;
	int Dir;
};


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

Velocidades LogicaFuga(bool* modoFuga, int ladoSensor)
{
	static bool start = 1;
	if (start == 1)
	{
		baseMillis = millis();
		start = 0;
	}
	unsigned long tempoDecorrido = millis() - baseMillis;
	Velocidades vels;

	if (tempoDecorrido < 500)  // testar velocidades depois
	{
		vels.Esq = -255;
		vels.Dir = -255;
		*modoFuga = 1;
	}
	else if (tempoDecorrido < 1000)
	{
		if (ladoSensor == 0) // dois foras
		{
			vels.Esq = -255; 
			vels.Dir = 255;
		}
		else if (ladoSensor == 1) // esquerda fora
		{
			vels.Esq = -255;
			vels.Dir = 155;
		}
		else if (ladoSensor == 2) // direita fora
		{
			vels.Esq = 155;
			vels.Dir = -255;
		}
		*modoFuga = 1;
	}
	else
	{
		start = 1;
		*modoFuga = 0;
	}

	return(vels);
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

void loop()
{
	int linha = digitalRead(L_DIR) + digitalRead(L_ESQ)*2;
	int sensor = sensorSHRP(SHRP);

	static int last_memoria = 0;
	static bool modoFuga = 0;
	Velocidades Vels;

	Serial.println(linha);
	// estado: memoria da linha, caso detecte a linha na esquerda fazer
	// a busca pra direita para evitar a linha 
	if (modoFuga == 1 || linha != 3)
			Vels = LogicaFuga(&modoFuga, linha);
	else
	{
		switch (sensorSHRP(SHRP)) // chamar a função aqui ?
		{
			case 1: //positive to cocaine
				Vels.Esq = 255;
				Vels.Dir = 255;
			break;
			case 0: //negative to cocaine
				if (modoFuga == 0)
				{
					Vels.Dir = 100;
					Vels.Esq = -100;
				}
				if(last_memoria == 1)
				{
					//ultima dectecção na esquerda, buscar na direita
				}
				else if(last_memoria == 2)
				{
					//ultima dectecção na direita, buscar na esquerda
				}
			break;
		}
	}
	motor(Vels.Dir,Vels.Esq);
}
