# README — Sensor Ultrassônico (HC‑SR04) + ESP32 + Buzzer 🔊

![Arduino](https://img.shields.io/badge/Arduino-ESP32-blue) ![C++](https://img.shields.io/badge/Language-C++-green) ![License](https://img.shields.io/badge/License-MIT-lightgrey)

## 🚀 Descrição

Este projeto demonstra como usar um **sensor ultrassônico HC‑SR04** com um **ESP32** e um **buzzer** para detecção de proximidade. O sistema mede a distância e aciona o buzzer em três níveis diferentes:

* 🟢 Cautela
* 🟡 Aviso
* 🔴 Colisão

> Alcance do sensor: 2 cm a 400 cm.

---

## 📦 Componentes (BOM)

* 1 × ESP32 (placa de desenvolvimento)
* 1 × Módulo HC‑SR04 (ou HC‑SR04+ 3.3V)
* 1 × Buzzer (ativo ou passivo)
* 2 × Resistores (para divisor de tensão, ex.: 2 kΩ e 3.3 kΩ)
* Cabos jumpers / protoboard / PCB
* Fonte 5V (se alimentar HC‑SR04 a 5V)
* Multímetro

---

## 🔌 Esquema de Ligação / Pinout

Pinos usados no código:

* TRIG → GPIO4
* ECHO → GPIO2 (via divisor de tensão se HC‑SR04 5V)
* BUZZER → GPIO27

**Ligação recomendada:**

```
HC-SR04 VCC  -> 5V ou 3.3V
HC-SR04 GND  -> GND ESP32
HC-SR04 TRIG -> GPIO4
HC-SR04 ECHO -> R1 ->+-> GPIO2
                 |  
                 R2
                 |
                 GND
Buzzer +      -> GPIO27
Buzzer -      -> GND
```

**Observações:**

* Buzzer ativo: só liga/desliga.
* Buzzer passivo: precisa de PWM para gerar tons.

**Divisor de tensão:** R1=2kΩ, R2=3.3kΩ → V\_out ≈ 3.11V

**💡 Diagrama do divisor (ASCII):**

```
HC-SR04 ECHO ---- R1 ----+----> ESP32 GPIO2
                         |
                        R2
                         |
                        GND
```

---

## 💻 Explicação do Código (linha-a-linha)

```cpp
const int PINO_TRIG = 4;
const int PINO_ECHO = 2;
const int BUZZER = 27;
```

* Define os GPIOs do ESP32: TRIG é saída, ECHO é entrada, BUZZER é saída.

```cpp
unsigned long intervaloCautela = 800;
unsigned long intervaloAviso   = 400;
unsigned long intervaloColisao = 100;
```

* Define os intervalos de beep do buzzer para cada faixa de distância.

```cpp
float medirDistancia() {
  digitalWrite(PINO_TRIG, LOW); delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  long duracao = pulseIn(PINO_ECHO, HIGH, 25000UL);
  if (duracao == 0) return -1;
  return (duracao * 0.0343) / 2.0;
}
```

* Aciona o TRIG para emitir pulso ultrassônico.
* `pulseIn` mede a duração do pulso do ECHO.
* Converte o tempo em distância em cm.

```cpp
void loop() {
  unsigned long agora = millis();
  static unsigned long ultimaMedicao = 0;
  if (agora - ultimaMedicao >= 1000) {
    ultimaMedicao = agora;
    float medida = medirDistancia();
    if (medida > 0) ultimaDistancia = medida;
    Serial.print("Distância: "); Serial.print(ultimaDistancia); Serial.println(" cm");
  }
```

* Mede a distância a cada 1 segundo e atualiza `ultimaDistancia`.

```cpp
  unsigned long intervalo = 0;
  if (ultimaDistancia <= 25) intervalo = intervaloColisao;
  else if (ultimaDistancia <= 50) intervalo = intervaloAviso;
  else if (ultimaDistancia <= 100) intervalo = intervaloCautela;
  else { digitalWrite(BUZZER, LOW); buzzerLigado = false; return; }

  if (agora - ultimoBeep >= intervalo) {
    ultimoBeep = agora;
    buzzerLigado = !buzzerLigado;
    digitalWrite(BUZZER, buzzerLigado ? HIGH : LOW);
  }
}
```

* Controla o buzzer de forma não bloqueante, alternando HIGH/LOW com base na distância.

---

## 📐 Fórmula Distância

```
distância_cm = (tempo_us * 0.0343) / 2
```

* Velocidade do som: 343 m/s (20°C)
* Timeout 25ms cobre alcance máximo de 400 cm

---

## ⚠️ Compatibilidade e Cuidados com ESP32

* ESP32 trabalha com 3.3V, não ligar ECHO 5V direto.
* Use HC‑SR04+ 3.3V ou divisor de tensão.
* Evite GPIOs usados no boot (0, 2, 5, 12, 15) e GPIO6-11 (flash).
* Verifique que o divisor ou ligações não alterem estado de boot.

---

## 🛡️ Protegendo o ESP32: Divisor de Tensão / Alternativas

* **Opção A:** HC‑SR04+ 3.3V
* **Opção B:** Divisor de tensão (R1/R2)
* **Opção C:** Conversor lógico bidirecional (MOSFET ou módulo pronto)

Cálculo do divisor:

```
Vout = Vin * (R2 / (R1 + R2))
Ex.: Vout = 5 * (3300 / (2000 + 3300)) ≈ 3.11V
```

## 🐞 Depuração (Troubleshooting)

* Leitura `-1`: verifique alimentação, conexões, divisor
* Leituras erráticas: superfície inclinada, absorvente, ruído acústico
* Placa reinicia: pico de corrente ou ECHO 5V direto

---

## 🎵 Exemplo Buzzer Passivo

```cpp
void beepTone(int freq, int dur_ms) {
  ledcSetup(0, freq, 8);
  ledcAttachPin(BUZZER, 0);
  ledcWriteTone(0, freq);
  delay(dur_ms);
  ledcWriteTone(0, 0);
}
```

---

## 📚 Referências e Leituras Sugeridas

* [HC-SR04 Datasheet](https://components101.com/sensors/hc-sr04-ultrasonic-sensor)
* [pulseIn() Arduino](https://www.arduino.cc/reference/en/language/functions/advanced-io/pulsein/)
* [ESP32 Pinout Guide](https://randomnerdtutorials.com/esp32-pinout-reference-gpios/)
* [Velocidade do Som](https://www.engineeringtoolbox.com/speed-sound-d_82.html)

---

## 📝 Licença

MIT — sinta-se livre para usar/modificar; mantenha créditos se usar comercialmente.
