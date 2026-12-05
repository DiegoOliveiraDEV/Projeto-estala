// INCLUSÃO DE BIBLIOTECAS sdsdfsdf
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

// DEFINIÇÕES DE PINOS
#define pinRx 10
#define pinTx 11
#define button 3
#define poten A0

// DEFINIÇÕES
#define volumeMP3 15

// INSTANCIANDO OBJETOS
SoftwareSerial playerMP3Serial(pinRx, pinTx);
DFRobotDFPlayerMini playerMP3;

// DECLARAÇÃO DE VARIÁVEIS
bool estadoAnteriorBotao1 = HIGH;
int pastaAtual = 1;
int pastaTotal = 11;
int faixaAtual = 1;
int faixasTotais = 5;

void setup() {
  pinMode(button, INPUT_PULLUP); 
  // pinMode(button2, INPUT_PULLUP); -> Removido pois 'button2' não estava declarado

  Serial.begin(9600);
  playerMP3Serial.begin(9600);
  Serial.println();
  Serial.println(F("Iniciando DFPlayer ... (Espere 3~5 segundos)"));

  if (!playerMP3.begin(playerMP3Serial)) {
    Serial.println(F("Falha:"));
    Serial.println(F("1.conexões!"));
    Serial.println(F("2.cheque o cartão SD!"));
    while(true){
      delay(0);
    }
  }

  Serial.println(F("DFPlayer iniciado!"));
  playerMP3.volume(volumeMP3);
}

void loop() {
  // 1. Lógica do Potenciômetro (Escolha da Faixa)
  int leituraPot = analogRead(poten);
  
  // Mapeamos para 1 a 6 e limitamos a 5. Isso garante que o giro do potenciômetro 
  // seja dividido em 5 fatias físicas exatamente iguais. 
  // (Se usar 1 a 5 no map, a faixa 5 pegaria apenas o finalzinho extremo do giro).
  int novaFaixa = map(leituraPot, 0, 1024, 1, 6);
  novaFaixa = constrain(novaFaixa, 1, 5); 

  // Se a faixa lida no potenciômetro for diferente da que está tocando, ele atualiza
  if (novaFaixa != faixaAtual) {
    faixaAtual = novaFaixa;
    playerMP3.playFolder(pastaAtual, faixaAtual);
    
    Serial.print("Faixa alterada para: ");
    Serial.println(faixaAtual);
    
    // Pequeno delay para que variações elétricas (ruído) não façam a música reiniciar infinitamente
    delay(500); 
  }

  // 2. Lógica do Botão (Escolha da Pasta)
  bool estadoAtualBotao1 = digitalRead(button);
  if (estadoAtualBotao1 == LOW && estadoAnteriorBotao1 == HIGH){
    pastaAtual++;
    if (pastaAtual > pastaTotal) { 
      pastaAtual = 1; 
    }
    
    // Ao trocar a pasta, ele toca a faixa que estiver selecionada no potenciômetro
    playerMP3.playFolder(pastaAtual, faixaAtual);
    
    Serial.print("Pasta alterada para: ");
    Serial.println(pastaAtual);
    delay(50);
  }
  estadoAnteriorBotao1 = estadoAtualBotao1;
}
