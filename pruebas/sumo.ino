// sensores ultrasonicos
const int trigAdelante=0;
const int echoAdelante=0;
const int trigLadoX=0;
const int echoLadoX=0;
// sensores infrarojos
const int infrarojoAtras=0;// PIN ANALOGICO
const int infrarojoLadoX=0;// PIN ANALOGICO
// motores 
//la distincion de los motores se mostrara de frente  
const int motorIzquierda=0; 
const int motorDerecha=0; 
const int ENA=0;//PWM
const int ENV=0;//PWM

// variables globales 
bool esRoundIniciado=false ;
bool esInterruptorPrendido=false;
int round=0;





void setup() {
  pinMode(trigAdelante,OUTPUT);  // put your setup code here, to run once:
  pinMode(echoAdelante,INPUT);
  pinMode(trigLadoX,OUTPUT);
  pinMode(echoLadoX,INPUT);
  pinMode(infrarojoAtras,INPUT);
  pinMode(infrarojoLadoX,INPUT);
  pinMode(motorIzquierda,OUTPUT);
  pinMode(motorDerecha,OUTPUT);
  pinMode(ENA,OUTPUT);
  pinMode(ENV,OUTPUT);

   delay(3500);  

}

void loop() {
  // lectura de sensores IR
  int valorInfrarojoATRAS= digitalRead(infrarojoAtras);
  int valorInfrarojoLADOX= digitalRead(infrarojoLadoX);
  // lectura de sensores ultrasonicos 
  float distanciaOponenteFrente=calcularDistanciaOponente(trigAdelante,echoAdelante);
  float distanciaOponenteLadoX=calcularDistanciaOponente(trigLadoX,echoLadoX);

  if(esRoundIniciado==false){
      if(round==0){
        // evaluar tipo de round 
         // en base al tipo de round ejecutar el primer movimiento del sumo
        const bool eslineaBlancaDetectada= lineaBlancaDetectada(valorInfrarojoATRAS, valorInfrarojoLADOX );
        if( eslineaBlancaDetectada== true){
          round=3;
          esRoundIniciado= true;
          // primer movimiento del sumo round 3 iniciado por que emieza en la linea blanca 
          moverSumoAdelante();

        } else{ 
          // round 1 o 2 
          round = 1;
          // el primer movimiento del sumo en round 1 o 2 al no detectar linea, porque empieza al centro de la plataforma 
          moverSumoAdelante();
          
        }

      } else if (round !=3) {
        // evaluar raund 1 o 2 para iniciar round 
        const bool eslineaBlancaDetectada= lineaBlancaDetectada(valorInfrarojoATRAS, valorInfrarojoLADOX);
        if( eslineaBlancaDetectada== true){
           esRoundIniciado= true;
           moverSumoAtras();
        }
      }
  } else {
          // logica de round iniciado 
    // esto significa que ya esta en la linea blanca y se mueve al centro de la plataforma 
     
    // infrarojo esquiva linea blanca 
    evadirLineaBlanca();
    // ultrasonico buscar y atacar oponente  

  }
}
bool lineaBlancaDetectada( int valorInfrarojoAtras,int valorInfrarojoLadoX ){
 // evaluar si hay linea blanca 
 //sensor infrarojo
// devolver true si es linea detectada 
// devolver false si no es linea detectada 
   /* if (valorInfrarojoAtras== HIGH ||valorInfrarojoLadoX== HIGH ){
        return true;
     }   else{
        return false;
     }*/

      /*bool resultado=false;
     if (valorInfrarojoAtras== HIGH ||valorInfrarojoLadoX== HIGH ){
       resultado= true; 
     } else{ 
       resultado= false;
     }   
     return resultado;*/

      bool resultado=false;
     if (valorInfrarojoAtras== HIGH ||valorInfrarojoLadoX== HIGH ){
       resultado= true; 
     }
     return resultado;
// TODO investigar operacion ternaria 
}
void moverSumoAdelante(){
// TODO completar la logica 




}

void moverSumoAtras(){
//TODO COMPLETAR LOGICA 

}

void moverSumoIzquierda(){
//TODO COMPLETAR LOGICA

}

void moverSumoDerecha(){
//TODO COMPLETAR LOGICA

}

void evadirLineaBlanca(){
// TODO COMPLETAR LOGICA
}
float calcularDistanciaOponente(int trig, int echo){
//TODO COMPLETAR LOGICA

}
