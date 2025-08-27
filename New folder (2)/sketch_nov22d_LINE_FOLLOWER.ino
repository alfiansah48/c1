#define ENABLE_LEFT_MOTOR 9
#define LEFT_MOTOR_PIN1 2
#define LEFT_MOTOR_PIN2 3

#define ENABLE_RIGHT_MOTOR 10
#define RIGHT_MOTOR_PIN3 4
#define RIGHT_MOTOR_PIN4 5

#define SPEED 255 
unsigned int sensor[5] = {0,0,0,0,0};
void setup() {
    pinMode(ENABLE_LEFT_MOTOR, OUTPUT);
    pinMode(LEFT_MOTOR_PIN1, OUTPUT);
    pinMode(LEFT_MOTOR_PIN2, OUTPUT);

    pinMode(ENABLE_RIGHT_MOTOR, OUTPUT);
    pinMode(RIGHT_MOTOR_PIN3, OUTPUT);
    pinMode(RIGHT_MOTOR_PIN4, OUTPUT);

    pinMode(A1, INPUT);
    pinMode(A2, INPUT);
    pinMode(A3, INPUT);
    pinMode(A4, INPUT);
    pinMode(A5, INPUT);
Serial.begin(9600);
   

}

void loop() {
    readSensors();
    control();

    
}

void readSensors() {
    sensor[0] = digitalRead(A1);
    sensor[1] = digitalRead(A2);
    sensor[2] = digitalRead(A3);
    sensor[3] = digitalRead(A4);
    sensor[4] = digitalRead(A5);
   
}

void control() {
  switch(calculateError()){
    case 0:
      rotateMotor(SPEED, SPEED);
      break;
    case 1:
      rotateMotor(SPEED / 4, SPEED);
      break;
    case 2:
      rotateMotor(-SPEED, SPEED);
      break;
    case -1:
      rotateMotor(SPEED, SPEED / 4);
      break;
    case -2:
      rotateMotor(SPEED, -SPEED);
      break;
      case 4:
      rotateMotor(SPEED, SPEED);
       delay(170);
      rotateMotor (0,  SPEED);
      delay(20);
      break; 
       case-4:
      rotateMotor(SPEED, SPEED);
       delay(170);
      rotateMotor (SPEED,  0);
      delay(20);
      break; 
    default: // 200: status OK / not running
      rotateMotor(0, 0);
      break;
  } 
}

int calculateError() {
  if (sensor[0] == LOW && sensor[1] == LOW && sensor[2] == HIGH && sensor[3] == LOW && sensor[4] == LOW) {
    return 0;
    // maju
  } else if (sensor[0] == LOW && sensor[1] == HIGH && sensor[2] == LOW && sensor[3] == LOW && sensor[4] == LOW) {
    return 4;
    // belok kiri tidak terlalu tajam
  } else if (sensor[0] == LOW && sensor[1] == LOW && sensor[2] == LOW && sensor[3] == HIGH && sensor[4] == LOW) {
    return -4;
    // belok kanan tidak terlau tajam
  } else if (sensor[0] ==HIGH && sensor[1] == LOW && sensor[2] == LOW && sensor[3] == LOW && sensor[4] == LOW) {
    return 2;
    // belok kiri agak tajam
  } else if (sensor[0] == LOW && sensor[1] == LOW && sensor[2] == LOW && sensor[3] == LOW && sensor[4] == HIGH) {
    return -2;
    // belok kanan agak tajam
  } else if (sensor[0] == LOW && sensor[1] == HIGH && sensor[2] == HIGH && sensor[3] == LOW && sensor[4] == LOW) {
    return 1;
    // belok kiri tidak terlalu tajam
  } else if (sensor[0] == LOW && sensor[1] == LOW && sensor[2] == HIGH && sensor[3] == HIGH && sensor[4] == LOW) {
    return -1;
    // belok kanan tidak terlalu tajam
      } else if (sensor[0] == LOW && sensor[1] == LOW && sensor[2] == LOW && sensor[3] == LOW && sensor[4] == HIGH) {
    return -4;
    // belok kanan tajam
      } else if (sensor[0] == HIGH && sensor[1] == LOW && sensor[2] == LOW && sensor[3] == LOW && sensor[4] == LOW) {
    return 4;
    // belok kiri tajam
      } else if (sensor[0] == LOW && sensor[1] == HIGH && sensor[2] == LOW && sensor[3] == HIGH && sensor[4] == LOW) {
    return 0;
      }if (sensor[0] == LOW && sensor[1] == LOW && sensor[2] == LOW && sensor[3] == LOW && sensor[4] == LOW) {
    return 0;

    return 200;
    //
  }

  return 200;
}

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed) {
  if (rightMotorSpeed < 0) {
    digitalWrite(RIGHT_MOTOR_PIN3,HIGH);
    digitalWrite(RIGHT_MOTOR_PIN4,LOW);
  } else if (rightMotorSpeed > 0) {
    digitalWrite(RIGHT_MOTOR_PIN3,LOW);
    digitalWrite(RIGHT_MOTOR_PIN4,HIGH);
  } else {
    digitalWrite(RIGHT_MOTOR_PIN3,LOW);
    digitalWrite(RIGHT_MOTOR_PIN4,LOW);
  }

  if (leftMotorSpeed < 0) {
    digitalWrite(LEFT_MOTOR_PIN1,LOW);
    digitalWrite(LEFT_MOTOR_PIN2,HIGH);
  } else if (leftMotorSpeed > 0) {
    digitalWrite(LEFT_MOTOR_PIN1,HIGH);
    digitalWrite(LEFT_MOTOR_PIN2,LOW);
  } else {   
    digitalWrite(LEFT_MOTOR_PIN1,LOW);
    digitalWrite(LEFT_MOTOR_PIN2,LOW);
  }

  analogWrite(ENABLE_RIGHT_MOTOR, abs(rightMotorSpeed));
  analogWrite(ENABLE_LEFT_MOTOR, abs(leftMotorSpeed));
}
