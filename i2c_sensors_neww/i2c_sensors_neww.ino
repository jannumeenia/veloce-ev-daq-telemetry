#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <ADXL345_WE.h>
#include <MPU6500_WE.h>
#include <AS5600.h>

#define interval 1000


// BNO055 setup
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire1);
sensors_event_t orientationData, angVelocityData, linearAccelData, magnetometerData, accelerometerData, gravityData;
imu::Quaternion quat;
int8_t boardTemp;


// MPU6500 setup
#define MPU6500_I2C_ADDR_68 0x68
#define MPU6500_I2C_ADDR_69 0x69
MPU6500_WE mpu_front_axle = MPU6500_WE(MPU6500_I2C_ADDR_68);         // First MPU6500 on Wire
MPU6500_WE mpu_rear_axle = MPU6500_WE(&Wire1, MPU6500_I2C_ADDR_68);  // Second MPU6500 on Wire1
xyzFloat mpu_fa_gvalue, mpu_ra_gvalue;
xyzFloat mpu_fa_gyr, mpu_ra_gyr;
float mpu_fa_temperature, mpu_ra_temperature;

// ADXL345 setup
#define ADXL345_I2C_ADDR_53 0x53
#define ADXL345_I2C_ADDR_1D 0x1D
ADXL345_WE adxl_front_left = ADXL345_WE(ADXL345_I2C_ADDR_53);          // Sensor 1 on Wire
ADXL345_WE adxl_front_right = ADXL345_WE(ADXL345_I2C_ADDR_1D);         // Sensor 2 on Wire
ADXL345_WE adxl_rear_left = ADXL345_WE(&Wire1, ADXL345_I2C_ADDR_53);   // Sensor 3 on Wire1
ADXL345_WE adxl_rear_right = ADXL345_WE(&Wire1, ADXL345_I2C_ADDR_1D);  // Sensor 4 on Wire1
abcFloat adxl_fl_g, adxl_fr_g, adxl_rl_g, adxl_rr_g;

// AS5600 setup
AS5600 as5600;
float steering_angle;

void setup(void) {
  Serial.begin(115200);
  Wire.begin();
  Wire1.begin(33, 32);

  init_as5600();
  init_bno();
  init_mpu(mpu_front_axle);
  init_mpu(mpu_rear_axle);
  init_adxl(adxl_front_left);
  init_adxl(adxl_front_right);
  init_adxl(adxl_rear_left);
  init_adxl(adxl_rear_right);


  delay(1000);
}

void loop(void) {
  update_bno_data();
  update_mpu_data(mpu_front_axle, mpu_fa_gvalue, mpu_fa_gyr, mpu_fa_temperature);
  update_mpu_data(mpu_rear_axle, mpu_ra_gvalue, mpu_ra_gyr, mpu_ra_temperature);
  update_adxl_data(adxl_front_left, adxl_fl_g);
  update_adxl_data(adxl_front_right, adxl_fr_g);
  update_adxl_data(adxl_rear_left, adxl_rl_g);
  update_adxl_data(adxl_rear_right, adxl_rr_g);
  update_as5600_data();


  print_bno_data();
  delay(interval);
  print_mpu_data("MPU FA", mpu_fa_gvalue, mpu_fa_gyr, mpu_fa_temperature);
  delay(interval);
  print_mpu_data("MPU RA", mpu_ra_gvalue, mpu_ra_gyr, mpu_ra_temperature);
  delay(interval);
  print_adxl_data("ADXL FL", adxl_fl_g);
  delay(interval);
  print_adxl_data("ADXL FR", adxl_fr_g);
  delay(interval);
  print_adxl_data("ADXL RL", adxl_rl_g);
  delay(interval);
  print_adxl_data("ADXL RR", adxl_rr_g);
  delay(interval);
  print_as5600_data();
  delay(interval);
}

