#include <mcp_can.h>
#include <SPI.h>


#define tempthresold 100.0
int rpmthresold ;

long unsigned int rxId;                     
unsigned char len = 0;
unsigned char rxBuf[8];       

MCP_CAN CAN0(5);                              

void setup() {
  Serial.begin(115200);
  CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) ;  
  CAN0.setMode(MCP_NORMAL);                    
  delay(10);
  Request_motor_rpm_Bamocar();
  Request_motor_temp_Bamocar(); 
  Request_max_motor_rpm_Bamocar();
  delay(100);
}

void loop() {
  Capture_motor_rpm_Bamocar();
  Capture_max_motor_rpm_Bamocar();

}

void Request_motor_rpm_Bamocar(){
  byte data[8] = {0x3D, 0xA8, 0x0001, 0x00, 0x00, 0x00, 0x00, 0x00};
  byte sndStat = CAN0.sendMsgBuf(0x201, 0, 8, data);  
delay(2);
}

int Capture_motor_rpm_Bamocar(){
  CAN0.readMsgBuf(&rxId, &len, rxBuf);     
  if(rxId==0x181 && rxBuf[0]==168){
  uint16_t sb = (uint16_t)rxBuf[1] | (uint16_t)(rxBuf[2] << 8);         
   Serial.print(sb);
      Serial.print("   ");

        int rpm = int(sb);
 
        float Value = abs(rpm)  ; 
         Value = (Value/32767)*rpmthresold;
      Serial.print(int(Value));
      Serial.print("   ");

        Serial.print(rpmthresold);
              Serial.println("");

        return Value; 
        } 
  }

void Request_max_motor_rpm_Bamocar(){
  byte data[8] = {0x3D, 0xC8, 0x0001, 0x00, 0x00, 0x00, 0x00, 0x00};

  byte sndStat = CAN0.sendMsgBuf(0x201, 0, 8, data);  
delay(2);
}


void Capture_max_motor_rpm_Bamocar(){
  CAN0.readMsgBuf(&rxId, &len, rxBuf);     
  if(rxId==0x181 && rxBuf[0]==200){
  uint16_t sb = (uint16_t)rxBuf[1] | (uint16_t)(rxBuf[2] << 8);         
      rpmthresold = int(sb);   
        } 
  }


void Request_motor_temp_Bamocar(){
  byte data[8] = {0x3D, 0x49, 0x0001, 0x00, 0x00, 0x00, 0x00, 0x00};
  byte sndStat = CAN0.sendMsgBuf(0x201, 0, 8, data);  
  delay(2);
}

float Capture_motor_temp_Bamocar(){
  CAN0.readMsgBuf(&rxId, &len, rxBuf);      
  uint16_t sc = (uint16_t)rxBuf[1] | (uint16_t)(rxBuf[2] << 8);        
        float t = (float)sc;
        float Value = t*(tempthresold/32767.0);
        return Value;  
  }


