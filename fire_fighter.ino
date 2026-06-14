#include <SoftwareSerial.h>

#define enA 10
#define in1 9
#define in2 8
#define in3 7
#define in4 6
#define enB 5

#define ir_R A0
#define ir_F A1
#define ir_L A2

#define servoPin A4
#define pump A5

SoftwareSerial BT(2, 3); // RX,TX

int Speed = 160;
int s1, s2, s3;
char cmd;
bool autoMode = true;

//------------------------------------------------
// Setup
//------------------------------------------------
void setup()
{
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(ir_R, INPUT);
  pinMode(ir_F, INPUT);
  pinMode(ir_L, INPUT);

  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(servoPin, OUTPUT);
  pinMode(pump, OUTPUT);

  analogWrite(enA, Speed);
  analogWrite(enB, Speed);

  digitalWrite(pump, LOW);

  centerServo();
}

//------------------------------------------------
// Main Loop
//------------------------------------------------
void loop()
{
  if (BT.available())
  {
    cmd = BT.read();

    switch (cmd)
    {
      case 'A':
        autoMode = true;
        Stop();
        break;

      case 'M':
        autoMode = false;
        Stop();
        break;

      case 'F':
        if (!autoMode) forword();
        break;

      case 'B':
        if (!autoMode) backword();
        break;

      case 'L':
        if (!autoMode) turnLeft();
        break;

      case 'R':
        if (!autoMode) turnRight();
        break;

      case 'S':
        if (!autoMode) Stop();
        break;

      case 'P':
        digitalWrite(pump, HIGH);
        break;

      case 'O':
        digitalWrite(pump, LOW);
        break;
    }
  }

  if (autoMode)
  {
    autoFireMode();
  }
}

//------------------------------------------------
// Auto Fire Fighting
//------------------------------------------------
void autoFireMode()
{
  s1 = analogRead(ir_R);
  s2 = analogRead(ir_F);
  s3 = analogRead(ir_L);

  Serial.print(s1);
  Serial.print("\t");
  Serial.print(s2);
  Serial.print("\t");
  Serial.println(s3);

  if (s1 < 250)
  {
    Stop();
    extinguishRight();
  }
  else if (s2 < 350)
  {
    Stop();
    extinguishFront();
  }
  else if (s3 < 250)
  {
    Stop();
    extinguishLeft();
  }
  else if (s1 >= 251 && s1 <= 700)
  {
    digitalWrite(pump, LOW);
    backword();
    delay(100);
    turnRight();
    delay(200);
  }
  else if (s2 >= 251 && s2 <= 800)
  {
    digitalWrite(pump, LOW);
    forword();
  }
  else if (s3 >= 251 && s3 <= 700)
  {
    digitalWrite(pump, LOW);
    backword();
    delay(100);
    turnLeft();
    delay(200);
  }
  else
  {
    Stop();
    digitalWrite(pump, LOW);
  }

  delay(20);
}

//------------------------------------------------
// Fire Extinguishing Functions
//------------------------------------------------
void extinguishFront()
{
  digitalWrite(pump, HIGH);

  for (int angle = 90; angle <= 140; angle += 3)
    servoPulse(servoPin, angle);

  for (int angle = 140; angle >= 40; angle -= 3)
    servoPulse(servoPin, angle);

  for (int angle = 40; angle <= 90; angle += 3)
    servoPulse(servoPin, angle);

  digitalWrite(pump, LOW);
}

void extinguishRight()
{
  digitalWrite(pump, HIGH);

  for (int angle = 90; angle >= 40; angle -= 3)
    servoPulse(servoPin, angle);

  for (int angle = 40; angle <= 90; angle += 3)
    servoPulse(servoPin, angle);

  digitalWrite(pump, LOW);
}

void extinguishLeft()
{
  digitalWrite(pump, HIGH);

  for (int angle = 90; angle <= 140; angle += 3)
    servoPulse(servoPin, angle);

  for (int angle = 140; angle >= 90; angle -= 3)
    servoPulse(servoPin, angle);

  digitalWrite(pump, LOW);
}

//------------------------------------------------
// Servo Functions
//------------------------------------------------
void centerServo()
{
  servoPulse(servoPin, 90);
}

void servoPulse(int pin, int angle)
{
  int pwm = (angle * 11) + 500;

  digitalWrite(pin, HIGH);
  delayMicroseconds(pwm);
  digitalWrite(pin, LOW);

  delay(50);
}

//------------------------------------------------
// Motor Functions
//------------------------------------------------
void forword()
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void backword()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void turnLeft()
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void Stop()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}