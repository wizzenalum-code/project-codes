// Define the pins connected to the L298N motor driver for Motor A
const int steeringSpeedOut = 10;   
const int steeringOut1 = 8;
const int steeringOut2 = 9;
const int motorSpeedOut = 5;
const int motorOut1 = 7;
const int motorOut2 = 6;

const int RH_ASK_MAX_MESSAGE_LEN = 12;

#include <RH_ASK.h> 
RH_ASK driver; 

struct PWMData {
  byte pwm1;
  byte pwm2;
};

void setup() {
  // Set all the motor control pins as outputs
  pinMode(motorSpeedOut, OUTPUT);
  pinMode(motorOut1, OUTPUT);
  pinMode(motorOut2, OUTPUT);
  
  pinMode(steeringSpeedOut, OUTPUT);
  pinMode(steeringOut1, OUTPUT);
  pinMode(steeringOut2, OUTPUT);
  // autoSequance()
  stopCar();
  goStraight();

  // Initialize Serial communication for debugging (optional)
  Serial.begin(9600);

  // --- RF Receiver Setup ---
  if (!driver.init()) {
    Serial.println("RF driver initialization failed!");
  } else {
    Serial.println("RF driver initialized successfully. Waiting for data...");
  }

  // Serial.println("Car Control System Ready!");
}

void loop() {
  // --- RF Receiver Loop ---
  uint8_t buf[sizeof(PWMData)]; // Buffer to hold the received data
  uint8_t buflen = sizeof(buf); // Length of the buffer

  // Check if a packet is available
  if (driver.recv(buf, &buflen)) {
    // Cast the received buffer back to the PWMData struct
    PWMData receivedData = *(PWMData*)buf;
    integrateCar(110, 140, receivedData);
    

    // // Print the received values
    // Serial.print("Received PWM1: ");
    // Serial.print(receivedPwm1);
    // Serial.print(" | Received PWM2: ");
    // Serial.println(receivedPwm2);
  }
  
}


// methods to control the car

void integrateCar(int mid_lower, int mid_upper, PWMData receivedData){
  // Extract the PWM values into separate integer variables
  int receivedPwm1 = receivedData.pwm1;
  int receivedPwm2 = receivedData.pwm2;

  if(receivedPwm1<mid_lower){
    moveBackward(mapDataMotor(receivedPwm1));
  }
  if(receivedPwm1>mid_upper){
    moveForward(mapDataMotor(receivedPwm1));
  }
  if(receivedPwm2<mid_lower){
    turnRight(mapDataSteering(receivedPwm2));
  }
  if(receivedPwm2>mid_upper){
    turnLeft(mapDataSteering(receivedPwm2));
  }
  if(receivedPwm2>mid_lower &&  receivedPwm2<mid_upper){
    goStraight();
  }
  if(receivedPwm1>mid_lower &&  receivedPwm1<mid_upper){
    stopCar();
  }
}

int mapDataMotor(int data){
  if(data<125){
    return map(data, 0,125, 100, 0);
  }else{
    return map(data, 125, 255, 0, 100);
  }
}

int mapDataSteering(int data){
  if(data<125){
    return map(data, 0,125, 255, 0);
  }else{
    return map(data, 125, 255, 0, 255);
  }
}

void goStraight(){
  digitalWrite(steeringOut1, LOW);
  digitalWrite(steeringOut2, LOW);
  analogWrite(steeringSpeedOut, 0);
}

void turnRight(int speed){
  digitalWrite(steeringOut1, LOW);
  digitalWrite(steeringOut2, HIGH);
  analogWrite(steeringSpeedOut, speed);
}

void turnLeft(int speed){
  digitalWrite(steeringOut1, HIGH);
  digitalWrite(steeringOut2, LOW);
  analogWrite(steeringSpeedOut, speed);
}

void stopCar() {
  digitalWrite(motorOut1, LOW);
  digitalWrite(motorOut2, LOW);
  analogWrite(motorSpeedOut, 0);
}

void moveForward(int speed) {
  // Set direction
  digitalWrite(motorOut1, HIGH);
  digitalWrite(motorOut2, LOW);
  // Set speed using PWM (analogWrite)
  analogWrite(motorSpeedOut, speed);
}

void moveBackward(int speed) {
  // Set direction
  digitalWrite(motorOut1, LOW);
  digitalWrite(motorOut2, HIGH);
  // Set speed using PWM (analogWrite)
  analogWrite(motorSpeedOut, speed);
}

void autoSequance(){
  // Ensure car is on its initial state.
  turnRight(100);
  delay(1000);
  goStraight();
  delay(1000);
  turnLeft(100);
  delay(1000);
  moveForward(220);
  delay(1000);
  stopCar();
  delay(1000);
  moveBackward(220);
  delay(1000);
}
