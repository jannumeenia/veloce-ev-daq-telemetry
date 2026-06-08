#include <mcp_can.h>
#include <SPI.h>

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <ADXL345_WE.h>
#include <MPU6500_WE.h>
#include <AS5600.h>

#include <Arduino.h>

#include "FS.h"
#include "SD.h"

#define CS_PIN 4  


#define csv_start Serial.print(
#define csv ); \
  Serial.print(",");Serial.print(
#define csv_end ); \
  Serial.println("");


#define UART2_TX_PIN 17 //  TX pin for UART2
#define UART2_RX_PIN 16 //  RX pin for UART2

String wheelspeed_data = "null";


float rl_pot=0,rr_pot=0;

#define rl_pot_pin 34
#define rr_pot_pin 35


#define i2c_label_data_interval 100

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



#define bms_rxid_4 0x004
#define bms_rxid_5 0x005
#define bms_rxid_6 0x006

#define tempthresold 100.0


#define motor_data motor_rpm csv motor_temp,1
#define pack_data pack_hv, 1 csv pack_temp csv pack_current_adc1 csv pack_current_adc2 csv pack_high_cell, 3 csv pack_low_cell, 3 csv pack_high_cell_id csv pack_low_cell_id csv pack_fault csv pack_lv_supply, 1


int current_time=0 , previous_time=0;

int rpmthresold;

int motor_rpm = 0, pack_high_cell_id = 0, pack_low_cell_id = 0, pack_fault = 0;
float motor_temp = 0, pack_hv, pack_temp = 0, pack_current_adc1 = 0, pack_current_adc2 = 0, pack_high_cell = 0, pack_low_cell = 0, pack_lv_supply = 0;


long unsigned int rxid;
unsigned char len = 0;
unsigned char rxBuf[8];

MCP_CAN CAN0(5);

void setup() {
  Serial.begin(115200);                 

  Serial2.begin(115200, SERIAL_8N1, UART2_RX_PIN, UART2_TX_PIN);  // UART2 baud rate, data format, RX/TX pins
  Serial.println("UART2 initialized!");
//  pinMode(CS_PIN,OUTPUT);
//  digitalWrite(CS_PIN,HIGH);
  Wire.begin();
  Wire1.begin(33, 32);

  if (!SD.begin(CS_PIN)) {
    Serial.println("Card Mount Failed");
    return;
  }

  File file = SD.open("/logs.csv", FILE_APPEND);
  if (file) {
    file.println("new_log");  // Write header if the file is newly created
    file.close();
  } else {
    Serial.println("Failed to create CSV file");
  }

  CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ);
  CAN0.setMode(MCP_NORMAL);

  delay(500);

  init_as5600();
  init_bno();
  init_mpu(mpu_front_axle);
  init_mpu(mpu_rear_axle);
  init_adxl(adxl_front_left);
  init_adxl(adxl_front_right);
  init_adxl(adxl_rear_left);
  init_adxl(adxl_rear_right);



  delay(10);
  demand_motor_rpm_max();
  demand_motor_temp();
  demand_motor_rpm();
  delay(2000);
}

void loop() {
  current_time = millis();
   if(current_time-previous_time > 20){
  //  print_motor_and_pack_data_csv();
  //  print_i2c_data_csv();
  // print_motor_data_csv();
  // Serial.print("Timeinterval");
  //  Serial.println(current_time-previous_time );
  // print_all_data_csv();
  // print_wheelspeed_data_csv();
  log_on_sd_card();
   previous_time = current_time;
   }
  // Serial.print(new_pack_hv());
  // Serial.println("  ");
  // Serial.println(new_motor_rpm());
   update_can_data();
   update_i2c_data();
   update_rear_pots_data();
   update_wheelspeed_data();

  // new_pack_current_adc1();
//  motor_rpm = motor_rpm +1;
  // delay(30);
}