// BNO055 sensor functions
void init_bno() {
  if (!bno.begin()) {
    Serial.println("Failed to initialize BNO055");
    // while (1) ;
  } else {
    Serial.println("BNO055 is connected");
  }
}
void update_bno_data() {
  bno.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);
  bno.getEvent(&angVelocityData, Adafruit_BNO055::VECTOR_GYROSCOPE);
  bno.getEvent(&linearAccelData, Adafruit_BNO055::VECTOR_LINEARACCEL);
  bno.getEvent(&magnetometerData, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno.getEvent(&accelerometerData, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno.getEvent(&gravityData, Adafruit_BNO055::VECTOR_GRAVITY);
  quat = bno.getQuat();
  boardTemp = bno.getTemp();
}

void print_bno_data() {
  // Print accelerometer data
  Serial.print("bno");

  Serial.print("Accl: ");
  Serial.print(accelerometerData.acceleration.x, 2);
  Serial.print(" ");
  Serial.print(accelerometerData.acceleration.y, 2);
  Serial.print(" ");
  Serial.print(accelerometerData.acceleration.z, 2);

  // Print linear acceleration data
  Serial.print(" Linear: ");
  Serial.print(linearAccelData.acceleration.x, 2);
  Serial.print(" ");
  Serial.print(linearAccelData.acceleration.y, 2);
  Serial.print(" ");
  Serial.print(linearAccelData.acceleration.z, 2);

  // Print gravity data
  Serial.print(" Gravity: ");
  Serial.print(gravityData.acceleration.x, 2);
  Serial.print(" ");
  Serial.print(gravityData.acceleration.y, 2);
  Serial.print(" ");
  Serial.print(gravityData.acceleration.z, 2);

  // Print angular velocity (gyro) data
  Serial.print(" Gyro: ");
  Serial.print(angVelocityData.gyro.x, 2);
  Serial.print(" ");
  Serial.print(angVelocityData.gyro.y, 2);
  Serial.print(" ");
  Serial.print(angVelocityData.gyro.z, 2);

  // Print orientation data
  Serial.print(" Orient: ");
  Serial.print(orientationData.orientation.x, 2);
  Serial.print(" ");
  Serial.print(orientationData.orientation.y, 2);
  Serial.print(" ");
  Serial.print(orientationData.orientation.z, 2);

  // Print magnetometer data
  Serial.print(" Mag: ");
  Serial.print(magnetometerData.magnetic.x, 2);
  Serial.print(" ");
  Serial.print(magnetometerData.magnetic.y, 2);
  Serial.print(" ");
  Serial.print(magnetometerData.magnetic.z, 2);

  // Get quaternion data
  Serial.print(" qW:");
  Serial.print(quat.w(), 2);
  Serial.print(" qX:");
  Serial.print(quat.x(), 2);
  Serial.print(" qY:");
  Serial.print(quat.y(), 2);
  Serial.print(" qZ:");
  Serial.print(quat.z(), 2);

  // Print temperature
  Serial.print(" Temperature:");
  Serial.println(boardTemp);
}

// ADXL345 sensor functions
void init_adxl(ADXL345_WE &sensor) {
  if (!sensor.init()) {
    Serial.println("ADXL345 not connected!");
    // while (1) ;
  } else {
    Serial.println("ADXL345 is connected");
  }

  //configuration
  sensor.setDataRate(ADXL345_DATA_RATE_50);
  sensor.setRange(ADXL345_RANGE_4G);
}

void update_adxl_data(ADXL345_WE &sensor, abcFloat &g) {
  g = sensor.getGValues();
}



void print_adxl_data(String label, abcFloat &g) {
  Serial.print(label);
  Serial.print(" - Accel-x: ");
  Serial.print(g.x * 9.80665);
  Serial.print(" | Accel-y: ");
  Serial.print(g.y * 9.80665);
  Serial.print(" | Accel-z: ");
  Serial.println(g.z * 9.80665);
}

// MPU6500 sensor functions
void init_mpu(MPU6500_WE &sensor) {
  if (!sensor.init()) {
    Serial.println("MPU6500 does not respond");
    // while (1);
  } else {
    Serial.println("MPU6500 is connected");
  }
  // configuration
  sensor.disableGyrDLPF(MPU9250_BW_WO_DLPF_3600);
  sensor.setSampleRateDivider(80);
  sensor.setGyrRange(MPU6500_GYRO_RANGE_1000);
  sensor.setAccRange(MPU6500_ACC_RANGE_4G);
  sensor.enableAccDLPF(false);
}

void update_mpu_data(MPU6500_WE &sensor, xyzFloat &gValue, xyzFloat &gyr, float &temp) {
  gValue = sensor.getGValues();
  gyr = sensor.getGyrValues();
  temp = sensor.getTemperature();
}

void print_mpu_data(String label, xyzFloat &gValue, xyzFloat &gyr, float &temp) {
  Serial.print(label);
  Serial.print(" Accel (x,y,z): ");
  Serial.print(gValue.x * 9.80665);
  Serial.print(" ");
  Serial.print(gValue.y * 9.80665);
  Serial.print(" ");
  Serial.print(gValue.z * 9.80665);
  Serial.print(" Gyro (x,y,z): ");
  Serial.print(gyr.x);
  Serial.print(" ");
  Serial.print(gyr.y);
  Serial.print(" ");
  Serial.print(gyr.z);
  Serial.print(" Temp: ");
  Serial.print(temp);
  Serial.println(" C");
}


// AS5600 sensor functions
void init_as5600() {
  if (as5600.begin()) {
     Serial.println("AS5600 is connected");
  } else {
    Serial.println("AS5600 is not connected");
    // while (1);
  }
}

void update_as5600_data() {
  steering_angle = as5600.rawAngle() * AS5600_RAW_TO_DEGREES;
}

void print_as5600_data() {
  Serial.print(" Steering Angle : ");
  Serial.println(steering_angle);
}