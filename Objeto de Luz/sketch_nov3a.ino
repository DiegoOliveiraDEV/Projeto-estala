const int sensorLuz = A0;
const int sensorLuz1 = A1;
const int sensorLuz2 = A2;
const int sensorLuz3 = A3;
const int som = 9;
const int led1 = 3;
const int led2 = 4;
const int led3 = 5;
const int led4 = 6;

int valorLuz = 0;
int valorLuz1 = 0;
int valorLuz2 = 0;
int valorLuz3 = 0;

int minLuz = 1023; // Valor inicial alto para ser substituído na calibração
int maxLuz = 0;    // Valor inicial baixo para ser substituído na calibração

const int NUM_MODOS = 16;
const int MAX_NOTAS = 18;

// Dados extraídos da planilha musicas_5s_em_hz.xlsx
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

void tocarMusica(int modo) {
  for (int i = 0; i < num_notas[modo]; i++) {
    tone(som, frequencias[modo][i]);
    delay(duracoes[modo][i]);
    noTone(som);
    delay(50); // Pausa entre as notas para distinguir os sons
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(sensorLuz, INPUT); pinMode(sensorLuz1, INPUT);
  pinMode(sensorLuz2, INPUT); pinMode(sensorLuz3, INPUT);
  
  pinMode(led1, OUTPUT); pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT); pinMode(led4, OUTPUT);
  pinMode(som, OUTPUT);
  
  Serial.println("Calibrando... Passe a mao sobre os 4 sensores.");
  digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); // LEDs ligados avisam a calibração
  
  // Calibração de 5 segundos
  while (millis() < 5000) {
    int v0 = analogRead(sensorLuz); int v1 = analogRead(sensorLuz1);
    int v2 = analogRead(sensorLuz2); int v3 = analogRead(sensorLuz3);
    
    int maxAtual = max(max(v0, v1), max(v2, v3));
    int minAtual = min(min(v0, v1), min(v2, v3));
    
    if (maxAtual > maxLuz) maxLuz = maxAtual;
    if (minAtual < minLuz) minLuz = minAtual;
  }
  
  digitalWrite(led1, LOW); digitalWrite(led2, LOW);
  Serial.println("Calibracao Concluida. Sensor Iniciado...");
}

void loop() {
  // Lê e mapeia os valores brutos para uma escala de 0 a 100%
  valorLuz = map(analogRead(sensorLuz), minLuz, maxLuz, 0, 100);
  valorLuz1 = map(analogRead(sensorLuz1), minLuz, maxLuz, 0, 100);
  valorLuz2 = map(analogRead(sensorLuz2), minLuz, maxLuz, 0, 100);
  valorLuz3 = map(analogRead(sensorLuz3), minLuz, maxLuz, 0, 100);

  // Constrain evita números negativos ou acima de 100% caso a luz do ambiente mude drasticamente
  valorLuz = constrain(valorLuz, 0, 100);
  valorLuz1 = constrain(valorLuz1, 0, 100);
  valorLuz2 = constrain(valorLuz2, 0, 100);
  valorLuz3 = constrain(valorLuz3, 0, 100);

  Serial.print("Sensor 0: "); Serial.print(valorLuz); Serial.print("%");
  Serial.print(" | Sensor 1: "); Serial.print(valorLuz1); Serial.print("%");
  Serial.print(" | Sensor 2: "); Serial.print(valorLuz2); Serial.print("%");
  Serial.print(" | Sensor 3: "); Serial.print(valorLuz3); Serial.println("%");
  
  // OP1
  if(valorLuz <= 45 && valorLuz1 <= 45 && valorLuz2 <= 45 && valorLuz3 <= 45) {
    digitalWrite(led1, LOW); digitalWrite(led2, LOW); digitalWrite(led3, LOW); digitalWrite(led4, LOW);
    Serial.println("Modo 1 Ligado");
    tocarMusica(0);
  }
  // OP2
  else if(valorLuz >= 60 && valorLuz1 <= 45 && valorLuz2 <= 45 && valorLuz3 <= 45) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 2 Ligado");
    tocarMusica(1);
  }
  // OP3
  else if(valorLuz >= 45 && valorLuz1 <= 60 && valorLuz2 <= 45 && valorLuz3 <= 45) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 3 Ligado");
    tocarMusica(2);
  }
  // OP4
  else if(valorLuz >= 60 && valorLuz1 <= 60 && valorLuz2 <= 45 && valorLuz3 <= 45) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 4 Ligado");
    tocarMusica(3);
  }
  // OP5
  else if(valorLuz >= 45 && valorLuz1 <= 45 && valorLuz2 <= 60 && valorLuz3 <= 45) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 5 Ligado");
    tocarMusica(4);
  }
  // OP6
  else if(valorLuz >= 45 && valorLuz1 <= 60 && valorLuz2 <= 45 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 6 Ligado");
    tocarMusica(5);
  }
  // OP7
  else if(valorLuz >= 45 && valorLuz1 <= 60 && valorLuz2 <= 60 && valorLuz3 <= 45) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 7 Ligado");
    tocarMusica(6);
  }
  // OP8
  else if(valorLuz >= 45 && valorLuz1 <= 60 && valorLuz2 <= 60 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 8 Ligado");
    tocarMusica(7);
  }
  // OP9
  else if(valorLuz >= 45 && valorLuz1 <= 45 && valorLuz2 <= 45 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 9 Ligado");
    tocarMusica(8);
  }
  // OP10
  else if(valorLuz >= 60 && valorLuz1 <= 45 && valorLuz2 <= 45 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 10 Ligado");
    tocarMusica(9);
  }
  // OP11
  else if(valorLuz >= 45 && valorLuz1 <= 60 && valorLuz2 <= 45 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 11 Ligado");
    tocarMusica(10);
  }
  // OP12
  else if(valorLuz >= 60 && valorLuz1 <= 45 && valorLuz2 <= 60 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 12 Ligado");
    tocarMusica(11);
  }
  // OP13
  else if(valorLuz >= 45 && valorLuz1 <= 45 && valorLuz2 <= 60 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 13 Ligado");
    tocarMusica(12);
  }
  // OP14
  else if(valorLuz >= 60 && valorLuz1 <= 45 && valorLuz2 <= 45 && valorLuz3 <= 45) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 14 Ligado");
    tocarMusica(13);
  }
  // OP15
  else if(valorLuz >= 60 && valorLuz1 <= 45 && valorLuz2 <= 60 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 15 Ligado");
    tocarMusica(14);
  }
  // OP16
  else if(valorLuz >= 45 && valorLuz1 <= 60 && valorLuz2 <= 60 && valorLuz3 <= 60) {
    digitalWrite(led1, HIGH); digitalWrite(led2, HIGH); digitalWrite(led3, HIGH); digitalWrite(led4, HIGH);
    Serial.println("Modo 16 Ligado");
    tocarMusica(15);
  }

  delay(500);
}
