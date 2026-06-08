#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire1);

sensors_event_t orientationData, angVelocityData, linearAccelData, magnetometerData, accelerometerData, gravityData;
imu::Quaternion quat;
int8_t boardTemp;

void setup(void)
{
  Serial.begin(115200);

  Wire1.begin(33, 32);

  /* Initialise the sensor */
  if (!bno.begin())
  {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while (1);
  }

  delay(1000);
}

void loop(void)
{

 update_bno_data();
 print_data();
 delay(50);

}

void update_bno_data(){
    // Get sensor data
  bno.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);
  bno.getEvent(&angVelocityData, Adafruit_BNO055::VECTOR_GYROSCOPE);
  bno.getEvent(&linearAccelData, Adafruit_BNO055::VECTOR_LINEARACCEL);
  bno.getEvent(&magnetometerData, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno.getEvent(&accelerometerData, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno.getEvent(&gravityData, Adafruit_BNO055::VECTOR_GRAVITY);
  quat = bno.getQuat();
  boardTemp = bno.getTemp();


}

void print_data_with_labels(){
    // Print accelerometer data
    Serial.print(" Accl: ");
    Serial.print(accelerometerData.acceleration.x,  2);
    Serial.print(" ");
    Serial.print(accelerometerData.acceleration.y,  2);
    Serial.print(" ");
    Serial.print(accelerometerData.acceleration.z,  2);

    // Print linear acceleration data
    Serial.print(" Linear: ");
    Serial.print(linearAccelData.acceleration.x,  2);
    Serial.print(" ");
    Serial.print(linearAccelData.acceleration.y,  2);
    Serial.print(" ");
    Serial.print(linearAccelData.acceleration.z,  2);

    // Print gravity data
    Serial.print(" Gravity: ");
    Serial.print(gravityData.acceleration.x,  2);
    Serial.print(" ");
    Serial.print(gravityData.acceleration.y,  2);
    Serial.print(" ");
    Serial.print(gravityData.acceleration.z,  2);

        // Print angular velocity (gyro) data
    Serial.print(" Gyro: ");
    Serial.print(angVelocityData.gyro.x,  2);
    Serial.print(" ");
    Serial.print(angVelocityData.gyro.y,  2);
    Serial.print(" ");
    Serial.print(angVelocityData.gyro.z,  2);

      // Print orientation data
    Serial.print(" Orient: ");
    Serial.print(orientationData.orientation.x,  2);
    Serial.print(" ");
    Serial.print(orientationData.orientation.y,  2);
    Serial.print(" ");
    Serial.print(orientationData.orientation.z,  2);

    // Print magnetometer data
    Serial.print(" Mag: ");
    Serial.print(magnetometerData.magnetic.x,  2);
    Serial.print(" ");
    Serial.print(magnetometerData.magnetic.y,  2);
    Serial.print(" ");
    Serial.print(magnetometerData.magnetic.z,  2);

    // Get quaternion data
    Serial.print(" qW:");
    Serial.print(quat.w(),  2);
    Serial.print(" qX:");
    Serial.print(quat.x(),  2);
    Serial.print(" qY:");
    Serial.print(quat.y(),  2);
    Serial.print(" qZ:");
    Serial.print(quat.z(),  2);

    // Print temperature
    Serial.print(" Temperature:");
    Serial.print(boardTemp);


}

void print_data(){
    // Print accelerometer data
    Serial.print(" ");
    Serial.print(accelerometerData.acceleration.x,  2);
    Serial.print(" ");
    Serial.print(accelerometerData.acceleration.y,  2);
    Serial.print(" ");
    Serial.print(accelerometerData.acceleration.z,  2);

    // Print linear acceleration data
    Serial.print(" ");
    Serial.print(linearAccelData.acceleration.x,  2);
    Serial.print(" ");
    Serial.print(linearAccelData.acceleration.y,  2);
    Serial.print(" ");
    Serial.print(linearAccelData.acceleration.z,  2);

    // Print gravity data
    Serial.print(" ");
    Serial.print(gravityData.acceleration.x,  2);
    Serial.print(" ");
    Serial.print(gravityData.acceleration.y,  2);
    Serial.print(" ");
    Serial.print(gravityData.acceleration.z,  2);

        // Print angular velocity (gyro) data
    Serial.print(" ");
    Serial.print(angVelocityData.gyro.x,  2);
    Serial.print(" ");
    Serial.print(angVelocityData.gyro.y,  2);
    Serial.print(" ");
    Serial.print(angVelocityData.gyro.z,  2);

      // Print orientation data
    Serial.print(" ");
    Serial.print(orientationData.orientation.x,  2);
    Serial.print(" ");
    Serial.print(orientationData.orientation.y,  2);
    Serial.print(" ");
    Serial.print(orientationData.orientation.z,  2);

    // Print magnetometer data
    Serial.print(" ");
    Serial.print(magnetometerData.magnetic.x,  2);
    Serial.print(" ");
    Serial.print(magnetometerData.magnetic.y,  2);
    Serial.print(" ");
    Serial.print(magnetometerData.magnetic.z,  2);

    // Get quaternion data
    Serial.print(" ");
    Serial.print(quat.w(),  2);
    Serial.print(" ");
    Serial.print(quat.x(),  2);
    Serial.print(" ");
    Serial.print(quat.y(),  2);
    Serial.print(" ");
    Serial.print(quat.z(),  2);

    // Print temperature
    Serial.print(" ");
    Serial.println(boardTemp);

}

void print_callibration(){
  // Print calibration status
  uint8_t system, gyro, accel, mag;
  bno.getCalibration(&system, &gyro, &accel, &mag);
  Serial.print("Calibration: Sys=");
  Serial.print(system);
  Serial.print(" Gyro=");
  Serial.print(gyro);
  Serial.print(" Accel=");
  Serial.print(accel);
  Serial.print(" Mag=");
  Serial.println(mag);
}