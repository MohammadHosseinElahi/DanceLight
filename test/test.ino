#include <SoftwareSerial.h>
SoftwareSerial bluetooth(10, 11); // RX, TX

#define ledPin 7
#define ledPin1 1
#define ledPin2 2
#define ledPin3 3

String state = "";
String part1, part2; 
String plan_status;
int delay_value = 200;
string plans[7] ={
  {"HIGHT","HIGHT","HIGHT"},
  {"HIGHT","LOW","LOW"},
  {"LOW","HIGHT","LOW"},
  {"LOW","LOW","HIGHT"},
  {"HIGHT","HIGHT","LOW"},
  {"LOW","HIGHT","HIGHT"},
  {"HIGHT","LOW","HIGHT"},
  {"LOW","LOW","LOW"}
}

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(ledPin3, OUTPUT);
  digitalWrite(ledPin, HIGH);
  Serial.begin(9600);
  bluetooth.begin(9600); 
}

void loop() {
  if (bluetooth.available()) {
    char c = bluetooth.read();
    if(c=='\n' || c==' '){
      Serial.println(state);

      if (c_state();) {
        if (part1 == "plan") {
          plan_status = part2
        }
      }

      part1 = "";
      part2 = "";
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

void plan() {
  if (plan_status=="on"){
    for (int i=0;i=7;i++)
    digitalWrite(ledPin1,plans[i][0])
    digitalWrite(ledPin2,plans[i][1])
    digitalWrite(ledPin3,plans[i][2])
    delay(delay_value)
  }
}