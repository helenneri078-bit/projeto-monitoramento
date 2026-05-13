#define TRIG_PIN 5
#define ECHO_PIN 18

#define BUZZER_PIN 25
#define LED_PIN 26

// ========================================
// VARIÁVEIS
// ========================================

long duracao;

float distanciaAtual = 0;
float distanciaAnterior = 0;

// Alcance máximo
float alcanceMaximo = 200.0;

// Sensibilidade do movimento
float sensibilidade = 4.0;

// Controle
bool objetoDetectado = false;
bool objetoMovendo = false;

// Temporizadores
unsigned long tempoAtual;
unsigned long ultimoMovimento = 0;
unsigned long ultimoRelatorio = 0;

// Intervalo entre mensagens
const int intervaloSerial = 1500;

// ========================================
// CONFIGURAÇÃO
// ========================================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);

  // PWM do buzzer
  ledcAttach(BUZZER_PIN, 2000, 8);

  digitalWrite(LED_PIN, LOW);

  Serial.println("================================");
  Serial.println(" SISTEMA DE MONITORAMENTO ");
  Serial.println("================================");
}

// ========================================
// FUNÇÃO DE DISTÂNCIA
// ========================================

float medirDistancia() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duracao = pulseIn(ECHO_PIN, HIGH, 30000);

  float distancia = duracao * 0.034 / 2;

  return distancia;
}

// ========================================
// LOOP PRINCIPAL
// ========================================

void loop() {

  tempoAtual = millis();

  // ========================================
  // LEITURA DO SENSOR
  // ========================================

  distanciaAtual = medirDistancia();

  // Ignora leituras ruins
  if (distanciaAtual <= 0 || distanciaAtual > 400) {

    digitalWrite(LED_PIN, LOW);

    ledcWriteTone(BUZZER_PIN, 0);

    return;
  }

  // ========================================
  // OBJETO NO ALCANCE
  // ========================================

  if (distanciaAtual <= alcanceMaximo) {

    objetoDetectado = true;

    // Liga LED
    digitalWrite(LED_PIN, HIGH);

  } else {

    objetoDetectado = false;

    digitalWrite(LED_PIN, LOW);

    ledcWriteTone(BUZZER_PIN, 0);

    // Relatório simples
    if (tempoAtual - ultimoRelatorio > intervaloSerial) {

      Serial.println("--------------------------------");
      Serial.println("AREA LIVRE");
      Serial.println("--------------------------------");

      ultimoRelatorio = tempoAtual;
    }

    return;
  }

  // ========================================
  // DETECÇÃO DE MOVIMENTO
  // ========================================

  float diferenca = abs(distanciaAtual - distanciaAnterior);

  // Movimento real
  if (diferenca >= sensibilidade) {

    objetoMovendo = true;

    ultimoMovimento = tempoAtual;

  }

  // Objeto parado
  if (tempoAtual - ultimoMovimento > 700) {

    objetoMovendo = false;
  }

  // ========================================
  // BUZZER
  // ========================================

  if (objetoMovendo) {

    // Frequência baseada na distância

    if (distanciaAtual <= 30) {

      ledcWriteTone(BUZZER_PIN, 4000);

    }

    else if (distanciaAtual <= 100) {

      ledcWriteTone(BUZZER_PIN, 3000);

    }

    else {

      ledcWriteTone(BUZZER_PIN, 2000);
    }

  }

  else {

    // Sem movimento
    ledcWriteTone(BUZZER_PIN, 0);
  }

  // ========================================
  // RELATÓRIO SERIAL LIMPO
  // ========================================

  if (tempoAtual - ultimoRelatorio > intervaloSerial) {

    Serial.println("--------------------------------");

    Serial.print("DISTANCIA: ");
    Serial.print(distanciaAtual);
    Serial.println(" cm");

    // Estado do objeto
    if (objetoDetectado) {

      Serial.println("OBJETO NO ALCANCE");
    }

    // Movimento
    if (objetoMovendo) {

      Serial.println("MOVIMENTO DETECTADO");

      // Aproximando
      if (distanciaAtual < distanciaAnterior) {

        Serial.println("OBJETO SE APROXIMANDO");
      }

      // Afastando
      else {

        Serial.println("OBJETO SE AFASTANDO");
      }
    }

    else {

      Serial.println("OBJETO PARADO");
    }

    Serial.println("--------------------------------");

    ultimoRelatorio = tempoAtual;
  }

  // ========================================
  // SALVA DISTÂNCIA
  // ========================================

  distanciaAnterior = distanciaAtual;

  delay(60);
}