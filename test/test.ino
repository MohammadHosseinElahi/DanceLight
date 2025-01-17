#include <SoftwareSerial.h>
SoftwareSerial bluetooth(10, 11); // RX, TX

#define ledPin 7

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, HIGH);
  Serial.begin(9600);
  bluetooth.begin(9600); 
}

void loop() {

  if (bluetooth.available()) {
    char c = bluetooth.read();
    if(c=='\n' || c==' '){
      Serial.println(state);
      if(state == "helo"){
        digitalWrite(ledPin, HIGH);
        Serial.println("1");
    }
      if(state == "helo3"){
        digitalWrite(ledPin, LOW);
        Serial.println("1");
    }
      state = "";
    }

      else{
      state += c;
    }

  }
}