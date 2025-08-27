 #include <AFMotor.h>  
#include <NewPing.h>
#include <Servo.h> 

// Setup pin
#define TRIG_PIN A0  
#define ECHO_PIN A1 
#define SERVO_PIN 10

// Setting speed
#define SPEED_KANAN 105
#define SPEED_KIRI 102
#define SPEED_BELOK_KANAN 200
#define SPEED_BELOK_KIRI 200

// Setting Jarak
#define DISTANCE 25
#define MAX_DISTANCE 200

// Setting derajat servo robot
#define LIHAT_LURUS_DEG 87
#define LIHAT_KANAN_DEG 0
#define LIHAT_KIRI_DEG 255

// Setting delay belokan
#define DELAY_BELOK_KANAN 260
#define DELAY_BELOK_KIRI 260 
#define DELAY_BACA_JARAK 200
#define DELAY_MUNDUR 300

// Config Robot
#define USE_BACKWARD (1)

// INITIALIZE LIBRARY
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE); 

AF_DCMotor motorKanan(3, MOTOR12_1KHZ); 
AF_DCMotor motorKiri(4, MOTOR12_1KHZ);

Servo myservo;

int jarakDepan = 100;

void setup() {
  myservo.attach(SERVO_PIN);  // setting pin servo
  lihatKedepan(50);
}

void loop() {
  if (jarakDepan <= DISTANCE) {
    stop();
    delay(200);
    #if(USE_BACKWARD)
    mundur(SPEED_KIRI, SPEED_KANAN);
    delay(DELAY_MUNDUR);
    stop();
    delay(100);
    #endif
    lihatKanan(200);
    int jarakKanan = bacaJarak(DELAY_BACA_JARAK);
    lihatKiri(200);
    int jarakKiri = bacaJarak(DELAY_BACA_JARAK);
    lihatKedepan(200);

    if (jarakKanan >= jarakKiri) {
      belokKanan(SPEED_BELOK_KANAN, SPEED_BELOK_KANAN);
      delay(DELAY_BELOK_KANAN);
      stop();
      delay(DELAY_MUNDUR);
    } else {
      belokKiri(SPEED_BELOK_KIRI, SPEED_BELOK_KIRI);
      delay(DELAY_BELOK_KIRI);
      stop();
      delay(DELAY_MUNDUR);
    }
  } else {
    maju(SPEED_KIRI, SPEED_KANAN);
  }

  jarakDepan = bacaJarak(DELAY_BACA_JARAK);
}

void debugMotor() {
  maju(SPEED_KIRI, SPEED_KANAN);
  delay(3000);
  stop();
  delay(100);
  mundur(SPEED_KIRI, SPEED_KANAN);
  delay(3000);
  stop();
  delay(100);
  belokKanan(SPEED_KIRI, SPEED_KANAN);
  delay(3000);
  stop();
  delay(100);
  belokKiri(SPEED_KIRI, SPEED_KANAN);
  delay(3000);
  stop();
  delay(100);
}

void debugServo() {
  lihatKedepan(2000);
  lihatKanan(2000);
  lihatKedepan(2000);
  lihatKiri(2000);
}

void mundur(int speedKiri, int speedKanan) {
  motorKanan.run(BACKWARD);
  motorKiri.run(BACKWARD);
  motorKanan.setSpeed(speedKanan);
  motorKiri.setSpeed(speedKiri);
}

void maju(int speedKiri, int speedKanan) {
  motorKanan.run(FORWARD);
  motorKiri.run(FORWARD);
  motorKanan.setSpeed(speedKanan);
  motorKiri.setSpeed(speedKiri);
}

void stop() {
  motorKanan.run(RELEASE);
  motorKiri.run(RELEASE);
  motorKanan.setSpeed(0);
  motorKiri.setSpeed(0);
}

void belokKiri(int speedKiri, int speedKanan) {
  motorKanan.run(FORWARD);
  motorKiri.run(BACKWARD);
  motorKanan.setSpeed(speedKanan);
  motorKiri.setSpeed(speedKiri);
}

void belokKanan(int speedKiri, int speedKanan) {
  motorKanan.run(BACKWARD);
  motorKiri.run(FORWARD);
  motorKanan.setSpeed(speedKanan);
  motorKiri.setSpeed(speedKiri);
}

int bacaJarak(int tunda) { 
  delay(70);

  int cm = sonar.ping_cm();
  delay(tunda);
  if(cm == 0) {
    cm = 250;
  }

  return cm;
}

void lihatKedepan(int tunda)
{
    myservo.write(LIHAT_LURUS_DEG); 
    delay(tunda);
}

int lihatKanan(int tunda)
{
    myservo.write(LIHAT_KANAN_DEG); 
    delay(tunda);
}

int lihatKiri(int tunda)
{
    myservo.write(LIHAT_KIRI_DEG); 
    delay(tunda);
}
