int ws = A0;
void setup() {
  Serial.begin(9600);
  pinMode(ws, INPUT);

}

void loop() {
  if(analogRead(ws) > 1){
    Serial.println("Water");
  }
  else{
    Serial.println("No Water");
  }

}
