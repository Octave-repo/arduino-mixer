//Analog 0
const int pot = A0;
//Digital 2
const int button = 2;

int current_state = HIGH;
int previous_state = HIGH;
int is_pressed = 0;
int val = 0;
char buffer[32];

void setup() {
  Serial.begin(9600);
  pinMode(button, INPUT_PULLUP);
}

void loop() {
  current_state = digitalRead(button);
  val = analogRead(pot);

  if (previous_state == HIGH && current_state == LOW){
    is_pressed = 1;
  }
  //Not optimal I think?
  snprintf(buffer, sizeof(buffer), "%d;%d", val, is_pressed);

  Serial.println(buffer);

  is_pressed = 0;  
  previous_state = current_state;
  delay(10);
}