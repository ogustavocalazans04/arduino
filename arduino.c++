#include <IRremote.h>


IRrecv irrecv(2);


int estadoPinos[13];
unsigned int i = 0;


decode_results results;
unsigned long key_value = 0;


void setup(){
  Serial.begin(9600);
  irrecv.enableIRIn();
  irrecv.blink13(true);
  pinMode(8, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(12, OUTPUT);
  digitalWrite(8, LOW);
  digitalWrite(10, LOW);
  digitalWrite(12, LOW);
}


void loop(){
  if (irrecv.decode(&results)){
    
    if (results.value == 0XFFFFFFFFF)
      results.value = key_value;
    
    switch(results.value){
      case 0xFD08F7: //1
      mudarEstado(12);
      break;
      case 0xFD8877: //1
      mudarEstado(10);
      break;
      case 0xFD48B7: //1
      mudarEstado(8);
      break;
    }
    key_value = results.value;
    irrecv.resume();
  }
}
    
    
    
    
    
    void mudarEstado(int pin){
  if (estadoPinos[pin]){
        Serial.print("LED do pino ");
        Serial.print(pin);
        Serial.println(" foi desligado.");
        digitalWrite(pin, LOW);
        estadoPinos[pin] = 0;
   } else {
        Serial.print("LED do pino ");
        Serial.print(pin);
        Serial.println(" foi ligado.");
        digitalWrite(pin, HIGH);
        estadoPinos[pin] = 1;
  }
}
  