// Semaforo Arduino Mega 2560. Pulsador D2 a GND.
const byte leds[] = {8, 9, 10, 9};
const unsigned long normal[] = {5000, 2000, 5000, 2000};
const unsigned long rapido[] = {1000, 500, 1000, 500};
const byte BOTON = 2;
byte fase = 0;
unsigned long inicio, cambioBoton;
bool lectura = HIGH, estable = HIGH;
void mostrar() {
  for (byte p = 8; p <= 10; p++) digitalWrite(p, p == leds[fase] ? HIGH : LOW);
}
void setup() {
  for (byte p = 8; p <= 10; p++) pinMode(p, OUTPUT);
  pinMode(BOTON, INPUT_PULLUP);
  inicio = cambioBoton = millis();
  mostrar();
}
void loop() {
  unsigned long ahora = millis();
  bool nueva = digitalRead(BOTON);
  if (nueva != lectura) { lectura = nueva; cambioBoton = ahora; }
  if (ahora - cambioBoton >= 30) estable = lectura;
  unsigned long duracion = estable == LOW ? rapido[fase] : normal[fase];
  if (ahora - inicio >= duracion) {
    fase = (fase + 1) % 4;
    inicio = ahora;
    mostrar();
  }
}
