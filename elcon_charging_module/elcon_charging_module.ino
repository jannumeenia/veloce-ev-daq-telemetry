// Arduino UNO - OLED Display with Button Control + CAN Bus Charger Control
// Pins 4, 5, 6 for Increment, Decrement, Select
// Pin 7 for Charging ON/OFF toggle
// Non-blocking button detection with display and CAN control

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <mcp_can.h>
#include <SPI.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
MCP_CAN CAN0(10);     // Set CS to pin 10

// Button pins
const int BTN_INCREMENT = 4;
const int BTN_DECREMENT = 5;
const int BTN_SELECT = 6;
const int TOGGLE_CHARGING = 7;
const int BUTTON_PINS[] = {BTN_INCREMENT, BTN_DECREMENT, BTN_SELECT};
const int NUM_BUTTONS = 3;

// Timing constants
const unsigned long SHORT_PRESS_TIME = 100;
const unsigned long LONG_PRESS_TIME = 600;
const unsigned long BLINK_INTERVAL = 500;

// Button state arrays
unsigned long pressStartTime[NUM_BUTTONS] = {0, 0, 0};
bool wasPressed[NUM_BUTTONS] = {false, false, false};
bool longPressReported[NUM_BUTTONS] = {false, false, false};

// Display values
float voltage = 352.8;
float current = 5.0;

// Step values
const float VOLTAGE_STEP = 4.2;
const float CURRENT_STEP = 0.5;

// Selection state
int selectedRow = 0;  // 0 = none, 1 = voltage, 2 = current
bool editMode = false;
bool showTick = false;
unsigned long tickStartTime = 0;
const unsigned long TICK_DURATION = 5000;  // 5 seconds
unsigned long lastBlinkTime = 0;
bool blinkState = false;

// CAN data
byte charging_data_packet[8] = {0x07, 0xE0, 0x00, 0x3C, 0x00, 0x00, 0x00, 0x00};
bool chargingEnabled = false;
bool lastToggleState = LOW;
bool sendCANMessage = false;

void setup() {
  Serial.begin(115200);
  
  // Initialize buttons
  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(BUTTON_PINS[i], INPUT);
  }
  pinMode(TOGGLE_CHARGING, INPUT);
  
  // Initialize display
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.display();
  
  // Initialize MCP2515
  if(CAN0.begin(MCP_ANY, CAN_250KBPS, MCP_8MHZ) == CAN_OK) {
    Serial.println("MCP2515 Initialized Successfully!");
  } else {
    Serial.println("Error Initializing MCP2515...");
  }
  CAN0.setMode(MCP_NORMAL);
  
  // Initialize CAN packet with starting values
  updateCANPacket();
  
  // Show startup sequence
  startSequence();
  
  Serial.println("OLED + CAN Control Ready");
}

void loop() {
  // Check all buttons
  for (int i = 0; i < NUM_BUTTONS; i++) {
    checkButton(i);
  }
  
  // Check charging toggle
  checkChargingToggle();
  
  // Handle blinking
  if (editMode && (millis() - lastBlinkTime >= BLINK_INTERVAL)) {
    lastBlinkTime = millis();
    blinkState = !blinkState;
  }
  
  // Hide tick after 5 seconds
  if (showTick && (millis() - tickStartTime >= TICK_DURATION)) {
    showTick = false;
  }
  
  // Send CAN message when needed
  if (sendCANMessage) {
    sendCANData();
    sendCANMessage = false;
  }
  
  // Update display
  updateDisplay();
}

void checkButton(int index) {
  int buttonState = digitalRead(BUTTON_PINS[index]);
  
  if (buttonState == HIGH) {
    if (!wasPressed[index]) {
      pressStartTime[index] = millis();
      wasPressed[index] = true;
      longPressReported[index] = false;
    }
    
    unsigned long pressDuration = millis() - pressStartTime[index];
    
    if (pressDuration >= LONG_PRESS_TIME && !longPressReported[index]) {
      handleLongPress(index);
      longPressReported[index] = true;
    }
  }
  else {
    if (wasPressed[index]) {
      unsigned long pressDuration = millis() - pressStartTime[index];
      
      if (pressDuration >= SHORT_PRESS_TIME && !longPressReported[index]) {
        handleShortPress(index);
      }
      
      wasPressed[index] = false;
    }
  }
}

void checkChargingToggle() {
  int toggleState = digitalRead(TOGGLE_CHARGING);
  
  if (toggleState != lastToggleState) {
    lastToggleState = toggleState;
    
    if (toggleState == HIGH) {
      chargingEnabled = true;
      charging_data_packet[4] = 0x00;  // Charging ON
      Serial.println("Charging ENABLED");
    } else {
      chargingEnabled = false;
      charging_data_packet[4] = 0x01;  // Charging OFF
      Serial.println("Charging DISABLED");
    }
    
    sendCANMessage = true;
  }
}

