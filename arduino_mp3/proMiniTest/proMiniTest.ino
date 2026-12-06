void setup() {
  // put your setup code here, to run once:
  pinMode(11, OUTPUT); 
}

void loop() {
digitalWrite(11,HIGH);
delay(25);
digitalWrite(11,LOW);
delay(200);

digitalWrite(13,HIGH);
delay(250);
digitalWrite(13,LOW);
delay(200);

}
