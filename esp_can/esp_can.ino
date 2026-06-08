#include <mcp_can.h>
#include <SPI.h>

#define bms_rxid_4 0x004
#define bms_rxid_5 0x005
#define bms_rxid_6 0x006

#define tempthresold 100.0

#define csv_start Serial.print(
#define csv ); \
  Serial.print(",");Serial.print(
#define csv_end ); \
  Serial.println("");

#define motor_data motor_rpm csv motor_temp,1
#define pack_data pack_hv, 1 csv pack_temp csv pack_current_adc1 csv pack_current_adc2 csv pack_high_cell, 3 csv pack_low_cell, 3 csv pack_high_cell_id csv pack_low_cell_id csv pack_fault csv pack_lv_supply, 1


int current_time=0 , previous_time=0;

int rpmthresold;

int motor_rpm = 0, pack_high_cell_id = 0, pack_low_cell_id = 0, pack_fault = 0;
float motor_temp = 0, pack_hv=0, pack_temp = 0, pack_current_adc1 = 0, pack_current_adc2 = 0, pack_high_cell = 0, pack_low_cell = 0, pack_lv_supply = 0;


long unsigned int rxid;
unsigned char len = 0;
unsigned char rxBuf[8];

MCP_CAN CAN0(5);

void setup() {
  Serial.begin(115200);
  CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ);
  CAN0.setMode(MCP_NORMAL);
  delay(10);
  demand_motor_rpm_max();
  demand_motor_temp();
  demand_motor_rpm();
  delay(1000);
}

void loop() {
  current_time = millis();
   if(current_time-previous_time > 19){
   print_motor_and_pack_data_csv();
  // print_motor_data_csv();
  // Serial.print("Timeinterval");
  //  Serial.println(current_time-previous_time );
  
   previous_time = current_time;
   }
  // Serial.print(new_pack_hv());
  // Serial.println("  ");
  // Serial.println(new_motor_rpm());
   update_can_data();
  // new_pack_current_adc1();
//  motor_rpm = motor_rpm +1;
  // delay(30);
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
