#include <SoftwareSerial.h>
SoftwareSerial bluetooth(10, 11);

#define ledPin 7
#define ledPin1 7
#define ledPin2 2
#define ledPin3 3

String state = "";
String part1 = "";
String part2 = ""; 
String plan_status = "";
String b = "";
int led_of;
String of = "";
int i = 0;
int delay_value = 200;
int plans[8][3] ={
  {1,1,1},
  {1,0,0},
  {0,1,0},
  {0,0,1},
  {1,1,0},
  {0,1,1},
  {1,0,1},
  {0,0,0}
};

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
  plan();
  read();
  
}

void read() {
  if (bluetooth.available()) {
    char c = bluetooth.read();
    if(c=='\n' || c==' '){
      c_state();
      Serial.println(b);
      if (b == "t") {
        Serial.println("hello1");
        Serial.println(part1);
        if (part1 == "plan") {
          Serial.println("hello2");
          plan_status = part2;
        }
        else if (part1 == "on" || part1 == "off") {
          of = part1;
          led_of = part2.toInt();
          Serial.println("skldfj");
          on_off();
        }
        else if (part1 == "delay") {
          delay_value = part2.toInt();
          Serial.println(delay_value);
        }
      }

      part1 = "";
      part2 = "";
      state = "";
      b = "";
    }
      else{
      state += c;
    }
  }
}
void c_state() {
    int dotPosition = state.indexOf('='); 

    if (dotPosition != -1) { 
      part1 = state.substring(0, dotPosition);
      part2 = state.substring(dotPosition + 1);

      Serial.println(part1);
      Serial.println(part2);
      b = "t";  
    } else {
        b = "f";
    }
}

void plan() {
  if (plan_status=="on"){
    Serial.println("hello");
    for (i;i<8;i++){
      digitalWrite(ledPin1,plans[i][0]);
      digitalWrite(ledPin2,plans[i][1]);
      digitalWrite(ledPin3,plans[i][2]);
      delay(delay_value);     
      read();
    }
    i = 0;
  }
}

void on_off() {
  if (of=="on") {
    digitalWrite(led_of, 1);
  }
  else if (of="off") {
    digitalWrite(led_of, 0);
  }
}