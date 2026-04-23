//hacer un juego que consiste en 5 leds y un pulsador. Cuando se acciona el pulsador en el led del medio, se incrementa la velocidad
//y me indique por monitor seria cuantas veces acerte
//pines leds: 0,2,4,5,18. El led 4 es el led del medio
//pulsador 25
#include <Arduino.h>
int leds[5]={0,2,4,5,18};
int puls = 25;
int i=0;
uint32_t t=1000;

volatile bool flag = false;
void IRAM_ATTR toggle(){      //IRAM_ATTR pone la RAM interna del ESP, es mejor y siempre se pone
  flag=true;                  //cuando detecta que se pulso, la defino cxomo TRUE para la ISR
  
  if(flag){
    flag=false;
    if(i==2){
      t=t*0.8;
      Serial.println("muy bien pebe");
    }
    else{
      t=1000;
      Serial.println("serapio");
      
    }
  }
}

void setup() {
  for(i=0;i<5;i++){
    pinMode(leds[i], OUTPUT);
  }
  pinMode(puls,INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(puls),toggle,FALLING);
  Serial.begin(115200);
}

void loop() {
  for(i=0;i<5;i++){
    digitalWrite(leds[i],HIGH);
    delay(t);
    digitalWrite(leds[i],LOW);
  }
}
