
const int trigPin = 9;
const int echoPin = 10;
const int buzzer = 8;

long duration;
float distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < 30 && distance > 0) {
    digitalWrite(buzzer, HIGH);
    Serial.println("WARNING! Object is too close.");
  }
  else {
    digitalWrite(buzzer, LOW);
    Serial.println("Safe Distance");
  }

  delay(500);
}
