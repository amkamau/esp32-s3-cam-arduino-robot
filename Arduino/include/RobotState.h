#pragma once

struct RobotState
{
    // First boot
    bool FirstBoot = true;

    // Ultrasonic
    int ServoAngle = 90;
    bool ServoAngleWritten = false;
    bool ServoAnglesReady = false;
    char readAngles[400] = "UR";
    unsigned long UltrasonicLastReadTime = 0;

    // IR sensors
    bool frontLeft = false;
    bool frontRight = false;
    bool rearLeft = false;
    bool rearRight = false;

    // Commands from PC
    bool scanning = true;
    bool ledState = false;
    

    // Gyro
    int angleX = 0;
    int angleY = 0;
    int angleZ = 0;
    unsigned long lastTime = 0;

    // movements
    int direction = 5;   // 8 Forwawrd ,2 reverse, 4 Left , 6 Right , 5 Stop
    int motorSpeed = 150;
    unsigned long lastMoveInit = 0;

};