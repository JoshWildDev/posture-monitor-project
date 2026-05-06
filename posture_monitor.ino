// Final Project: Posture Monitor and Reminder - For this project, we created a posture monitor using a microcontroller, 
// IMU sensor, and coin motor. We continuously read in the position of the device to guage the wearer's posture. If
// their posture value dips below a set threshold, the motor will buzz reminding them to sit up straighter.
// Group Members: Josh Wild, Dayne Newman
// Group Number: 14
// Date: 4/29/2025
// Code written by: Both team members

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>


// **** VARIABLES ****
Adafruit_MPU6050 mpu;                 // MPU variable
double y_accel;                       // Variable to store the y acceleration from IMU sensor
sensors_event_t accel, gyro, temp;    // Sensor events for acceleration, gyroscope, and temperature


// **** CONSTANTS ****
const int BAUD_RATE = 115200;         // BAUD RATE for serial monitor
const double THRESHOLD = 8.8;         // Threshold for motor buzz beginning
const int WIRE_CLOCK_RATE = 100000;   // Wire clock rate

// **** PIN CONSTANTS ****
/*
  MPU 6050 SDA pin -> esp32c3 GPIO8 pin
  MPU 6050 SCL pin -> esp32c3 GPIO9 pin

  MOTOR POWER wire -> esp32c3 A0 analog pin
*/
const int GPIO_8 = 8;
const int GPIO_9 = 9;
const uint8_t MOTOR_PIN = A0;



void setup() {
  // Set up serial monitor connection
  Serial.begin(BAUD_RATE);
  Serial.println("Began serial...");
  delay(1000);

  // Begin the wires SDA - GPIO8, SCL - GPIO9
  Wire.begin(GPIO_8, GPIO_9); 
  Serial.println("Began wires GPIO8 and GPIO9...");
  
  // Set wire clock rate
  Wire.setClock(400000);
  Serial.println("Set clock rate to 100000");

  // Scan the I2C for the device
  Serial.println("Scanning I2C...");
  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found I2C device at 0x");
      Serial.println(address, HEX);
    }
  }

  // Set up A0 analog pin for output
  pinMode(A0, OUTPUT);
  delay(1000);

  // Try to begin the mpu and exit if unable to
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    exit(1);
  }
  Serial.println("MPU6050 Found!");
  delay(100);
}

void loop() {
  // Read in an IMU event
  mpu.getEvent(&accel, &gyro, &temp);

  // Store the y acceleration and print it to the serial monitor
  y_accel = accel.acceleration.y;
  Serial.print("\n\nAccel Y: ");
  Serial.print(y_accel);

  // While the y acceleration has dipped below the threshold...
  while (y_accel < THRESHOLD)
  {
    // Buzz the motor
    analogWrite(MOTOR_PIN, 255);
    delay(200);
    analogWrite(MOTOR_PIN, 0);
    delay(100);
    analogWrite(MOTOR_PIN, 255);
    delay(200);
    analogWrite(MOTOR_PIN, 0);
    delay(500);

    // Continue to get IMU events and set/print the new y acceleration
    mpu.getEvent(&accel, &gyro, &temp);
    y_accel = accel.acceleration.y;
    Serial.print("\n\nAccel Y: ");
    Serial.print(y_accel);
  } 

  // after the loop, turn the motor off
  analogWrite(MOTOR_PIN, 0); 
  // delay half a second before reading again
  delay(500);
}
