const int PINO_TRIG = 4;
const int PINO_ECHO = 2;
const int BUZZER = 27;

// tempos para cada zona (em ms)
unsigned long intervaloCautela = 800;
unsigned long intervaloAviso   = 400;
unsigned long intervaloColisao = 100;

unsigned long ultimoBeep = 0;
bool buzzerLigado = false;

float ultimaDistancia = 9999; // inicial bem alto

void setup() {
  Serial.begin(9600);
  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  Serial.println("=== SENSOR ULTRASSÔNICO INICIADO ===");
}

float medirDistancia() {
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  long duracao = pulseIn(PINO_ECHO, HIGH, 25000UL); 
  if (duracao == 0) return -1;  // leitura inválida
  return (duracao * 0.0343) / 2.0;
}

void loop() {
  unsigned long agora = millis();

  // mede a cada 1 segundo
  static unsigned long ultimaMedicao = 0;
  if (agora - ultimaMedicao >= 1000) {
    ultimaMedicao = agora;
    float medida = medirDistancia();
    if (medida > 0) { // só atualiza se válido
      ultimaDistancia = medida;
      Serial.print("Distância: ");
      Serial.print(ultimaDistancia);
      Serial.println(" cm");
    }
  }

  // lógica do buzzer
  unsigned long intervalo = 0;

  if (ultimaDistancia <= 25) {
    intervalo = intervaloColisao;
  } 
  else if (ultimaDistancia <= 50) {
    intervalo = intervaloAviso;
  } 
  else if (ultimaDistancia <= 100) {
    intervalo = intervaloCautela;
  } 
  else {
    digitalWrite(BUZZER, LOW);
    buzzerLigado = false;
    return;
  }

  if (agora - ultimoBeep >= intervalo) {
    ultimoBeep = agora;
    buzzerLigado = !buzzerLigado;
    digitalWrite(BUZZER, buzzerLigado ? HIGH : LOW);
  }
}