void log_on_sd_card(){
   File file = SD.open("/logs.csv", FILE_APPEND);
  if (file) {
    file.printf("%u,", millis());
    file.printf("%u,", motor_rpm);
file.printf("%.2f,", motor_temp);
file.printf("%.2f,", pack_hv);
file.printf("%.2f,", pack_temp);
file.printf("%.2f,", pack_current_adc1);
file.printf("%.2f,", pack_current_adc2);
file.printf("%.2f,", pack_high_cell);
file.printf("%.2f,", pack_low_cell);
file.printf("%.2f,", pack_high_cell_id);
file.printf("%.2f,", pack_low_cell_id);
file.printf("%.2f,", pack_fault);
file.printf("%.2f,", pack_lv_supply);

file.printf("%.2f,", accelerometerData.acceleration.x);
file.printf("%.2f,", accelerometerData.acceleration.y);
file.printf("%.2f,", accelerometerData.acceleration.z);
file.printf("%.2f,", linearAccelData.acceleration.x);
file.printf("%.2f,", linearAccelData.acceleration.y);
file.printf("%.2f,", linearAccelData.acceleration.z);
file.printf("%.2f,", gravityData.acceleration.x);
file.printf("%.2f,", gravityData.acceleration.y);
file.printf("%.2f,", gravityData.acceleration.z);
file.printf("%.2f,", angVelocityData.gyro.x);
file.printf("%.2f,", angVelocityData.gyro.y);
file.printf("%.2f,", angVelocityData.gyro.z);
file.printf("%.2f,", orientationData.orientation.x);
file.printf("%.2f,", orientationData.orientation.y);
file.printf("%.2f,", orientationData.orientation.z);
file.printf("%.2f,", magnetometerData.magnetic.x);
file.printf("%.2f,", magnetometerData.magnetic.y);
file.printf("%.2f,", magnetometerData.magnetic.z);
file.printf("%.2f,", quat.w());
file.printf("%.2f,", quat.x());
file.printf("%.2f,", quat.y());
file.printf("%.2f,", quat.z());
file.printf("%.2f,", boardTemp);

file.printf("%.2f,", steering_angle);
file.printf("%.2f,", mpu_fa_gvalue.x);
file.printf("%.2f,", mpu_fa_gvalue.y);
file.printf("%.2f,", mpu_fa_gvalue.z); // Corrected the duplicate variable name
file.printf("%.2f,", mpu_fa_gyr.x);
file.printf("%.2f,", mpu_fa_gyr.y);
file.printf("%.2f,", mpu_fa_gyr.z);
file.printf("%.2f,", mpu_fa_temp);
file.printf("%.2f,", mpu_ra_gvalue.x);
file.printf("%.2f,", mpu_ra_gvalue.y);
file.printf("%.2f,", mpu_ra_gvalue.z); // Corrected the duplicate variable name
file.printf("%.2f,", mpu_ra_gyr.x);
file.printf("%.2f,", mpu_ra_gyr.y);
file.printf("%.2f,", mpu_ra_gyr.z);
file.printf("%.2f,", mpu_ra_temp);
file.printf("%.2f,", adxl_fl_g.x);
file.printf("%.2f,", adxl_fl_g.y);
file.printf("%.2f,", adxl_fl_g.z);
file.printf("%.2f,", adxl_fr_g.x);
file.printf("%.2f,", adxl_fr_g.y);
file.printf("%.2f,", adxl_fr_g.z);
file.printf("%.2f,", adxl_rl_g.x);
file.printf("%.2f,", adxl_rl_g.y);
file.printf("%.2f,", adxl_rl_g.z);
file.printf("%.2f,", adxl_rr_g.x);
file.printf("%.2f,", adxl_rr_g.y);
file.printf("%.2f,", adxl_rr_g.z);
file.printf("%.2f,", rl_pot);
file.printf("%.2f\n", rr_pot);
// file.printf("%s\n", wheelspeed_data);




    file.close();
    // Serial.println("Data logged.");
  } else {
    // Serial.println("Failed to open file for logging.");
  }
}

void print_all_data_csv(){
  csv_start motor_data csv pack_data csv bno_data csv steering_data csv mpu_fa_data csv mpu_ra_data csv adxl_fl_data csv adxl_fr_data csv  \
  adxl_rl_data csv adxl_rr_data csv rl_pot csv rr_pot  csv_end
}

void print_wheelspeed_data_csv(){
  csv_start wheelspeed_data csv_end
}

void print_rear_pots_data_csv(){
  csv_start rl_pot csv rr_pot csv_end
}

