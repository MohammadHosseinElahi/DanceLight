#include <SoftwareSerial.h>
SoftwareSerial bluetooth(11,12);

#define ledPin1 8
#define ledPin2 9
#define ledPin3 10

String state = "";
String part1 = "";
String part2 = ""; 
String plan_status = "rgb";
String b = "";
int led_of;
String of = "";
int i = 0;
int delay_value = 300;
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
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(ledPin3, OUTPUT);
  Serial.begin(9600);
  bluetooth.begin(9600); 
}

void loop() {
  plan();
  read();  
}

void read() {
  if (bluetooth.available()) {
    Serial.println("sdf");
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
          Serial.println("skldfj1");
          Serial.println(part2);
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
      Serial.println("hello1");
      Serial.println(part1);
      Serial.println(part2);
    } else {
        b = "f";
    }
}

void plan() {
  if (plan_status=="rgb"){
    Serial.println(plan_status);
    for (i;i<8;i++){
      digitalWrite(ledPin1,plans[i][0]);
      digitalWrite(ledPin2,plans[i][1]);
      digitalWrite(ledPin3,plans[i][2]);
      delay(delay_value);     
      read();
      Serial.println("llk3");
    }
    i = 0;
    Serial.println(i);
  }
  else if (plan_status=="pol"){
    digitalWrite(ledPin3,0);
    Serial.println(plan_status);
    for (i;i<2;i++){
      digitalWrite(ledPin1,1);
      digitalWrite(ledPin2,0);
      delay(delay_value); 
      digitalWrite(ledPin1,0);
      digitalWrite(ledPin2,1);
      delay(delay_value);     
      read();
      Serial.println("llk3");
    }
    i = 0;
    Serial.println(i);
  }
  else if (plan_status=="1"){
    digitalWrite(ledPin2,0);
    digitalWrite(ledPin3,0);
    Serial.println(plan_status);
    for (i;i<2;i++){
      digitalWrite(ledPin1, 0);
      delay(delay_value);
      digitalWrite(ledPin1, 1);
      delay(delay_value);
    }
    i = 0;
    Serial.println(i);
  }
  else if (plan_status=="2"){
    digitalWrite(ledPin1,0);
    digitalWrite(ledPin3,0);
    Serial.println(plan_status);
    for (i;i<2;i++){
      digitalWrite(ledPin2, 0);
      delay(delay_value);
      digitalWrite(ledPin2, 1);
      delay(delay_value);
    }
    i = 0;
    Serial.println(i);
  }
  else if (plan_status=="3"){
    digitalWrite(ledPin1,0);
    digitalWrite(ledPin2,0);
    Serial.println(plan_status);
    for (i;i<2;i++){
      digitalWrite(ledPin3, 0);
      delay(delay_value);
      digitalWrite(ledPin3, 1);
      delay(delay_value);
    }
    i = 0;
    Serial.println(i);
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