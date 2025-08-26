
const int trigPin = 9;     
const int echoPin = 10;     
const int buttonPin = 5;   
const int btnLed = 2;    
const int sensorLed = 4;  

volatile bool buttonFlag = false;   
volatile unsigned long lastPress = 0; 
const unsigned long debounceDelay = 200; 
bool btnLedState = false;

long pulseTime;
int rangeCM;

void initUltrasonic() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

int measureDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(12);
  digitalWrite(trigPin, LOW);

  pulseTime = pulseIn(echoPin, HIGH, 30000); 
  return (int)(pulseTime * 0.034 / 2); 
}

void buttonISR() {
  unsigned long now = millis();
  if (now - lastPress > debounceDelay) { 
    buttonFlag = true;
    lastPress = now;
  }
}

void setup() {
  Serial.begin(9600);

  initUltrasonic();

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(btnLed, OUTPUT);
  pinMode(sensorLed, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);

  Serial.println("Setup complete. Waiting for button or sensor...");
}

void loop() {
  if (buttonFlag) {
    btnLedState = !btnLedState; 
    digitalWrite(btnLed, btnLedState);
    Serial.println("Button pressed -> LED toggled ");
    buttonFlag = false; 
  }

  rangeCM = measureDistance();
  Serial.print("Range: ");
  Serial.print(rangeCM);
  Serial.println(" cm");
  Serial.println("Sensor Detected");
  delay(1000);

  if (rangeCM > 0 && rangeCM <= 20) {
    digitalWrite(sensorLed, HIGH);
  } else {
    digitalWrite(sensorLed, LOW);
  }

  delay(120);
}
