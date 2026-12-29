// Dos LED parpadeando a ritmos distintos y un pulsador leído sin bloqueos,
// usando millis() en lugar de delay().
// Tutorial completo: https://miscosasdeelectronica.blogspot.com/2026/12/arduino-millis-sin-delay.html

const int LED_A = 12;       // parpadea cada 500 ms
const int LED_B = 13;       // parpadea cada 1300 ms
const int PULSADOR = 2;     // a GND, con INPUT_PULLUP

const unsigned long INTERVALO_A = 500;
const unsigned long INTERVALO_B = 1300;

unsigned long anteriorA = 0;
unsigned long anteriorB = 0;
bool estadoA = LOW;
bool estadoB = LOW;
bool pausado = false;
int lecturaAnterior = HIGH;

void setup() {
  pinMode(LED_A, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(PULSADOR, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  unsigned long ahora = millis();

  // Tarea 1: LED A
  if (!pausado && ahora - anteriorA >= INTERVALO_A) {
    anteriorA = ahora;
    estadoA = !estadoA;
    digitalWrite(LED_A, estadoA);
  }

  // Tarea 2: LED B
  if (!pausado && ahora - anteriorB >= INTERVALO_B) {
    anteriorB = ahora;
    estadoB = !estadoB;
    digitalWrite(LED_B, estadoB);
  }

  // Tarea 3: el pulsador pausa o reanuda (responde al instante)
  int lectura = digitalRead(PULSADOR);
  if (lectura == LOW && lecturaAnterior == HIGH) {
    delay(20); // antirrebote corto
    if (digitalRead(PULSADOR) == LOW) {
      pausado = !pausado;
      Serial.println(pausado ? "Pausado" : "Reanudado");
    }
  }
  lecturaAnterior = lectura;
}
