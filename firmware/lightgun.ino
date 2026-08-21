#include "Keyboard.h"
#include "Mouse.h"
int Key_pin = A5;
int Key_read;
 




void setup() {
  // put your setup code here, to run once:
  pinMode(7, INPUT_PULLUP);
  Serial.begin(9600);
}




void loop() {
  //Key_read = analogRead(Key_pin);
  if(digitalRead(7) == 0){
    Mouse.click();
  }
  int k = analogRead(Key_pin);
  if (k < 10) Keyboard.write('a');
  if (k > 130 and k < 160) Keyboard.write('w');
  if (k > 600 and k < 630) Keyboard.write('r');
  if (k > 500 and k < 530) Keyboard.write('d');
  if (k > 330 and k < 360) Keyboard.write('s');
  delay(150);
 
}

