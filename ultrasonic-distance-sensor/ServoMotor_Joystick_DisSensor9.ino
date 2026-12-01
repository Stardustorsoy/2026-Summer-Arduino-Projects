#include <Servo.h>

Servo myServo;

int servoPin = 13;
int pinY = A0;
int pinX = A1;
int pinPressed = 12;
int trig = 2;
int echo = 3;
int buzzer = 11;

long duration;
float distance;

void setup() {
  Serial.begin(9600);
  myServo.attach(servoPin);
  pinMode(pinPressed, INPUT_PULLUP);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  int y = analogRead(A0);
  int x = analogRead(A1);
  distance = 0;
  digitalWrite(trig, LOW);
  noTone(buzzer);
  myServo.write(map(x,0,508,0,89));
  myServo.write(map(x,509,511,90,90));
  myServo.write(map(x,512,1023,91,180));
  
  if(digitalRead(pinPressed) == LOW){
    digitalWrite(trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(trig, LOW);

    duration = pulseIn(echo, HIGH);

    distance = duration * 0.034 / 2;
    Serial.print("Object is ");
    Serial.print(distance);
    Serial.println(" cm away");

    int pitch = map(distance, 2, 75, 250, 1000);
    int beepDuration = map(distance, 2, 75, 100, 2000);
    
    long currentMillis = millis();
    long lastBuzzerTime = 0;
    bool buzzerOn = false;

    if(buzzerOn == true){
      if(currentMillis - lastBuzzerTime >= beepDuration){
        noTone(buzzer);
        buzzerOn = false;
        lastBuzzerTime = currentMillis;
      }
    } else {
      if(currentMillis - lastBuzzerTime >= beepDuration){
        tone(buzzer, pitch);
        buzzerOn = true;
        lastBuzzerTime = currentMillis;
      }
    }

  }

  delay(100);
}
