//IO-Pins Declaration
//Analog IO
const int APPS1 = A3;
const int APPS2 = A1;
const int BPS = A2;
//Digital Inputs
const int preC_pin = 12;
const int R2D_Button = 11;
//Digital Outputs
const int Fault_LED = A0;
const int R2D_LED = 5;
const int R2D_Buzzer = 10;
const int MOS = 9;
int appval1,appval2,bps;
//APPS Voltage Configurations
const float gradient = 5/1023;
const float APPS1_Voltage = 5,APPS2_Voltage = 3.3;
//IO Variables Declaration
bool R2DEnable = false, R2DState, preC;
float Vapps1, Vapps2, Vbps, const1, const2,tol = 20;
int count1,count2;
int plaus = 0;
void setup() {
Serial.begin(9600);
pinMode(preC_pin, INPUT);
pinMode(R2D_Button, INPUT);
pinMode(Fault_LED, OUTPUT);
pinMode(R2D_LED, OUTPUT);
pinMode(MOS, OUTPUT);
pinMode(R2D_Buzzer, OUTPUT);
Serial.print("initialization done✓");
}
void loop() {
//10-bit ADCs
count1= millis();
appval1 = analogRead(APPS1); //APPS1
appval2 = analogRead(APPS2); //APPS2
bps = analogRead(BPS); //BPS Signal
Vbps = bps * (5.0 / 1023.0); //Brake Pressure Sensor Value
// Vbps = 2;
Vapps1 = appval1 * (3.3 / 685); //APPS Voltage Values 685, 514
Vapps2 = appval2 * (2.6 / 514);
const1 = Vapps1 * (100.0 / APPS1_Voltage); //APPS Actuation Percentage
const2 = Vapps2 * (100.0 / APPS2_Voltage);
preC = digitalRead(preC_pin); //Precharge Done state
if(preC == true){
digitalWrite(R2D_LED,HIGH);
R2DState = digitalRead(R2D_Button); //R2D Button in Cockpit
if (Vbps > 0.71 && R2DState == true) {
R2DEnable = true;
digitalWrite(R2D_Buzzer,HIGH);
delay(2400);
digitalWrite(R2D_Buzzer,LOW);
}
}
else{R2DEnable = false;
digitalWrite(R2D_LED,LOW);
digitalWrite(R2D_Buzzer,LOW);};

if((const2 > const1 - tol) && (const2 < const1 + tol) )
{
digitalWrite(Fault_LED,LOW);
plaus =0;
}
else{
digitalWrite(Fault_LED,HIGH);   
plaus =1;
}

//Checking APPS Plausibility
if((const2 > const1 - tol) && (const2 < const1 + tol) &&(R2DEnable==true))
{
//Latching the APPS signal pass relay
digitalWrite(MOS,HIGH);
}
else{
digitalWrite(MOS,LOW);
}
// Print data to the Serial Monitor
  // Serial.print("APPS1: ");
// Serial.print(appval1); //APPS1 ADC Values
// Serial.print(", ");
  Serial.print("V APPS1:");

Serial.print(Vapps1); //APPS1 Actual Voltage
Serial.print(", ");
  // Serial.print("  APPS2: ");

// Serial.print(appval2); //APPS2 ADC Values
// Serial.print(", ");
  Serial.print("  V APPS2:");

Serial.print(Vapps2); //APPS2 Actual Voltage
Serial.print(", ");
  Serial.print(" V BPS:");

Serial.print(bps); //BPS Signal in Voltage
Serial.print(", ");
  Serial.print(" APPS1:");

Serial.print(const1); //APPS1 % Actuation
Serial.print(", ");
  Serial.print(" APPS2:");

Serial.print(const2); //APPS2 % Actuation
Serial.print(", ");
  Serial.print(" PRE:");

Serial.print(preC); //Pre-charge Circuit State
Serial.print(", ");
  Serial.print(" R2D Button:");

Serial.print(R2DState); //R2D Cockpit Button State
Serial.print(", ");
  Serial.print(" R2D ENABLE:");

Serial.print(R2DEnable); //R2D Cockpit Button State

Serial.print(", ");
  Serial.print(" Plaus:");

Serial.print(plaus); //R2D Cockpit Button State
Serial.println();
count2= millis();
Serial.println(count2-count1); //R2D Cockpit Button State


}