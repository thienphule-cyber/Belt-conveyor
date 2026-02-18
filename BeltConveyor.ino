// Servo motor to move the belt conveyor
#include <Servo.h>
Servo conveyorServo;
const int SERVO_PIN = 8;

// 3 color LED for announcing status
const int RED_LED = 2;
const int YELLOW_LED = 3;
const int GREEN_LED = 4;

// Buttons for controlling
const int START_BUTTON = 5;
const int STOP_BUTTON = 6;
const int EMERGENCY_BUTTON = 7;

// Proximity IR sensor
const int IR_SENSOR = 9;

// System state
bool runLatch = false; // Self-holding when starting
bool emergencyState = false;

void setup(){
 
  // Configure start button, stop button and emergency button as input
  pinMode(START_BUTTON, INPUT);
  pinMode(STOP_BUTTON, INPUT);
  pinMode(EMERGENCY_BUTTON, INPUT);
  
  // Configure 3 color LEDs as output
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  
  // Initialise serial communication at 9600 baud rate
  Serial.begin(9600);
  
  // Configure belt conveyor movement through the servo motor
  conveyorServo.attach(SERVO_PIN);
  conveyorServo.write(0);
  
  // Configure proximity IR sensor as input
  pinMode(IR_SENSOR, INPUT);
}

void loop(){
 
  // Input reading variables
  bool startPressed = digitalRead(START_BUTTON);
  bool stopPressed = digitalRead(STOP_BUTTON);
  bool emergencyPressed = digitalRead(EMERGENCY_BUTTON);
  bool sensorActivated = digitalRead(IR_SENSOR);
  
  // Safety layer: Emergency override
  if(emergencyPressed == HIGH){
   emergencyState = true;
    runLatch = false;
  }
  
  if(emergencyPressed == LOW && startPressed == HIGH){
   emergencyState = false;
  }
  
  // Control layer: Normal Start/Stop
  if(emergencyPressed == LOW){
    if(stopPressed == HIGH){
     runLatch = false;
    }
    if(startPressed == HIGH){
     runLatch = true;
    }
  }
  
  // Output Layer
  if(emergencyState == true){
   // Emergency is the most prioritized one
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(GREEN_LED, HIGH);
    conveyorServo.write(90);
  }
  else if(runLatch == false){
   // Normal stop
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    conveyorServo.write(90);
  }
  else{
   // Normal start
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    conveyorServo.write(120);

    // If there are workers:
    if(sensorActivated == HIGH){
     digitalWrite(YELLOW_LED, HIGH);
    }
    else{
     digitalWrite(YELLOW_LED, LOW);
    }
  }
}

