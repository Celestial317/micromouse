#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>

#define XSHUT_1 18
#define XSHUT_2 5
#define XSHUT_3 23
#define ENCODER_A_PIN 35  // Encoder 1 Signal A
#define ENCODER_B_PIN 34  // Encoder 1 Signal B
#define ENCODER_C_PIN 25  // Encoder 2 Signal A
#define ENCODER_D_PIN 26  // Encoder 2 Signal B
#define MOTOR_PIN_IN1 33  // Motor 1 Control IN1
#define MOTOR_PIN_IN2 32  // Motor 1 Control IN2
#define MOTOR_ENABLE_1 14 // Motor 1 Enable (PWM)
#define MOTOR_ENABLE_2 13 // Motor 2 Enable (PWM)

Adafruit_VL53L0X left_tof = Adafruit_VL53L0X();
Adafruit_VL53L0X right_tof = Adafruit_VL53L0X();
Adafruit_VL53L0X front_tof = Adafruit_VL53L0X();
// Encoder variables
volatile int encoderPos1 = 0;
volatile int encoderPos2 = 0;
int lastEncoded1 = 0;
int lastEncoded2 = 0;
int mot1speed=164;
int mot2speed=164;


// Interrupt service routine for Encoder 1 (A)
void readEncoderA() {
  int MSB = digitalRead(ENCODER_A_PIN);
  int LSB = digitalRead(ENCODER_B_PIN);

  int encoded = (MSB << 1) | LSB;
  int sum = (lastEncoded1 << 2) | encoded;

  if (sum == 0b1101 || sum == 0b0110) encoderPos1++;  // Clockwise rotation
  if (sum == 0b1001 || sum == 0b1110) encoderPos1--;  // Counterclockwise rotation

  lastEncoded1 = encoded;
}

// Interrupt service routine for Encoder 1 (B)
void readEncoderB() { readEncoderA(); }

// Interrupt service routine for Encoder 2 (C)
void readEncoderC() {
  int MSB = digitalRead(ENCODER_C_PIN);
  int LSB = digitalRead(ENCODER_D_PIN);

  int encoded = (MSB << 1) | LSB;
  int sum = (lastEncoded2 << 2) | encoded;

  if (sum == 0b1101 || sum == 0b0110) encoderPos2++;  // Clockwise rotation
  if (sum == 0b1001 || sum == 0b1110) encoderPos2--;  // Counterclockwise rotation

  lastEncoded2 = encoded;
}

// Interrupt service routine for Encoder 2 (D)
void readEncoderD() { readEncoderC(); }

// Reverse motor direction function
void reverseMotorDirection(int motor) {
  if (motor == 0) {
    // Reverse Motor 1 direction
    digitalWrite(MOTOR_PIN_IN1, !digitalRead(MOTOR_PIN_IN1));
    digitalWrite(MOTOR_PIN_IN2, !digitalRead(MOTOR_PIN_IN2));
  }
}

void calibrate() {
  int cnt=0;
  while (cnt<20){
    Serial.print("Encoder 1 Position: ");
    Serial.print(encoderPos1);
    Serial.print(" | Encoder 2 Position: ");
    Serial.println(encoderPos2);
  if(encoderPos1>encoderPos2+5 && encoderPos1>500) {
  encoderPos1=0;
  encoderPos2=0;
  mot1speed+=1;
  mot2speed-=1;
  analogWrite(MOTOR_ENABLE_1, mot1speed); // 50% speed
  analogWrite(MOTOR_ENABLE_2, mot2speed); // 50% speed
  Serial.print("Motor 1 Speed: ");
  Serial.print(mot1speed);
  Serial.print("Motor 2 Speed: ");
  Serial.println(mot2speed);
  delay(100);

}
else if(encoderPos2>encoderPos1+5 && encoderPos2>500) {
  encoderPos1=0;
  encoderPos2=0;
  mot2speed+=1;
  mot1speed-=1;
  analogWrite(MOTOR_ENABLE_1, mot1speed); // 50% speed
  analogWrite(MOTOR_ENABLE_2, mot2speed); // 50% speed
  Serial.print("Motor 1 Speed: ");
  Serial.print(mot1speed);
  Serial.print("Motor 2 Speed: ");
  Serial.println(mot2speed);
  delay(100);

} else if (encoderPos1>500){

  cnt+=1;
}
}
}

void turnRight() {
  
  encoderPos1=0;
  encoderPos2=0;
  digitalWrite(MOTOR_PIN_IN1, 0);
  digitalWrite(MOTOR_PIN_IN2, 1);
  while (encoderPos1<320){
    Serial.print("Encoder 1 Position: ");
  Serial.print(encoderPos1);
  Serial.print(" | Encoder 2 Position: ");
  Serial.println(encoderPos2);
  }
  digitalWrite(MOTOR_PIN_IN1, 1);
  digitalWrite(MOTOR_PIN_IN2, 1);
}

