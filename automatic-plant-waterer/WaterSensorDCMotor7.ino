int ws = A0;
int wsOutput = 3;
int sense = 0;
void setup() {
  Serial.begin(9600);
  pinMode(ws, INPUT);
  pinMode(wsOutput, OUTPUT);
}

void loop() {
  if(analogRead(ws) > 50){
    Serial.println("Water");
    digitalWrite(wsOutput, LOW);
    sense = 0;
  }
  else{
    Serial.println("No Water");
    if(sense == 0){
      digitalWrite(wsOutput, HIGH);
    }
    else if(sense >= 500){
      digitalWrite(wsOutput, LOW);
    }
    sense += 1;
  }
  delay(15);
  Serial.println(sense);

}
