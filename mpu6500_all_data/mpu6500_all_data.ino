#include <Wire.h>
#include <MPU6500_WE.h> // Note: You'll need to use a different library specific to MPU6500

#define MPU6500_ADDR 0x68
MPU6500_WE myMPU6500 = MPU6500_WE(MPU6500_ADDR);

  xyzFloat gValue;
  xyzFloat gyr;
  float temp;




void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  if(!myMPU6500.init()){
    Serial.println("MPU6500 does not respond");
  }
  else{
    Serial.println("MPU6500 is connected");
  }
  
  Serial.println("Position your MPU6500 flat and don't move it - calibrating...");
  delay(1000);
  myMPU6500.autoOffsets();
  Serial.println("Done!");

  // Configure gyroscope
    myMPU6500.disableGyrDLPF(MPU9250_BW_WO_DLPF_3600);

  // myMPU6500.enableGyrDLPF();
  // myMPU6500.setGyrDLPF(MPU6500_DLPF_6);
  myMPU6500.setSampleRateDivider(80);
  myMPU6500.setGyrRange(MPU6500_GYRO_RANGE_1000);
  
  // Configure accelerometer
  myMPU6500.setAccRange(MPU6500_ACC_RANGE_4G);
  myMPU6500.enableAccDLPF(false);
  // myMPU6500.setAccDLPF(MPU6500_DLPF_6);
  
  delay(200);
}

void loop() {

 update_data();


print_data();
  
  delay(100);
}



void update_data(){
 gValue = myMPU6500.getGValues();
  gyr = myMPU6500.getGyrValues();
 temp = myMPU6500.getTemperature(); 
}



void print_data_with_labels(){
    // Acceleration values
  Serial.print("Acceleration in g (x,y,z):");
  Serial.print(gValue.x * 9.80665);
  Serial.print("   ");
  Serial.print(gValue.y* 9.80665);
  Serial.print("   ");
  Serial.print(gValue.z* 9.80665);

  // Gyroscope data
  Serial.print("  Gyroscope data in degrees/s: ");
  Serial.print(gyr.x);
  Serial.print("   ");
  Serial.print(gyr.y);
  Serial.print("   ");
  Serial.print(gyr.z);
  

  // Temperature
  Serial.print("  Temperature in °C: ");
  Serial.println(temp);

}


void print_data(){
    // Acceleration values
  Serial.print(gValue.x * 9.80665);
  Serial.print("   ");
  Serial.print(gValue.y* 9.80665);
  Serial.print("   ");
  Serial.print(gValue.z* 9.80665);

  // Gyroscope data
  Serial.print("    ");
  Serial.print(gyr.x);
  Serial.print("  ");
  Serial.print(gyr.y);
  Serial.print("  ");
  Serial.print(gyr.z);
  

  // Temperature
  Serial.print("    ");
  Serial.println(temp);
}