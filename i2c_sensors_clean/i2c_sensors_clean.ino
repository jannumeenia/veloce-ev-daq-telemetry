#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <ADXL345_WE.h> 
#include <MPU6500_WE.h>
#include <AS5600.h>

#define interval 500

// BNO055 setup
Adafruit_BNO055 bno055 = Adafruit_BNO055(55, 0x28, &Wire1);
sensors_event_t orientationData, angVelocityData, linearAccelData, magnetometerData, accelerometerData, gravityData;
imu::Quaternion quat;
int8_t boardTemp;

// MPU6500 setup
#define MPU6500_I2C_ADDR_68 0x68
#define MPU6500_I2C_ADDR_69 0x69
MPU6500_WE mpu_front_axle = MPU6500_WE(MPU6500_I2C_ADDR_68);  // First MPU6500 on Wire
MPU6500_WE mpu_rear_axle = MPU6500_WE(&Wire1,MPU6500_I2C_ADDR_68);  // Second MPU6500 on Wire1
xyzFloat mpu_front_axle_gvalue, mpu6500_rear_axle_gvalue;
xyzFloat mpu_front_axle_gyr, mpu6500_rear_axle_gyr;
float mpu_front_axle_temperature, mpu_rear_axle_temperature;

// ADXL345 setup
#define ADXL345_I2C_ADDR_53 0x53
#define ADXL345_I2C_ADDR_1D 0x1D
ADXL345_WE adxl_front_left = ADXL345_WE(ADXL345_I2C_ADDR_53); // Sensor 1 on Wire
ADXL345_WE adxl_front_right = ADXL345_WE(ADXL345_I2C_ADDR_1D);  // Sensor 2 on Wire
ADXL345_WE adxl_rear_left = ADXL345_WE(&Wire1, ADXL345_I2C_ADDR_53); // Sensor 3 on Wire1
ADXL345_WE adxl_rear_right = ADXL345_WE(&Wire1, ADXL345_I2C_ADDR_1D);  // Sensor 4 on Wire1
abcFloat adxl_front_left_g, adxl_front_right_g,adxl_rear_left_g, adxl_rear_right_g ;

// AS5600 setup
AS5600 as5600;
float steering_angle;

void setup(void)
{
  Serial.begin(115200);
  Wire.begin();
  Wire1.begin(33, 32);

  initialize_bno055();

  initialize_mpu6500(mpu6500_front_axle);
  initialize_mpu6500(mpu6500_rear_axle);
  
  initialize_adxl345(adxl345_front_left);
  initialize_adxl345(adxl345_front_right);
  initialize_adxl345(adxl345_rear_left);
  initialize_adxl345(adxl345_rear_right);

  initialize_as5600();

  
  delay(1000);
}

void loop(){

update_bno055_data();

update_mpu6500_front_axle_data();
update_mpu6500_rear_axle_data();

update_adxl345_front_left(adxl345_front_left,adxl345_front_left_g);
update_adxl345_front_right();
update_adxl345_rear_left();
update_adxl345_rear_right();

update_as5600();

print_bno055_data_with_labels();
Serial.println("");
delay(interval);

print_mpu6500_front_axle_data_with_labels();
Serial.println("");
delay(interval);
print_mpu6500_rear_axle_data_with_labels();
Serial.println("");
delay(interval);

print_adxl345_front_left_data_with_labels(adxl345_front_left_g);
Serial.println("");
delay(interval);
print_adxl345_front_right_data_with_labels();
Serial.println("");
delay(interval);
print_adxl345_rear_left_data_with_labels();
Serial.println("");
delay(interval);
print_adxl345_rear_right_data_with_labels();
Serial.println("");
delay(interval);

print_as5600_data_with_labels();
Serial.println("");
delay(interval);


}




void initialize_bno055(){
   // BNO055 initialization
  if (!bno055.begin()) {
    Serial.println("Failed to initialize BNO055");
    while (1);
  }
    else{
    Serial.println("BNO055 is connected");
  }
}

void initialize_mpu6500(MPU6500_WE mpu6500){
    if(!mpu6500.init()){
    Serial.println("MPU6500 does not respond");
    while(1);
  }
  else{
    Serial.println("MPU6500 is connected");
  }
  mpu6500.disableGyrDLPF(MPU9250_BW_WO_DLPF_3600);
  mpu6500.setSampleRateDivider(80);
  mpu6500.setGyrRange(MPU6500_GYRO_RANGE_1000);
  mpu6500.setAccRange(MPU6500_ACC_RANGE_4G);
  mpu6500.enableAccDLPF(false);
  }

void initialize_adxl345(ADXL345_WE adxl345){
  if(!adxl345.init()){
    Serial.println("ADXL345 not connected!");
    while (1);
  }
    else{
    Serial.println("ADXL345 is connected");
  }
  adxl345.setDataRate(ADXL345_DATA_RATE_50);
  adxl345.setRange(ADXL345_RANGE_4G);

}

void initialize_as5600(){
    as5600.begin();  

}

