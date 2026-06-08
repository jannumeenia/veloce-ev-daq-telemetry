/***************************************************************************
* Example sketch for the ADXL345_WE library
*
* This sketch shows how to get the basic raw and g values 
*  
* Further information can be found on:
* https://wolles-elektronikkiste.de/adxl345-teil-1 (German)
* https://wolles-elektronikkiste.de/en/adxl345-the-universal-accelerometer-part-1 (English)
* 
***************************************************************************/

#include<Wire.h>
#include<ADXL345_WE.h>
#define ADXL345_I2CADDR 0x53 // 0x1D if SDO = HIGH

/* There are several ways to create your ADXL345 object:;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
 * ADXL345_WE myAcc = ADXL345_WE()                -> uses Wire / I2C Address = 0x53
 * ADXL345_WE myAcc = ADXL345_WE(ADXL345_I2CADDR) -> uses Wire / ADXL345_I2CADDR
 * ADXL345_WE myAcc = ADXL345_WE(&wire2)          -> uses the TwoWire object wire2 / ADXL345_I2CADDR
 * ADXL345_WE myAcc = ADXL345_WE(&wire2, ADXL345_I2CADDR) -> all together
 */
ADXL345_WE myAcc = ADXL345_WE(ADXL345_I2CADDR);

  abcFloat g ;

void setup(){
  Wire.begin();
  Serial.begin(115200);
  Serial.println("ADXL345_Sketch - Basic Data");
  Serial.println();
  if(!myAcc.init()){
    Serial.println("ADXL345 not connected!");
  }
   
  myAcc.setDataRate(ADXL345_DATA_RATE_50);
  Serial.print("Data rate: ");
  Serial.print(myAcc.getDataRateAsString());


  myAcc.setRange(ADXL345_RANGE_4G);
  Serial.print("  /  g-Range: ");
  Serial.println(myAcc.getRangeAsString());
  Serial.println();

}
void loop() {
  
update_data();
print_data();

  
  delay(100);
  
}

void update_data(){
  g= myAcc.getGValues();

}
void print_data_with_label(){
    Serial.print(" x:");

  Serial.print(g.x * 9.80665);
  Serial.print(" y:");
  Serial.print(g.y * 9.80665);
  Serial.print(" z:");
  Serial.println(g.z * 9.80665);
}
void print_data(){
  Serial.print(g.x * 9.80665);
  Serial.print(" ");
  Serial.print(g.y * 9.80665);
  Serial.print(" ");
  Serial.println(g.z * 9.80665);
}