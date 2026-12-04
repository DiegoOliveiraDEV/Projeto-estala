#include <Arduino.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <ChainableLED.h>

// =====================================================================
// 1. CONFIGURAÇÕES DE PINOS, DISTÂNCIAS E FAIXAS
// =====================================================================

// Pinos do DFPlayer Mini
const int PINO_DF_RX = 4; // Ligar no TX do DFPlayer
const int PINO_DF_TX = 5; // Ligar no RX do DFPlayer (com resistor 1k)

// Pinos da Fita LED RGB (P9813)
const int PINO_LED_CLOCK = 7;
const int PINO_LED_DADOS = 8;
const int QTD_LEDS       = 1; // Quantidade de módulos P9813 encadeados

// Pinos do Sensor Ultrassônico (HC-SR04)
const int PINO_TRIG = 9;
const int PINO_ECHO = 10;

// Limites das distâncias (em centímetros)
const int DIST_PERTO = 50;   // 0 a 50 cm    -> Vermelho + Faixa 003
const int DIST_MEDIA = 150;  // 51 a 150 cm  -> Amarelo  + Faixa 002
const int DIST_LONGE = 250;  // 151 a 250 cm -> Verde    + Faixa 001

// Números das faixas no cartão SD
const int FAIXA_LONGE = 1;   // 001
const int FAIXA_MEDIA = 2;   // 002
const int FAIXA_PERTO = 3;   // 003

const int VOLUME_AUDIO = 20; // Volume de 0 a 30

// Identificadores das zonas
const int ZONA_FORA  = 0;
const int ZONA_LONGE = 1;
const int ZONA_MEDIA = 2;
const int ZONA_PERTO = 3;

// =====================================================================
// 2. OBJETOS E VARIÁVEIS DE CONTROLE
// =====================================================================
SoftwareSerial      dfSerial(PINO_DF_RX, PINO_DF_TX);
DFRobotDFPlayerMini dfplayer;
ChainableLED        fitaLed(PINO_LED_CLOCK, PINO_LED_DADOS, QTD_LEDS);

bool playerPronto = false;

int zonaAtual        = ZONA_FORA; // Zona ativa no momento
int zonaCandidata    = ZONA_FORA; // Zona sendo testada
int leiturasSeguidas = 0;         // Conta leituras iguais para evitar ruído

unsigned long tempoUltimaLeitura = 0;

// =====================================================================
// 3. SETUP (Executa uma única vez ao ligar)
// =====================================================================
void setup() {
  Serial.begin(9600);
  dfSerial.begin(9600);

  // Configura pinos do sensor ultrassônico
  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);
  digitalWrite(PINO_TRIG, LOW);

  // Inicia com o LED apagado
  mudarCorLed(0, 0, 0);

  Serial.println("=== FASE 3: SISTEMA COMPLETO (AUDIO + SENSOR + LED) ===");
  delay(1500);

  if (dfplayer.begin(dfSerial, false, false)) {
    playerPronto = true;
    dfplayer.volume(VOLUME_AUDIO);
    Serial.println("[OK] DFPlayer iniciado! Sistema pronto.");
  } else {
    playerPronto = false;
    Serial.println("[ERRO] DFPlayer nao respondeu. O LED funcionara sem audio.");
  }
}

// =====================================================================
// 4. LOOP PRINCIPAL
// =====================================================================
void loop() {
  // Faz uma leitura a cada 80 milissegundos
  if (millis() - tempoUltimaLeitura >= 80) {
    tempoUltimaLeitura = millis();

    int distancia = medirDistanciaCm();
    int zonaLida  = descobrirZona(distancia);

    // Exige 3 leituras seguidas na mesma zona para confirmar a mudança
    if (zonaLida == zonaCandidata) {
      leiturasSeguidas++;
    } else {
      zonaCandidata = zonaLida;
      leiturasSeguidas = 1;
    }

    // Só altera LED e áudio quando a zona realmente mudar
    if (leiturasSeguidas >= 3 && zonaCandidata != zonaAtual) {
      zonaAtual = zonaCandidata;
      executarAcaoDaZona(zonaAtual);
    }

    // Exibe a leitura atual no Monitor Serial
    Serial.print("Distancia: ");
    Serial.print(distancia);
    Serial.print(" cm | Zona: ");
    Serial.println(nomeDaZona(zonaAtual));
  }
}

// =====================================================================
// 5. FUNÇÕES AUXILIARES
// =====================================================================

// Mede a distância em centímetros usando o HC-SR04
int medirDistanciaCm() {
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  long duracao = pulseIn(PINO_ECHO, HIGH, 18000); // Limite de ~3 metros

  if (duracao == 0) {
    return -1; // Nenhum objeto detectado
  }
  return duracao / 58;
}

// Converte centímetros em uma das zonas
int descobrirZona(int cm) {
  if (cm < 0 || cm > DIST_LONGE) return ZONA_FORA;
  if (cm <= DIST_PERTO)          return ZONA_PERTO;
  if (cm <= DIST_MEDIA)          return ZONA_MEDIA;
  return ZONA_LONGE;
}

// Atualiza a cor do LED e toca a faixa correspondente à nova zona
void executarAcaoDaZona(int zona) {
  Serial.print(">>> MUDOU DE ZONA: ");
  Serial.println(nomeDaZona(zona));

  if (zona == ZONA_LONGE) {
    mudarCorLed(0, 255, 0);   // Verde
    tocarFaixa(FAIXA_LONGE);  // Faixa 001
  } 
  else if (zona == ZONA_MEDIA) {
    mudarCorLed(255, 180, 0); // Amarelo
    tocarFaixa(FAIXA_MEDIA);  // Faixa 002
  } 
  else if (zona == ZONA_PERTO) {
    mudarCorLed(255, 0, 0);   // Vermelho
    tocarFaixa(FAIXA_PERTO);  // Faixa 003
  } 
  else {
    mudarCorLed(0, 0, 0);     // Apagado
    if (playerPronto) {
      dfplayer.stop();
    }
  }
}

// Define a cor RGB da fita LED
void mudarCorLed(int vermelho, int verde, int azul) {
  fitaLed.setColorRGB(0, vermelho, verde, azul);
}

// Toca a faixa no DFPlayer se ele estiver ativo
void tocarFaixa(int faixa) {
  if (playerPronto) {
    dfplayer.play(faixa);
  }
}

// Retorna o nome da zona para exibição no Monitor Serial
String nomeDaZona(int zona) {
  if (zona == ZONA_PERTO) return "PERTO (Vermelho - 003)";
  if (zona == ZONA_MEDIA) return "MEDIA (Amarelo - 002)";
  if (zona == ZONA_LONGE) return "LONGE (Verde - 001)";
  return "FORA DE ALCANCE (Apagado)";
}