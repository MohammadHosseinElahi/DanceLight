#include <SoftwareSerial.h>
SoftwareSerial bluetooth(10, 11); // RX, TX

String state = "";
#define ledPin 7
String part1, part2; 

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
      c_state();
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


void c_state() {

 
    int dotPosition = state.indexOf('='); 


    if (dotPosition != -1) { 
      String part1 = state.substring(0, dotPosition);
      String part2 = state.substring(dotPosition + 1);

      Serial.println(part1);
      Serial.println(part2);

    } else {
        return 0;
    }

    return 1;

}