void turnLeft() {
  encoderPos1=0;
  encoderPos2=0;
  digitalWrite(MOTOR_PIN_IN1, 1);
  digitalWrite(MOTOR_PIN_IN2, 0);
  while (encoderPos2<320){
    Serial.print("Encoder 1 Position: ");
  Serial.print(encoderPos1);
  Serial.print(" | Encoder 2 Position: ");
  Serial.println(encoderPos2);
  }
  digitalWrite(MOTOR_PIN_IN1, 1);
  digitalWrite(MOTOR_PIN_IN2, 1);
}

void stopp() {
  encoderPos1=0;
  encoderPos2=0;
  digitalWrite(MOTOR_PIN_IN1, 0);
  digitalWrite(MOTOR_PIN_IN2, 0);
  delay(1000);
  digitalWrite(MOTOR_PIN_IN1, 1);
  digitalWrite(MOTOR_PIN_IN2, 1);
}


void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  Wire.setClock(50000);
  
  pinMode(XSHUT_1, OUTPUT);
  pinMode(XSHUT_2, OUTPUT);
  pinMode(XSHUT_3, OUTPUT);
  
  digitalWrite(XSHUT_1, LOW);
  digitalWrite(XSHUT_2, LOW);
  digitalWrite(XSHUT_3, LOW);
  delay(100);
  
  initializeSensor(left_tof, XSHUT_1, 0x30);
  delay(1000);
  initializeSensor(right_tof, XSHUT_2, 0x31);
  delay(1000);
  initializeSensor(front_tof, XSHUT_3, 0x29);
  delay(1000);
  // Set motor driver control pins as output
  pinMode(MOTOR_PIN_IN1, OUTPUT);
  pinMode(MOTOR_PIN_IN2, OUTPUT);
  pinMode(MOTOR_ENABLE_1, OUTPUT);
  pinMode(MOTOR_ENABLE_2, OUTPUT);

  // Set encoder pins as input with pull-up resistors
  pinMode(ENCODER_A_PIN, INPUT_PULLUP);
  pinMode(ENCODER_B_PIN, INPUT_PULLUP);
  pinMode(ENCODER_C_PIN, INPUT_PULLUP);
  pinMode(ENCODER_D_PIN, INPUT_PULLUP);

  // Attach interrupts to encoder pins for tracking position and direction
  attachInterrupt(digitalPinToInterrupt(ENCODER_A_PIN), readEncoderA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_B_PIN), readEncoderB, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_C_PIN), readEncoderC, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_D_PIN), readEncoderD, CHANGE);

  // Set initial motor direction and speed
  digitalWrite(MOTOR_PIN_IN1, HIGH);
  digitalWrite(MOTOR_PIN_IN2, HIGH);

  analogWrite(MOTOR_ENABLE_1, mot1speed); // 50% speed
  analogWrite(MOTOR_ENABLE_2, mot2speed); // 50% speed
  // calibrate();
  // delay(2000);
  // turnRight();
  // delay(1000);
  calibrate();
  delay(1000);
  stopp();
  stopp();
  stopp();
  stopp();
}

void initializeSensor(Adafruit_VL53L0X &lox, int xshutPin, uint8_t address) {
    digitalWrite(xshutPin, HIGH);
    delay(100);
    if (!lox.begin(address)) {
        Serial.print("Failed to initialize sensor at address 0x");
        Serial.println(address, HEX);
        // while (1);
    }
    Serial.print("Sensor initialized at address 0x");
    Serial.println(address, HEX);
}

int readSensor(Adafruit_VL53L0X &lox, const char* sensorName) {
    VL53L0X_RangingMeasurementData_t measure;
    lox.rangingTest(&measure, false);
    if (measure.RangeStatus != 4) {
        return measure.RangeMilliMeter;
    } else {
        return 10000;
    }
}

void fix_path() {
  if (readSensor(left_tof,"ded")< readSensor(right_tof, "ded")) {
    mot1speed-=1;
    mot2speed+=1;
    analogWrite(MOTOR_ENABLE_1, mot1speed); // 50% speed
    analogWrite(MOTOR_ENABLE_2, mot2speed);
  } else {
    mot2speed-=1;
    mot1speed+=1;
    analogWrite(MOTOR_ENABLE_1, mot1speed); // 50% speed
    analogWrite(MOTOR_ENABLE_2, mot2speed);
  }
}

void loop() {
  // Print encoder positions
  if (readSensor(front_tof,"ded")>150 && readSensor(left_tof,"ded")<100 && readSensor(right_tof, "ded")<100) {
    fix_path();
  }


  if (readSensor(front_tof,"ded")<150) {
    turnLeft();
  }

}
