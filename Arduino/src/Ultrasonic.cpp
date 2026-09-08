#include <Arduino.h>
#include <Servo.h>
#include "Ultrasonic.h"

#define SERVO_PIN 10

Servo myServo;

const int trigPin = 4;
const int echoPin = 7;

float distance = 0;

int angle = 0;
int step = 5;

static float get_distance();

void Ultrasonic_Init(){
    myServo.attach(SERVO_PIN);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    Serial.print("**Ultrasonic Initialized**");
}

void Ultrasonic_Update(RobotState &state){

    if(state.scanning){
        if(!state.ServoAngleWritten){
            myServo.write(state.ServoAngle);
            state.ServoAngleWritten = true;
            return;
        }
        /* Initialize lat Read time */
        if(state.UltrasonicLastReadTime == 0){ state.UltrasonicLastReadTime = millis();}

        /* Emulate Sleep 50ms */
        if((millis() - state.UltrasonicLastReadTime) >= 50){
            distance = get_distance();
            int len = strlen(state.readAngles);
            snprintf(state.readAngles + len, sizeof(state.readAngles) - len, "%d:%d,", state.ServoAngle, int(distance));

            /* Update state */            
            state.ServoAngle += step;
            state.UltrasonicLastReadTime = millis();
            state.ServoAngleWritten = false;

            /* Reset Angles */
            if(state.ServoAngle >= 180 || state.ServoAngle <= 0){
                step = -step;                    
                state.ServoAnglesReady = true;
            }
        }

    }else if(!state.scanning && state.ServoAngle != 90){

        myServo.write(90);
        state.ServoAngle = 90;
        return;
    }
}

float Ultrasonic_GetDistance(){
    return distance;
}

int Ultrasonic_GetAngle(){
    return angle;
}

static float get_distance(){
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 30000);

    if (duration == 0)
        return -1;

    return duration * 0.0343 / 2;
}