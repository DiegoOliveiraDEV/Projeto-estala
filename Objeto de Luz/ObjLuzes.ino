#include <ChainableLED.h>

// Pinos do módulo ChainableLED (lado IN)
const int pinoCIN = 5; // Clock (CIN)
const int pinoDIN = 4; // Dados (DIN)
#define NUM_LEDS 1

// Pinos dos 4 botões (ligados entre o pino e o GND)
const int botao0 = A0;
const int botao1 = A1;
const int botao2 = A2;
const int botao3 = A3;

// Buzzer
const int som = 9;

// Estados dos botões (0 = solto, 1 = pressionado)
int b0 = 0;
int b1 = 0;
int b2 = 0;
int b3 = 0;

const int NUM_MODOS = 16;
const int MAX_NOTAS = 18;

const int frequencias[NUM_MODOS][MAX_NOTAS] = {
  {262, 262, 392, 392, 440, 440, 392, 349, 349, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP1: Brilha, brilha, estrelinha
  {392, 392, 440, 392, 523, 494, 392, 392, 440, 392, 0, 0, 0, 0, 0, 0, 0, 0}, // OP2: Parabéns pra você
  {330, 330, 349, 392, 392, 349, 330, 294, 262, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP3: Ode à Alegria
  {330, 330, 330, 330, 330, 330, 330, 392, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP4: Jingle Bells
  {330, 294, 262, 294, 330, 330, 330, 294, 294, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP5: Mary Had a Little Lamb
  {262, 294, 330, 262, 262, 294, 330, 262, 330, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP6: Frère Jacques
  {262, 262, 262, 294, 330, 330, 294, 330, 349, 392, 0, 0, 0, 0, 0, 0, 0, 0}, // OP7: Row, Row, Row Your Boat
  {392, 440, 392, 349, 330, 349, 392, 294, 330, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP8: London Bridge
  {262, 262, 262, 392, 440, 440, 392, 330, 330, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP9: Old MacDonald
  {330, 294, 262, 330, 294, 262, 262, 262, 262, 262, 0, 0, 0, 0, 0, 0, 0, 0}, // OP10: Hot Cross Buns
  {262, 294, 330, 392, 392, 440, 392, 330, 262, 294, 330, 330, 0, 0, 0, 0, 0, 0}, // OP11: Oh! Susanna
  {262, 262, 262, 294, 330, 294, 262, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP12: Au clair de la lune
  {262, 262, 294, 330, 262, 330, 294, 196, 262, 262, 0, 0, 0, 0, 0, 0, 0, 0}, // OP13: Yankee Doodle
  {262, 330, 349, 392, 262, 330, 349, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // OP14: When the Saints Go Marching In
  {659, 622, 659, 622, 659, 494, 587, 523, 440, 262, 330, 440, 494, 330, 415, 494, 523, 330}, // OP15: Für Elise
  {392, 349, 330, 294, 262, 294, 330, 262, 294, 330, 349, 0, 0, 0, 0, 0, 0, 0}, // OP16: Deck the Halls
};

const int duracoes[NUM_MODOS][MAX_NOTAS] = {
  {500, 500, 500, 500, 500, 500, 1000, 500, 500, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {450, 150, 600, 600, 600, 1200, 450, 150, 600, 200, 0, 0, 0, 0, 0, 0, 0, 0},
  {556, 556, 556, 556, 556, 556, 556, 556, 556, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {500, 500, 1000, 500, 500, 1000, 500, 500, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {500, 500, 500, 500, 500, 500, 1000, 500, 500, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {600, 600, 600, 600, 600, 600, 600, 600, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {500, 500, 750, 250, 500, 750, 250, 750, 250, 500, 0, 0, 0, 0, 0, 0, 0, 0},
  {818, 273, 545, 545, 545, 545, 1091, 545, 91, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {545, 545, 545, 545, 545, 545, 1091, 545, 91, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {500, 500, 1000, 500, 500, 1000, 250, 250, 250, 250, 0, 0, 0, 0, 0, 0, 0, 0},
  {250, 250, 250, 250, 750, 250, 500, 500, 750, 250, 500, 500, 0, 0, 0, 0, 0, 0},
  {600, 600, 600, 600, 1200, 1200, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {500, 500, 500, 500, 500, 500, 500, 500, 500, 500, 0, 0, 0, 0, 0, 0, 0, 0},
  {500, 500, 500, 2000, 500, 500, 500, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {214, 214, 214, 214, 214, 214, 214, 214, 643, 214, 214, 214, 643, 214, 214, 214, 643, 71},
  {818, 273, 545, 545, 545, 545, 545, 545, 273, 273, 91, 0, 0, 0, 0, 0, 0, 0},
};

const int num_notas[NUM_MODOS] = {
  9, 10, 9, 8, 9, 9, 10, 9, 9, 10, 12, 7, 10, 7, 18, 11
};

ChainableLED leds(pinoCIN, pinoDIN, NUM_LEDS);

void tocarMusica(int modo) {
  for (int i = 0; i < num_notas[modo]; i++) {
    tone(som, frequencias[modo][i]);
    delay(duracoes[modo][i]);
    noTone(som);
    delay(50);
  }
}

void setup() {
  Serial.begin(9600);
  
  pinMode(botao0, INPUT_PULLUP);
  pinMode(botao1, INPUT_PULLUP);
  pinMode(botao2, INPUT_PULLUP);
  pinMode(botao3, INPUT_PULLUP);
  pinMode(som, OUTPUT);
  
  Serial.println("Botoes Iniciados...");
}

void loop() {
  b0 = (digitalRead(botao0) == LOW) ? 1 : 0;
  b1 = (digitalRead(botao1) == LOW) ? 1 : 0;
  b2 = (digitalRead(botao2) == LOW) ? 1 : 0;
  b3 = (digitalRead(botao3) == LOW) ? 1 : 0;

  Serial.print("Botao 0: "); Serial.print(b0);
  Serial.print(" | Botao 1: "); Serial.print(b1);
  Serial.print(" | Botao 2: "); Serial.print(b2);
  Serial.print(" | Botao 3: "); Serial.println(b3);
  
  // OP1 (0000)
  if(b0 == 0 && b1 == 0 && b2 == 0 && b3 == 0) {
    Serial.println("Modo 1 Ligado");
    leds.setColorRGB(0, 255, 0, 0);
    //tocarMusica(0);
    delay(1000);
  }
  // OP2 (1000)
  else if(b0 == 1 && b1 == 0 && b2 == 0 && b3 == 0) {
    Serial.println("Modo 2 Ligado");
    leds.setColorRGB(0, 0, 255, 0);
    tocarMusica(1);
    delay(1000);
  }
  // OP3 (0100)
  else if(b0 == 0 && b1 == 1 && b2 == 0 && b3 == 0) {
    Serial.println("Modo 3 Ligado");
    leds.setColorRGB(0, 0, 0, 255);
    tocarMusica(2);
    delay(1000);
  }
  // OP4 (1100)
  else if(b0 == 1 && b1 == 1 && b2 == 0 && b3 == 0) {
    Serial.println("Modo 4 Ligado");
    leds.setColorRGB(0, 255, 255, 255);
    tocarMusica(3);
    delay(1000);
  }
  // OP5 (0010)
  else if(b0 == 0 && b1 == 0 && b2 == 1 && b3 == 0) {
    Serial.println("Modo 5 Ligado");
    leds.setColorRGB(0, 255, 100, 0);
    tocarMusica(4);
    delay(1000);
  }
  // OP6 (1010)
  else if(b0 == 1 && b1 == 0 && b2 == 1 && b3 == 0) {
    Serial.println("Modo 6 Ligado");
    leds.setColorRGB(0, 34, 139, 34);
    tocarMusica(5);
    delay(1000);
  }
  // OP7 (0110)
  else if(b0 == 0 && b1 == 1 && b2 == 1 && b3 == 0) {
    Serial.println("Modo 7 Ligado");
    leds.setColorRGB(0, 178, 34, 34);
    tocarMusica(6);
    delay(1000);
  }
  // OP8 (1110)
  else if(b0 == 1 && b1 == 1 && b2 == 1 && b3 == 0) {
    Serial.println("Modo 8 Ligado");
    leds.setColorRGB(0, 255, 214, 170);
    tocarMusica(7);
    delay(1000);
  }
  // OP9 (0001)
  else if(b0 == 0 && b1 == 0 && b2 == 0 && b3 == 1) {
    Serial.println("Modo 9 Ligado");
    leds.setColorRGB(0, 100, 0, 180);
    tocarMusica(8);
    delay(1000);
  }
  // OP10 (1001)
  else if(b0 == 1 && b1 == 0 && b2 == 0 && b3 == 1) {
    Serial.println("Modo 10 Ligado");
    leds.setColorRGB(0, 0, 255, 255);
    tocarMusica(9);
    delay(1000);
  }
  // OP11 (0101)
  else if(b0 == 0 && b1 == 1 && b2 == 0 && b3 == 1) {
    Serial.println("Modo 11 Ligado");
    leds.setColorRGB(0, 255, 0, 255);
    tocarMusica(10);
    delay(1000);
  }
  // OP12 (1101)
  else if(b0 == 1 && b1 == 1 && b2 == 0 && b3 == 1) {
    Serial.println("Modo 12 Ligado");
    leds.setColorRGB(0, 255, 215, 0);
    tocarMusica(11);
    delay(1000);
  }
  // OP13 (0011)
  else if(b0 == 0 && b1 == 0 && b2 == 1 && b3 == 1) {
    Serial.println("Modo 13 Ligado");
    leds.setColorRGB(0, 0, 191, 255);
    tocarMusica(12);
    delay(1000);
  }
  // OP14 (1011)
  else if(b0 == 1 && b1 == 0 && b2 == 1 && b3 == 1) {
    Serial.println("Modo 14 Ligado");
    leds.setColorRGB(0, 128, 255, 0);
    tocarMusica(13);
    delay(1000);
  }
  // OP15 (0111)
  else if(b0 == 0 && b1 == 1 && b2 == 1 && b3 == 1) {
    Serial.println("Modo 15 Ligado");
    leds.setColorRGB(0, 0, 128, 128);
    tocarMusica(14);
    delay(1000);
  }
  // OP16 (1111)
  else if(b0 == 1 && b1 == 1 && b2 == 1 && b3 == 1) {
    Serial.println("Modo 16 Ligado");
    leds.setColorRGB(0, 255, 140, 0);
    tocarMusica(15);
    delay(1000);
  }

  delay(200);
}