void print_i2c_data_csv(){
  csv_start bno_data csv steering_data csv mpu_fa_data csv mpu_ra_data csv adxl_fl_data csv adxl_fr_data csv  \
  adxl_rl_data csv adxl_rr_data csv_end 
}

void print_motor_and_pack_data_csv() {
  csv_start motor_data csv pack_data csv_end
}

void print_motor_data_csv() {
  new_motor_rpm_max();
  csv_start motor_data csv_end
}

void print_pack_data_csv() {
  csv_start pack_data csv_end
}

void update_wheelspeed_data() {
  while (Serial2.available()) {
    // Read the line from the serial until a newline character is encountered
    wheelspeed_data = Serial2.readStringUntil('\n');  // Correct function usage
    
    // Print the received string to UART0 (serial monitor)
    // Serial.println(wheelspeed_data);
    
    // Optionally, handle further processing after receiving the line.
  }
}

void update_rear_pots_data(){
  rl_pot = (analogRead(rl_pot_pin)/4096.0 ) * 50.0;
  rr_pot = (analogRead(rr_pot_pin)/4096.0) * 50.0;
}


void update_can_data() {
  new_motor_rpm();
  new_motor_temp();
  new_pack_hv();
  new_pack_temp();
  new_pack_current_adc1();
  new_pack_current_adc2();
  new_pack_high_cell();
  new_pack_low_cell();
  new_pack_high_cell_id();
  new_pack_low_cell_id();
  new_pack_fault();
  new_pack_lv_supply();
}

void update_i2c_data(){
   update_bno_data();
  update_mpu_data(mpu_front_axle, mpu_fa_gvalue, mpu_fa_gyr, mpu_fa_temp);
  update_mpu_data(mpu_rear_axle, mpu_ra_gvalue, mpu_ra_gyr, mpu_ra_temp);
  update_adxl_data(adxl_front_left, adxl_fl_g);
  update_adxl_data(adxl_front_right, adxl_fr_g);
  update_adxl_data(adxl_rear_left, adxl_rl_g);
  update_adxl_data(adxl_rear_right, adxl_rr_g);
  update_as5600_data(); 
}


void print_rear_pots_data_with_labels(){
  Serial.print("RL pot : ");
  Serial.print(rl_pot);
  Serial.print("  RR pot : ");
  Serial.println(rr_pot);
}


void print_i2c_data_with_labels(){
    print_bno_data();
  delay(i2c_label_data_interval);
  print_mpu_data("MPU FA", mpu_fa_gvalue, mpu_fa_gyr, mpu_fa_temp);
  delay(i2c_label_data_interval);
  print_mpu_data("MPU RA", mpu_ra_gvalue, mpu_ra_gyr, mpu_ra_temp);
  delay(i2c_label_data_interval);
  print_adxl_data("ADXL FL", adxl_fl_g);
  delay(i2c_label_data_interval);
  print_adxl_data("ADXL FR", adxl_fr_g);
  delay(i2c_label_data_interval);
  print_adxl_data("ADXL RL", adxl_rl_g);
  delay(i2c_label_data_interval);
  print_adxl_data("ADXL RR", adxl_rr_g);
  delay(i2c_label_data_interval);
  print_as5600_data();
  delay(i2c_label_data_interval);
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



//bms
float new_pack_hv() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_4) {
    uint16_t x = ((uint16_t)rxBuf[0] << 8) | (uint16_t)rxBuf[1];
    pack_hv = (float)x / 10;
    return pack_hv;
  } else {
    return pack_hv;
  }
}


float new_pack_temp() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_4) {
    uint16_t x = ((uint16_t)rxBuf[2] << 8) | (uint16_t)rxBuf[3];
    pack_temp = (float)x;
    return pack_temp;
  } else {
    return pack_temp;
  }
}

float new_pack_current_adc1() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_4) {
    uint16_t x = ((uint16_t)rxBuf[4] << 8) | (uint16_t)rxBuf[5];
    // Serial.print(x);
    // Serial.print("   ");
    pack_current_adc1 = (((((float)x / 4096) * 5) - 2.5) * 1000) / 26.7;
    // Serial.println(pack_current_adc1);
    return pack_current_adc1;
  } else {
    return pack_current_adc1;
  }
}

