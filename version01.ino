// 초음파 센서 핀
const int trigPin = 9;
const int echoPin = 10;

// LED 핀
const int led1 = 4;
const int led2 = 3;
const int led3 = 2;

// 조도센서 핀
const int ldrPin = A0;
const int lightThreshold = 500;  // 조도 기준값 (밝을수록 작음, 0~1023)

// 거리 경계값 (cm)
const int farDist = 6.8;
const int midDist = 5;
const int nearDist = 3;

void setup() {
  Serial.begin(9600);

  // 핀 설정
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  // 조도값 읽기
  int lightValue = analogRead(ldrPin);
  Serial.print("조도값: ");
  Serial.println(lightValue);

  // 어두울 때만 작동
  if (lightValue < lightThreshold) {
    long duration;
    float distance;

    // 초음파로 거리 측정
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH);
    distance = duration * 0.034 / 2;

    Serial.print("거리: ");
    Serial.print(distance);
    Serial.println(" cm");

    // 거리 구간에 따라 LED 제어
    if (distance > farDist) {
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);
    }
    else if (distance > midDist) {
      digitalWrite(led1, HIGH);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);
    }
    else if (distance > nearDist) {
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      digitalWrite(led3, LOW);
    }
    else {
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      digitalWrite(led3, HIGH);
    }
  } 
  else {
    // 밝을 때는 모든 LED 꺼짐
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
  }

  delay(200);  // 감지 속도
}