void update_bno055_data(){
    // Get sensor data
  bno055.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);
  bno055.getEvent(&angVelocityData, Adafruit_BNO055::VECTOR_GYROSCOPE);
  bno055.getEvent(&linearAccelData, Adafruit_BNO055::VECTOR_LINEARACCEL);
  bno055.getEvent(&magnetometerData, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno055.getEvent(&accelerometerData, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno055.getEvent(&gravityData, Adafruit_BNO055::VECTOR_GRAVITY);
  quat = bno055.getQuat();
  boardTemp = bno055.getTemp();

}


void print_bno055_data_with_labels(){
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


void update_mpu6500_front_axle_data(){
mpu6500_front_axle_gvalue = mpu6500_front_axle.getGValues();
mpu6500_front_axle_gyr = mpu6500_front_axle.getGyrValues();
mpu6500_front_axle_temperature = mpu6500_front_axle.getTemperature();

}

void update_mpu6500_rear_axle_data(){
mpu6500_rear_axle_gvalue = mpu6500_rear_axle.getGValues();
mpu6500_rear_axle_gyr = mpu6500_rear_axle.getGyrValues();
mpu6500_rear_axle_temperature = mpu6500_rear_axle.getTemperature();

}

void print_mpu6500_rear_axle_data_with_labels(){
    // Acceleration values
  Serial.print("Acceleration in g ");
  Serial.print(mpu6500_rear_axle_gvalue.x * 9.80665);
  Serial.print("   ");
  Serial.print(mpu6500_rear_axle_gvalue.y* 9.80665);
  Serial.print("   ");
  Serial.print(mpu6500_rear_axle_gvalue.z* 9.80665);

  // Gyroscope data
  Serial.print("  Gyroscope data in degrees/s: ");
  Serial.print(mpu6500_rear_axle_gyr.x);
  Serial.print("   ");
  Serial.print(mpu6500_rear_axle_gyr.y);
  Serial.print("   ");
  Serial.print(mpu6500_rear_axle_gyr.z);
  

  // Temperature
  Serial.print("  Temperature in °C: ");
  Serial.print(mpu6500_rear_axle_temperature);

}


void print_mpu6500_front_axle_data_with_labels(){
    // Acceleration values
  Serial.print("Acceleration in g ");
  Serial.print(mpu6500_front_axle_gvalue.x * 9.80665);
  Serial.print("   ");
  Serial.print(mpu6500_front_axle_gvalue.y* 9.80665);
  Serial.print("   ");
  Serial.print(mpu6500_front_axle_gvalue.z* 9.80665);

  // Gyroscope data
  Serial.print("  Gyroscope data in degrees/s: ");
  Serial.print(mpu6500_front_axle_gyr.x);
  Serial.print("   ");
  Serial.print(mpu6500_front_axle_gyr.y);
  Serial.print("   ");
  Serial.print(mpu6500_front_axle_gyr.z);
  

  // Temperature
  Serial.print("  Temperature in °C: ");
  Serial.print(mpu6500_front_axle_temperature);

}

void update_adxl345_front_left(ADXL345_WE &adxl345,abcFloat &g){
  g = adxl345.getGValues();
}
void update_adxl345_front_right(){

    adxl345_front_right_g = adxl345_front_right.getGValues();
}
void update_adxl345_rear_left(){

    adxl345_rear_left_g = adxl345_rear_left.getGValues();
}

void update_adxl345_rear_right(){

    adxl345_rear_right_g = adxl345_rear_right.getGValues();

}

void print_adxl345_front_left_data_with_labels(abcFloat &adxl345_front_left_g){
  Serial.print(" x:");
  Serial.print(adxl345_front_left_g.x * 9.80665);
  Serial.print(" y:");
  Serial.print(adxl345_front_left_g.y * 9.80665);
  Serial.print(" z:");
  Serial.print(adxl345_front_left_g.z * 9.80665);
}

void print_adxl345_front_right_data_with_labels(){
  Serial.print(" x:");
  Serial.print(adxl345_front_right_g.x * 9.80665);
  Serial.print(" y:");
  Serial.print(adxl345_front_right_g.y * 9.80665);
  Serial.print(" z:");
  Serial.print(adxl345_front_right_g.z * 9.80665);
}

void print_adxl345_rear_left_data_with_labels(){
  Serial.print(" x:");
  Serial.print(adxl345_rear_left_g.x * 9.80665);
  Serial.print(" y:");
  Serial.print(adxl345_rear_left_g.y * 9.80665);
  Serial.print(" z:");
  Serial.print(adxl345_rear_left_g.z * 9.80665);
}


void print_adxl345_rear_right_data_with_labels(){
  Serial.print(" x:");
  Serial.print(adxl345_rear_right_g.x * 9.80665);
  Serial.print(" y:");
  Serial.print(adxl345_rear_right_g.y * 9.80665);
  Serial.print(" z:");
  Serial.print(adxl345_rear_right_g.z * 9.80665);
}

void update_as5600(){
steering_angle = as5600.rawAngle() * AS5600_RAW_TO_DEGREES;
}


void print_as5600_data_with_labels(){
  Serial.print(steering_angle);
}