float new_pack_current_adc2() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_4) {
    uint16_t x = ((uint16_t)rxBuf[6] << 8) | (uint16_t)rxBuf[7];
        // Serial.print(x);
    // Serial.print("   ");
    pack_current_adc2 = (((((float)x / 4096) * 5) - 2.5) * 1000) / 4;
        // Serial.println(pack_current_adc2);

    return pack_current_adc2;
  } else {
    return pack_current_adc2;
  }
}

float new_pack_high_cell() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_5) {
    uint16_t x = ((uint16_t)rxBuf[0] << 8) | (uint16_t)rxBuf[1];
    pack_high_cell = (float)x / 10000;
    return pack_high_cell;
  } else {
    return pack_high_cell;
  }
}

float new_pack_low_cell() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_5) {
    uint16_t x = ((uint16_t)rxBuf[2] << 8) | (uint16_t)rxBuf[3];
    pack_low_cell = (float)x / 10000;
    return pack_low_cell;
  } else {
    return pack_low_cell;
  }
}

int new_pack_high_cell_id() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_5) {
    uint16_t x = (uint16_t)rxBuf[4];
    pack_high_cell_id = (int)x;
    return pack_high_cell_id;
  } else {
    return pack_high_cell_id;
  }
}

int new_pack_low_cell_id() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_5) {
    uint16_t x = (uint16_t)rxBuf[5];
    pack_low_cell_id = (int)x;
    return pack_low_cell_id;
  } else {
    return pack_low_cell_id;
  }
}

int new_pack_fault() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_6) {
    uint16_t x = (uint16_t)rxBuf[3];
    pack_fault = (int)x;
    return pack_fault;
  } else {
    return pack_fault;
  }
}

float new_pack_lv_supply() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == bms_rxid_5) {
    uint16_t x = ((uint16_t)rxBuf[6] << 8) | (uint16_t)rxBuf[7];
    pack_lv_supply = (int)x / 10;
    return pack_lv_supply;
  } else {
    return pack_lv_supply;
  }
}

// motor
void demand_motor_rpm() {
  byte data[8] = { 0x3D, 0xA8, 0x0001, 0x00, 0x00, 0x00, 0x00, 0x00 };
  byte sndStat = CAN0.sendMsgBuf(0x201, 0, 8, data);
  delay(1);
}

int new_motor_rpm() {
  new_motor_rpm_max();
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == 0x181 && rxBuf[0] == 168) {
    uint16_t x = (uint16_t)rxBuf[1] | (uint16_t)(rxBuf[2] << 8);
    // Serial.print(x);
    // Serial.print("   ");
    if (32767 <= x) {
      x = abs(65536 - x);
    }
    // Serial.println(x);
    motor_rpm = (int)((float)(abs((int)x) / 32767.0) * rpmthresold);
    return motor_rpm;
  } else {
    return motor_rpm;
  }
}

void demand_motor_rpm_max() {
  byte data[8] = { 0x3D, 0xC8, 0x0010, 0x00, 0x00, 0x00, 0x00, 0x00 };
  byte sndStat = CAN0.sendMsgBuf(0x201, 0, 8, data);
  delay(1);
}


void new_motor_rpm_max() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == 0x181 && rxBuf[0] == 200) {
    uint16_t x = (uint16_t)rxBuf[1] | (uint16_t)(rxBuf[2] << 8);
    rpmthresold = (int)x;
  }
}


void demand_motor_temp() {
  byte data[8] = { 0x3D, 0x49, 0x0010, 0x00, 0x00, 0x00, 0x00, 0x00 };
  byte sndStat = CAN0.sendMsgBuf(0x201, 0, 8, data);
  delay(1);
}

float new_motor_temp() {
  CAN0.readMsgBuf(&rxid, &len, rxBuf);
  if (rxid == 0x181 && rxBuf[0] == 73) {

    uint16_t x = (uint16_t)rxBuf[1] | (uint16_t)(rxBuf[2] << 8);
    // Serial.println(x);
    motor_temp = (((float)x - 9000) * (155.0 / 8000.0)) - 20;
    return motor_temp;

  } else {
    return motor_temp;
  }
}
