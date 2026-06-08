#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <ADXL345_WE.h>
#include <MPU6500_WE.h>
#include <AS5600.h>

#define interval 100
#define csv_start Serial.print(
#define csv ); Serial.print(",");Serial.print(
#define csv_end );Serial.println("");
#define bno_data accelerometerData.acceleration.x,2 csv accelerometerData.acceleration.y,2 csv accelerometerData.acceleration.z,2 csv \
                 linearAccelData.acceleration.x,2 csv linearAccelData.acceleration.y,2 csv linearAccelData.acceleration.z,2 csv\
                 gravityData.acceleration.x,2 csv gravityData.acceleration.y,2 csv gravityData.acceleration.z,2 csv \
                 angVelocityData.gyro.x,2 csv angVelocityData.gyro.y,2  csv angVelocityData.gyro.z,2 csv \
                 orientationData.orientation.x,2 csv orientationData.orientation.y,2 csv orientationData.orientation.z,2 csv \
                 magnetometerData.magnetic.x,2 csv magnetometerData.magnetic.y,2 csv magnetometerData.magnetic.z,2 csv \
                 quat.w(),2 csv quat.x(),2 csv quat.y(),2 csv quat.z(),2 csv \
                 boardTemp
#define steering_data steering_angle
#define mpu_fa_data mpu_fa_gvalue.x,2 csv mpu_fa_gvalue.y,2 csv mpu_fa_gvalue.y,2 csv \
                    mpu_fa_gyr.x,2 csv mpu_fa_gyr.y,2 csv mpu_fa_gyr.z,2 csv \
                    mpu_fa_temp
#define mpu_ra_data mpu_ra_gvalue.x,2 csv mpu_ra_gvalue.y,2 csv mpu_ra_gvalue.y,2 csv \
                    mpu_ra_gyr.x,2 csv mpu_ra_gyr.y,2 csv mpu_ra_gyr.z,2 csv \
                    mpu_ra_temp
#define adxl_fl_data adxl_fl_g.x,2 csv adxl_fl_g.y,2 csv adxl_fl_g.z,2
#define adxl_fr_data adxl_fr_g.x,2 csv adxl_fr_g.y,2 csv adxl_fr_g.z,2
#define adxl_rl_data adxl_rl_g.x,2 csv adxl_rl_g.y,2 csv adxl_rl_g.z,2
#define adxl_rr_data adxl_rr_g.x,2 csv adxl_rr_g.y,2 csv adxl_rr_g.z,2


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
float mpu_fa_temp, mpu_ra_temp;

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

void setup() {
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


  delay(4000);
}

void loop() {
  update_bno_data();
  update_mpu_data(mpu_front_axle, mpu_fa_gvalue, mpu_fa_gyr, mpu_fa_temp);
  update_mpu_data(mpu_rear_axle, mpu_ra_gvalue, mpu_ra_gyr, mpu_ra_temp);
  update_adxl_data(adxl_front_left, adxl_fl_g);
  update_adxl_data(adxl_front_right, adxl_fr_g);
  update_adxl_data(adxl_rear_left, adxl_rl_g);
  update_adxl_data(adxl_rear_right, adxl_rr_g);
  update_as5600_data();
  print_i2c_sensor_data();

}

void print_i2c_sensor_data(){
  csv_start bno_data csv steering_data csv mpu_fa_data csv mpu_ra_data csv adxl_fl_data csv adxl_fr_data csv  \
  adxl_rl_data csv adxl_rr_data csv_end 
}

// BNO055 sensor functions
void init_bno() {
  if (!bno.begin()) {
    Serial.println("Failed to initialize BNO055");
    // while (1)      ;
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
  print_i2c_sensor_data();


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






