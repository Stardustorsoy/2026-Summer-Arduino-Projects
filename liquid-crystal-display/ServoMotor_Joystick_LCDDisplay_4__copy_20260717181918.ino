#include <Servo.h>

#include <LiquidCrystal.h>

int rs = 2;
int en = 3;
int d4 = 6;
int d5 = 7;
int d6 = 8;
int d7 = 9;
int VRx = A1;
int VRy = A0;
int SW = 11;
int servoPin = 5;

LiquidCrystal lcd(rs,en,d4,d5,d6,d7);

Servo myServo;

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);
  myServo.attach(servoPin);
  pinMode(SW, INPUT_PULLUP);
  lcd.setCursor(0,0);
  lcd.print("X: ");
  lcd.setCursor(0,1);
  lcd.print("Y: ");
}

void loop() {
  int x = analogRead(A1);
  int y = analogRead(A0);
  lcd.setCursor(3,0);
  lcd.print(x);
  lcd.print(" ");
  lcd.setCursor(3,1);
  lcd.print(y);
  lcd.print(" ");
  myServo.write(map(x,0,1023,0,180));
}
