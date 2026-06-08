#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <ADXL345_WE.h>
#include <MPU6500_WE.h>
#include <AS5600.h>
// BNO055 setup
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire1);
sensors_event_t orientationData, angVelocityData, linearAccelData, magnetometerData, accelerometerData, gravityData;
imu::Quaternion quat;
int8_t boardTemp;

// ADXL345 setup
#define ADXL345_I2CADDR_53 0x53
#define ADXL345_I2CADDR_1D 0x1D
ADXL345_WE myAcc1 = ADXL345_WE(ADXL345_I2CADDR_53); // Sensor 1 on Wire
ADXL345_WE myAcc2 = ADXL345_WE(ADXL345_I2CADDR_1D);  // Sensor 2 on Wire
ADXL345_WE myAcc3 = ADXL345_WE(&Wire1, ADXL345_I2CADDR_53); // Sensor 3 on Wire1
ADXL345_WE myAcc4 = ADXL345_WE(&Wire1, ADXL345_I2CADDR_1D);  // Sensor 4 on Wire1
abcFloat g1, g2, g3, g4;

// MPU6500 setup
#define MPU6500_ADDR_1 0x68
MPU6500_WE myMPU6500_1 = MPU6500_WE(MPU6500_ADDR_1);  // First MPU6500 on Wire
MPU6500_WE myMPU6500_2 = MPU6500_WE(&Wire1,MPU6500_ADDR_1);  // Second MPU6500 on Wire1
xyzFloat gValue_1, gValue_2;
xyzFloat gyr_1, gyr_2;
float temp_1, temp_2;

// AS5600 setup
AS5600 as5600;

void setup(void)
{
  Serial.begin(115200);
  Wire.begin();
  Wire1.begin(33, 32);

  // BNO055 initialization
  if (!bno.begin()) {
    Serial.println("Failed to initialize BNO055");
    while (1);
  }

  // ADXL345 sensor initialization
  init_adxl345_sensors();

  // MPU6500 sensor initialization
  init_mpu6500_sensors();

  // AS5600 sensor initialization
  as5600.begin(4);
  as5600.setDirection(AS5600_CLOCK_WISE);
  
  delay(1000);
}

void loop(void)
{
  // Update and print data from BNO055
  update_bno_data();
  print_bno_data();

  // Update data from ADXL345 sensors
  update_adxl345_data();
  print_adxl345_data();

  // Update data from MPU6500 sensors
  update_mpu6500_data();
  print_mpu6500_data();

  // Read and print AS5600 angle data
  Serial.print(millis());
  Serial.print("\t");
  Serial.print(as5600.readAngle());
  Serial.print("\t");
  Serial.println(as5600.rawAngle() * AS5600_RAW_TO_DEGREES);

  delay(50); // Delay for readability
}

// BNO055 sensor functions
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
  Serial.print("Accel: ");
  Serial.print(accelerometerData.acceleration.x, 2);
  Serial.print(" ");
  Serial.print(accelerometerData.acceleration.y, 2);
  Serial.print(" ");
  Serial.print(accelerometerData.acceleration.z, 2);

  Serial.print(" Gyro: ");
  Serial.print(angVelocityData.gyro.x, 2);
  Serial.print(" ");
  Serial.print(angVelocityData.gyro.y, 2);
  Serial.print(" ");
  Serial.print(angVelocityData.gyro.z, 2);

  Serial.print(" Temp: ");
  Serial.println(boardTemp);
}

// ADXL345 sensor functions
void init_adxl345_sensors() {
  if (!myAcc1.init()) Serial.println("Sensor 1 not connected!");
  if (!myAcc2.init()) Serial.println("Sensor 2 not connected!");
  if (!myAcc3.init()) Serial.println("Sensor 3 not connected!");
  if (!myAcc4.init()) Serial.println("Sensor 4 not connected!");

  setup_sensor(myAcc1);
  setup_sensor(myAcc2);
  setup_sensor(myAcc3);
  setup_sensor(myAcc4);
}

void setup_sensor(ADXL345_WE &acc) {
  acc.setDataRate(ADXL345_DATA_RATE_50);
  acc.setRange(ADXL345_RANGE_4G);
}

void update_adxl345_data() {
  g1 = myAcc1.getGValues();
  g2 = myAcc2.getGValues();
  g3 = myAcc3.getGValues();
  g4 = myAcc4.getGValues();
}

void print_adxl345_data() {
  print_accel_data("Sensor 1", g1);
  print_accel_data("Sensor 2", g2);
  print_accel_data("Sensor 3", g3);
  print_accel_data("Sensor 4", g4);
}

void print_accel_data(String label, abcFloat &g) {
  Serial.print(label);
  Serial.print(" - Accel-x: ");
  Serial.print(g.x * 9.80665);
  Serial.print(" | Accel-y: ");
  Serial.print(g.y * 9.80665);
  Serial.print(" | Accel-z: ");
  Serial.println(g.z * 9.80665);
}

// MPU6500 sensor functions
void init_mpu6500_sensors() {
  if (!myMPU6500_1.init()) {
    Serial.println("MPU6500_1 does not respond");
  } else {
    Serial.println("MPU6500_1 is connected");
  }

  if (!myMPU6500_2.init()) {
    Serial.println("MPU6500_2 does not respond");
  } else {
    Serial.println("MPU6500_2 is connected");
  }

  calibrate_mpu6500(myMPU6500_1);
  calibrate_mpu6500(myMPU6500_2);

  configure_mpu6500(myMPU6500_1);
  configure_mpu6500(myMPU6500_2);
}

void calibrate_mpu6500(MPU6500_WE &sensor) {
  Serial.println("Position your MPU6500 flat and don't move it - calibrating...");
  delay(1000);
  sensor.autoOffsets();
  Serial.println("Done!");
}

void configure_mpu6500(MPU6500_WE &sensor) {
  sensor.disableGyrDLPF(MPU9250_BW_WO_DLPF_3600);
  sensor.setSampleRateDivider(80);
  sensor.setGyrRange(MPU6500_GYRO_RANGE_1000);
  sensor.setAccRange(MPU6500_ACC_RANGE_4G);
  sensor.enableAccDLPF(false);
}

void update_mpu6500_data() {
  gValue_1 = myMPU6500_1.getGValues();
  gyr_1 = myMPU6500_1.getGyrValues();
  temp_1 = myMPU6500_1.getTemperature();

  gValue_2 = myMPU6500_2.getGValues();
  gyr_2 = myMPU6500_2.getGyrValues();
  temp_2 = myMPU6500_2.getTemperature();
}

void print_mpu6500_data() {
  print_sensor_data("MPU6500_1", gValue_1, gyr_1, temp_1);
  print_sensor_data("MPU6500_2", gValue_2, gyr_2, temp_2);
}

void print_sensor_data(String label, xyzFloat &gValue, xyzFloat &gyr, float temp) {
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