void handleShortPress(int btnIndex) {
  if (btnIndex == 2) {  // SELECT button
    if (!editMode) {
      // First short press - start edit mode on row 2 (current)
      editMode = true;
      selectedRow = 2;
      showTick = false;
      Serial.println("Edit mode: Current selected");
    }
  }
  else if (editMode) {
    // INCREMENT or DECREMENT in edit mode
    if (selectedRow == 1) {  // Voltage selected
      if (btnIndex == 0) {  // INCREMENT
        voltage += VOLTAGE_STEP;
        Serial.print("Voltage: ");
        Serial.println(voltage, 1);
        updateCANPacket();
      }
      else if (btnIndex == 1) {  // DECREMENT
        voltage -= VOLTAGE_STEP;
        if (voltage < 0) voltage = 0;
        Serial.print("Voltage: ");
        Serial.println(voltage, 1);
        updateCANPacket();
      }
    }
    else if (selectedRow == 2) {  // Current selected
      if (btnIndex == 0) {  // INCREMENT
        current += CURRENT_STEP;
        Serial.print("Current: ");
        Serial.println(current, 1);
        updateCANPacket();
      }
      else if (btnIndex == 1) {  // DECREMENT
        current -= CURRENT_STEP;
        if (current < 0) current = 0;
        Serial.print("Current: ");
        Serial.println(current, 1);
        updateCANPacket();
      }
    }
  }
}

void handleLongPress(int btnIndex) {
  if (btnIndex == 2) {  // SELECT long press
    if (editMode) {
      // Exit edit mode and show tick
      editMode = false;
      showTick = true;
      tickStartTime = millis();  // Start tick timer
      selectedRow = 0;
      sendCANMessage = true;  // Send updated values via CAN
      Serial.println("Settings saved - Sending CAN message");
    }
  }
  else if (btnIndex == 0) {  // INCREMENT long press
    if (editMode) {
      selectedRow = 1;  // Switch to voltage
      Serial.println("Voltage row selected");
    }
  }
  else if (btnIndex == 1) {  // DECREMENT long press
    if (editMode) {
      selectedRow = 2;  // Switch to current
      Serial.println("Current row selected");
    }
  }
}

void updateCANPacket() {
  // Convert voltage to 0.1V scaled value (Big Endian)
  uint16_t voltageScaled = (uint16_t)(voltage * 10);
  charging_data_packet[0] = (voltageScaled >> 8) & 0xFF;  // High byte
  charging_data_packet[1] = voltageScaled & 0xFF;         // Low byte
  
  // Convert current to 0.1A scaled value (Big Endian)
  uint16_t currentScaled = (uint16_t)(current * 10);
  charging_data_packet[2] = (currentScaled >> 8) & 0xFF;  // High byte
  charging_data_packet[3] = currentScaled & 0xFF;         // Low byte
  
  Serial.print("CAN Packet Updated - V: ");
  Serial.print(voltage, 1);
  Serial.print("V, I: ");
  Serial.print(current, 1);
  Serial.println("A");
}

void sendCANData() {
  byte sndStat = CAN0.sendMsgBuf(0x1806E5F4, 1, 8, charging_data_packet);
  if(sndStat == CAN_OK){
    Serial.println("CAN Message Sent Successfully!");
  } else {
    Serial.println("Error Sending CAN Message...");
  }
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  
  // Row 1: Voltage
  bool invertRow1 = editMode && selectedRow == 1 && blinkState;
  if (invertRow1) {
    display.fillRect(0, 0, SCREEN_WIDTH, 16, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
  } else {
    display.setTextColor(SSD1306_WHITE);
  }
  
  display.setCursor(0, 0);
  display.print("V:");
  display.print(voltage, 1);
  
  // Charging status on row 1
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(SCREEN_WIDTH - 16, 0);
  display.print(chargingEnabled ? "0" : "1");
  
  // Row 2: Current
  bool invertRow2 = editMode && selectedRow == 2 && blinkState;
  if (invertRow2) {
    display.fillRect(0, 16, SCREEN_WIDTH, 16, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
  } else {
    display.setTextColor(SSD1306_WHITE);
  }
  
  display.setCursor(0, 16);
  display.print("A:");
  display.print(current, 1);
  
  // Show tick if needed (last character block of row 2)
  if (showTick) {
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(SCREEN_WIDTH - 16, 16);
    display.print("*");
  }
  
  display.display();
}

void startSequence() {
  unsigned long startTime = millis();
  bool blinkOn = true;
  unsigned long lastBlink = millis();
  
  // Show for 3 seconds with blinking
  while (millis() - startTime < 3000) {
    // Toggle blink every 500ms
    if (millis() - lastBlink >= 500) {
      lastBlink = millis();
      blinkOn = !blinkOn;
    }
    
    display.clearDisplay();
    display.setTextSize(2);
    
    // Row 1: "init_" with blinking
    if (blinkOn) {
      display.setTextColor(SSD1306_WHITE);
    } else {
      display.setTextColor(SSD1306_BLACK);
    }
    display.setCursor(0, 0);
    display.print("init_");
    
    // Row 2: "char_mod" (no blinking)
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 16);
    display.print("char_mod");
    
    display.display();
    delay(10);
  }
  
  // Clear display after sequence
  display.clearDisplay();
  display.display();
}