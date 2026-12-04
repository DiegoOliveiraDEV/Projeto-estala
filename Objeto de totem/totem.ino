#include <ChainableLED.h>

// ============================== CONFIGURAÇÃO DE HARDWARE ====================
const uint8_t PIN_SOM   = A0;  // Saída analógica (AO) do KY-037
const uint8_t PIN_CLK   = 7;   // Pino CIN (clock) do P9813
const uint8_t PIN_DATA  = 8;   // Pino DIN (dados) do P9813
const uint8_t NUM_LEDS  = 1;   // Nº de drivers P9813 encadeados (ajuste se
                               // sua fita tiver mais de um módulo)

ChainableLED leds(PIN_CLK, PIN_DATA, NUM_LEDS);

// ============================== COR BASE DA FITA ============================
// Cor em RGB (0-255). O brilho é aplicado proporcionalmente sobre ela.
const uint8_t COR_R = 0;
const uint8_t COR_G = 150;
const uint8_t COR_B = 255;

// ============================== PARÂMETROS DE CALIBRAÇÃO ====================
// Ajuste estes valores observando o Serial Monitor (DEBUG_SERIAL = true) e o
// potenciômetro de sensibilidade do KY-037.
const int LIMIAR_RUIDO   = 8;    // Amplitude abaixo disso = "silêncio" (zona morta)
const int AMPLITUDE_MAX  = 300;  // Amplitude que corresponde a "som muito alto"
                                 // (valor máximo teórico do ADC: 1023)

const uint8_t BRILHO_MIN = 10;   // Brilho no silêncio   (0-255)
const uint8_t BRILHO_MAX = 255;  // Brilho com som alto  (0-255)

const unsigned int INTERVALO_MAX = 800;  // ms entre trocas no silêncio  (pisca lento)
const unsigned int INTERVALO_MIN = 40;   // ms entre trocas com som alto (pisca rápido)

// ============================== AMOSTRAGEM E FILTRO =========================
const unsigned int JANELA_MS = 30;   // Duração da janela de medição pico a pico
const uint8_t      N_MEDIA   = 8;    // Nº de janelas na média móvel

const bool DEBUG_SERIAL = true;      // true = imprime valores para calibração

// ============================== VARIÁVEIS DE ESTADO =========================
// Média móvel (buffer circular)
uint16_t historico[N_MEDIA];         // Últimas amplitudes medidas
uint32_t somaHistorico = 0;          // Soma do buffer (evita recalcular tudo)
uint8_t  indiceHist    = 0;

// Janela de amostragem
int           picoMin      = 1023;   // Menor leitura da janela atual
int           picoMax      = 0;      // Maior leitura da janela atual
unsigned long inicioJanela = 0;

// Resultado dos mapeamentos (atualizados a cada janela)
uint8_t      brilhoAtual    = BRILHO_MIN;
unsigned int intervaloAtual = INTERVALO_MAX;

// Controle do pisca (não bloqueante)
bool          ledLigado   = false;
unsigned long ultimaTroca = 0;
bool          precisaAtualizar = true;  // Evita reenviar dados ao P9813 sem necessidade

// ============================================================================
void setup() {
  if (DEBUG_SERIAL) {
    Serial.begin(115200);
  }

  // Zera o buffer da média móvel
  for (uint8_t i = 0; i < N_MEDIA; i++) {
    historico[i] = 0;
  }

  // Inicializa a fita apagada
  leds.setColorRGB(0, 0, 0, 0);

  inicioJanela = millis();
  ultimaTroca  = inicioJanela;
}

// ============================================================================
void loop() {
  unsigned long agora = millis();

  // --------------------------------------------------------------------------
  // 1) AMOSTRAGEM CONTÍNUA: registra o menor e o maior valor lidos na janela
  // --------------------------------------------------------------------------
  int leitura = analogRead(PIN_SOM);
  if (leitura < picoMin) picoMin = leitura;
  if (leitura > picoMax) picoMax = leitura;

  // --------------------------------------------------------------------------
  // 2) FIM DA JANELA: calcula amplitude, filtra e mapeia para brilho/intervalo
  // --------------------------------------------------------------------------
  if (agora - inicioJanela >= JANELA_MS) {
    // Amplitude pico a pico = intensidade sonora na janela
    uint16_t amplitude = picoMax - picoMin;

    // Média móvel: remove a amostra mais antiga, insere a nova
    somaHistorico -= historico[indiceHist];
    historico[indiceHist] = amplitude;
    somaHistorico += amplitude;
    indiceHist = (indiceHist + 1) % N_MEDIA;
    int amplitudeMedia = somaHistorico / N_MEDIA;

    // Limita ao intervalo de calibração (zona morta + teto)
    int nivel = constrain(amplitudeMedia, LIMIAR_RUIDO, AMPLITUDE_MAX);

    // map(): som alto -> brilho alto; som alto -> intervalo CURTO (pisca rápido)
    uint8_t novoBrilho = map(nivel, LIMIAR_RUIDO, AMPLITUDE_MAX,
                             BRILHO_MIN, BRILHO_MAX);
    unsigned int novoIntervalo = map(nivel, LIMIAR_RUIDO, AMPLITUDE_MAX,
                                     INTERVALO_MAX, INTERVALO_MIN);

    if (novoBrilho != brilhoAtual) {
      brilhoAtual = novoBrilho;
      precisaAtualizar = true;
    }
    intervaloAtual = novoIntervalo;

    if (DEBUG_SERIAL) {
      Serial.print("amp:");       Serial.print(amplitudeMedia);
      Serial.print("  brilho:");  Serial.print(brilhoAtual);
      Serial.print("  intervalo:"); Serial.println(intervaloAtual);
    }

    // Reinicia a janela
    picoMin = 1023;
    picoMax = 0;
    inicioJanela = agora;
  }

  // --------------------------------------------------------------------------
  // 3) CONTROLE DO PISCA (millis, sem delay)
  // --------------------------------------------------------------------------
  if (agora - ultimaTroca >= intervaloAtual) {
    ledLigado = !ledLigado;
    ultimaTroca = agora;
    precisaAtualizar = true;
  }

  // --------------------------------------------------------------------------
  // 4) ATUALIZA A FITA (somente quando algo mudou)
  // --------------------------------------------------------------------------
  if (precisaAtualizar) {
    if (ledLigado) {
      // Escala a cor base pelo brilho atual (0-255)
      uint8_t r = ((uint16_t)COR_R * brilhoAtual) / 255;
      uint8_t g = ((uint16_t)COR_G * brilhoAtual) / 255;
      uint8_t b = ((uint16_t)COR_B * brilhoAtual) / 255;
      for (uint8_t i = 0; i < NUM_LEDS; i++) {
        leds.setColorRGB(i, r, g, b);
      }
    } else {
      for (uint8_t i = 0; i < NUM_LEDS; i++) {
        leds.setColorRGB(i, 0, 0, 0);   // Fase "apagada" do pisca
      }
    }
    precisaAtualizar = false;
  }
}
