#include <Wire.h>
#include <ADXL345_WE.h>

#define ADXL345_I2CADDR_53 0x53  // Default address for ADXL345
#define ADXL345_I2CADDR_1D 0x1D  // Alternate address for ADXL345

// Create ADXL345 objects for each sensor on both Wire and Wire1
ADXL345_WE myAcc1 = ADXL345_WE(ADXL345_I2CADDR_53); // Sensor 1 on Wire
ADXL345_WE myAcc2 = ADXL345_WE(ADXL345_I2CADDR_1D);  // Sensor 2 on Wire
ADXL345_WE myAcc3 = ADXL345_WE(&Wire1, ADXL345_I2CADDR_53); // Sensor 3 on Wire1
ADXL345_WE myAcc4 = ADXL345_WE(&Wire1, ADXL345_I2CADDR_1D);  // Sensor 4 on Wire1

abcFloat g1, g2, g3, g4;

void setup() {
  // Initialize both I2C buses
  Wire.begin();             // Default Wire on pins 21 (SDA), 22 (SCL)
  Wire1.begin(33, 32);      // Wire1 on pins 33 (SDA), 32 (SCL)
  
  Serial.begin(115200);
  Serial.println("ADXL345_Sketch - Multiple Sensors");
  Serial.println();

  // Initialize all ADXL345 sensors
  if (!myAcc1.init()) {
    Serial.println("ADXL345 Sensor 1 (0x53) not connected on Wire!");
  }
  if (!myAcc2.init()) {
    Serial.println("ADXL345 Sensor 2 (0x1D) not connected on Wire!");
  }
  if (!myAcc3.init()) {
    Serial.println("ADXL345 Sensor 3 (0x53) not connected on Wire1!");
  }
  if (!myAcc4.init()) {
    Serial.println("ADXL345 Sensor 4 (0x1D) not connected on Wire1!");
  }

  // Set up the sensors
  setup_sensor(myAcc1);
  setup_sensor(myAcc2);
  setup_sensor(myAcc3);
  setup_sensor(myAcc4);
}

void loop() {
  // Update sensor data
  update_data();

  // Print sensor data
  print_data();

  delay(100);  // Delay for 100ms
}

void setup_sensor(ADXL345_WE &acc) {
  acc.setDataRate(ADXL345_DATA_RATE_50); // Set data rate to 50 Hz
  Serial.print("Data rate: ");
  Serial.print(acc.getDataRateAsString());
  Serial.println();

  acc.setRange(ADXL345_RANGE_4G);  // Set the range to ±4g
  Serial.print("g-Range: ");
  Serial.println(acc.getRangeAsString());
  Serial.println();
}

void update_data() {
  // Update data from each sensor
  g1 = myAcc1.getGValues();
  g2 = myAcc2.getGValues();
  g3 = myAcc3.getGValues();
  g4 = myAcc4.getGValues();
}

void print_data() {
  // Print the absolute acceleration (in m/s²) for each sensor

  // Sensor 1 on Wire (0x53)
  Serial.print("Sensor 1 (0x53) - Accel-x (m/s²): ");
  Serial.print(g1.x * 9.80665);
  Serial.print(" | Accel-y (m/s²): ");
  Serial.print(g1.y * 9.80665);
  Serial.print(" | Accel-z (m/s²): ");
  Serial.println(g1.z * 9.80665);

  // Sensor 2 on Wire (0x1D)
  Serial.print("Sensor 2 (0x1D) - Accel-x (m/s²): ");
  Serial.print(g2.x * 9.80665);
  Serial.print(" | Accel-y (m/s²): ");
  Serial.print(g2.y * 9.80665);
  Serial.print(" | Accel-z (m/s²): ");
  Serial.println(g2.z * 9.80665);

  // Sensor 3 on Wire1 (0x53)
  Serial.print("Sensor 3 (0x53) - Accel-x (m/s²): ");
  Serial.print(g3.x * 9.80665);
  Serial.print(" | Accel-y (m/s²): ");
  Serial.print(g3.y * 9.80665);
  Serial.print(" | Accel-z (m/s²): ");
  Serial.println(g3.z * 9.80665);

  // Sensor 4 on Wire1 (0x1D)
  Serial.print("Sensor 4 (0x1D) - Accel-x (m/s²): ");
  Serial.print(g4.x * 9.80665);
  Serial.print(" | Accel-y (m/s²): ");
  Serial.print(g4.y * 9.80665);
  Serial.print(" | Accel-z (m/s²): ");
  Serial.println(g4.z * 9.80665);
}
