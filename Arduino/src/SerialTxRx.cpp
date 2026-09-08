#include <Arduino.h>
#include <SoftwareSerial.h>
#include "SerialTxRx.h"
#include <SoftwareSerial.h>

static String rxBuffer = "";

SoftwareSerial espSerial(2, 3);  // RX, TX

static String prevRobotState = "";

void SerialEsp_Init() {
    espSerial.begin(115200);
    Serial.print(" ** SerialESP Initialized ** ");
}

void Serial_Decode(RobotState &state, const String &command);

void Serial_Read(RobotState &state)
{
    while (espSerial.available()) {
        char c = espSerial.read();        
        if (c == '\n') {
            if (rxBuffer.length() > 0) {
                Serial.println("Received commands : " + rxBuffer);
                Serial_Decode(state, rxBuffer);
                rxBuffer = "";
            }else{
                state.direction = 5; 
            }
        } else if (c != '\r') {            
            rxBuffer += c;            
        }
    }
}

void Serial_Send(RobotState &state){  

    String packet =
            String(state.frontLeft) + String(state.frontRight) + String(state.rearLeft) + String(state.rearRight) + "," +
            String(state.scanning) + ",(" +
            String(state.angleX) + "," +
            String(state.angleY) + "," +
            String(state.angleZ) + "),(" +
            String(state.direction) + "," +
            String(state.motorSpeed) + ")";

    if(state.ServoAnglesReady && state.scanning){               
        
        String ultrasonic_packet = "USR" + String(state.readAngles);

        espSerial.println(ultrasonic_packet);
        Serial.println(String(state.readAngles));

        state.ServoAnglesReady = false;
        state.readAngles[0] = '\0'; 

    }

    if (packet != prevRobotState || prevRobotState == "" || state.FirstBoot){ 
        espSerial.println(packet);
        Serial.println("Robot state: " + packet);     
        if(state.FirstBoot){state.FirstBoot = false; }   
    }

    prevRobotState = packet; 

}




void Serial_Decode(RobotState &state, const String &command)
{
    // Msample      "111 1-001 2-81150"
    if ((command.length() != 13) || (command.substring(0, 3) != "111"))
        return;

    // Module 1 - Servo Scanner
    String m1_scanner = command.substring(3, 7);
    // First character = module number
    if (m1_scanner.charAt(0) == '1'){
        // Remaining 3 characters = command
        String cmd = m1_scanner.substring(1, 4);
        if (cmd == "001" && !state.scanning){
            state.scanning = true;
            Serial.println("Scan Started");
        }else if (cmd == "000" && state.scanning){
            state.scanning = false;
            Serial.println("Scan Stopped");
        }
    }

    // Module 2 - Motors
    if (command.charAt(7) == '2') {
        state.direction = command.substring(8, 9).toInt();
        state.motorSpeed = command.substring(9, 12).toInt();
        if(command.substring(12, 13).toInt() == 1){
            state.lastMoveInit = millis();
        }
    }
}
