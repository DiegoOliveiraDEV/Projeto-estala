// Notas

unsigned int DO = 262;

unsigned int RE = 294;

unsigned int MI = 330;

unsigned int FA = 349;

unsigned int SOL = 392;

unsigned int LA = 440;

unsigned int SI = 494 ;

//Som e Botão

int buzzer = 9 ;

int botaoDO = 1;

int botaoRE = 2;

int botaoMI = 0;

int botaoFA = 4;

int botaoSOL = 5;

int botaoLA = 6;

int botaoSI = 7;

void setup(){

pinMode(buzzer, OUTPUT);

pinMode(botaoDO, INPUT_PULLUP);

pinMode(botaoRE, INPUT_PULLUP);

pinMode(botaoMI, INPUT_PULLUP);

pinMode(botaoFA, INPUT_PULLUP);

pinMode(botaoSOL, INPUT_PULLUP);

pinMode(botaoLA, INPUT_PULLUP);

pinMode(botaoSI, INPUT_PULLUP);

}

void loop (){

//Funcionamento

if (digitalRead(botaoDO) == LOW){

tone(buzzer, DO);

delay(100);

}

else if(digitalRead(botaoRE) == LOW){

tone(buzzer, RE);

delay(100);


}

else if(digitalRead(botaoMI) == LOW){

tone(buzzer, MI);

delay(100);

}

else if(digitalRead(botaoFA) == LOW){

tone(buzzer, FA);

delay(100);
}

else if(digitalRead(botaoSOL) == LOW){

tone(buzzer, SOL);

delay(100);

}

else if(digitalRead(botaoLA) == LOW){

tone(buzzer, LA);

delay(100);

}

else if(digitalRead(botaoSI) == LOW){

tone(buzzer, SI);

delay(100);

}

else{

noTone(buzzer);

}

}