#include <mcp_can.h>
#include <SPI.h>


long unsigned int rxId;
unsigned char len = 0;
unsigned char rxBuf[8];       

long unsigned int BMSrxId = 0x005;


#define CAN0_INT 2                              
MCP_CAN CAN0(5);                               

void setup(){
  Serial.begin(115200);                    
  CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) ;
  CAN0.setMode(MCP_NORMAL);                     
  pinMode(CAN0_INT, INPUT);   
}                         
void loop(){
  Extract_BMS_PackV();
}


float Extract_BMS_PackV(){  
      CAN0.readMsgBuf(&rxId, &len, rxBuf);      
      if(rxId==BMSrxId){
        uint16_t sa = (uint16_t)rxBuf[0] | (uint16_t)(rxBuf[1] << 8);         
        Serial.println(sa);
        float temp = (float)sa/10;
          return temp;
      }
}
