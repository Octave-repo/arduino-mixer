//Analog 0
const int pot = A0;
//Digital 2
const int button = 2;

int current_state = HIGH;
int previous_state = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(button, INPUT_PULLUP);
}

void loop() {
  current_state = digitalRead(button);
  int val = analogRead(pot);

  Serial.println(val);
  /*if (previous_state == HIGH && current_state == LOW){
    Serial.println("BUTT");
  }*/
  
  previous_state = current_state;
  delay(10);
}