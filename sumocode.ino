#include <AFMotor.h>

#define SENSOR_IZQ A0
#define SENSOR_DER A1
#define pinTrig 16   // A2
#define pinEcho 17   // A3
#define led 13

AF_DCMotor motorDer(3, MOTOR34_8KHZ);
AF_DCMotor motorIzq(4, MOTOR34_8KHZ);

float distancia;
int UMBRAL = 500;

void setup() {
  Serial.begin(9600);
  pinMode(pinTrig, OUTPUT);
  pinMode(pinEcho, INPUT);
  pinMode(led, OUTPUT);
  delay(5000);
  digitalWrite(led, HIGH);
}

void loop() {
  distancia = medirDistancia();
  Serial.print(" Distancia: ");
  Serial.print(distancia);
  Serial.print(" cm - ");

  manejarlinea();
  
  // Lógica CORREGIDA de movimiento por distancia
  if (distancia > 2 && distancia <= 5) {
    // Muy cerca - empujar con fuerza
    empujar();
    Serial.println("EMPUJANDO");
  } else if (distancia > 5 && distancia < 30) {
    // Distancia media - acercarse
    adelante();
    Serial.println("AVANZANDO");
  } else {
    // Muy lejos o distancia inválida - buscar
    stop();
    buscar();
    Serial.println("BUSCANDO");
  }
  
  delay(100);
}

float medirDistancia() {
  digitalWrite(pinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);
  
  long duracion = pulseIn(pinEcho, HIGH);
  return (duracion * 0.0343) / 2;
}

void buscar(){
  static unsigned long ultimoCambio = 0;
  static int estadoBusqueda = 0;
  static int duracionBusqueda = 0;
  
  // Cambiar estado cada 2 segundos
  if (millis() - ultimoCambio > 2000) {
    estadoBusqueda = random(1); // 0, 1 o 2
    duracionBusqueda = random(1000, 3000); // Duración aleatoria entre 1-3 segundos
    ultimoCambio = millis();
  }
  
  // Ejecutar comportamiento de búsqueda
  switch(estadoBusqueda) {
    case 0:
      adelante();
      Serial.print("BUSCANDO - ADELANTE");
      break;
  }
  
  // Si pasó el tiempo de duración, detenerse
  if (millis() - ultimoCambio > duracionBusqueda) {
    stop();
  }
}

void manejarlinea(){
  int izq = analogRead(SENSOR_IZQ);
  int der = analogRead(SENSOR_DER);

  Serial.print(" IZQ: ");
  Serial.print(izq);  
  Serial.print(" DER: ");
  Serial.print(der);

  if(izq <= UMBRAL || der <= UMBRAL){
   atras();
   delay(1500);
   derecha();
   delay(1500);
   Serial.println(" - EVITANDO LINEA");
  } else {
    Serial.println(); // Salto de línea si no hay línea
  }
}

void empujar(){
  motorIzq.setSpeed(255);
  motorDer.setSpeed(255);
  motorIzq.run(FORWARD);
  motorDer.run(FORWARD);
}

void adelante() {
  motorIzq.setSpeed(87);
  motorDer.setSpeed(255);
  motorIzq.run(FORWARD);
  motorDer.run(FORWARD);
}

void atras(){
  motorIzq.setSpeed(87);
  motorDer.setSpeed(255);
  motorIzq.run(BACKWARD);
  motorDer.run(BACKWARD);
}

void derecha(){
  motorIzq.setSpeed(87);
  motorDer.setSpeed(255);
  motorIzq.run(FORWARD);
  motorDer.run(BACKWARD);
}

void izquierda(){
  motorIzq.setSpeed(87);
  motorDer.setSpeed(255);
  motorIzq.run(BACKWARD);
  motorDer.run(FORWARD);
}

void stop() {
  motorIzq.setSpeed(0);
  motorDer.setSpeed(0);
  motorIzq.run(RELEASE);
  motorDer.run(RELEASE);
