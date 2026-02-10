/**
 * robot-nav.cpp is where you should put navigation routines.
 */

#include "robot.h"

float lastx, lasty;

void Robot::UpdatePose(const Twist& twist)
{
    float omega = twist.omega;
    float u = twist.u;
    float dt = 0.02;

    float oldTheta = currPose.theta;
    currPose.theta = oldTheta + dt*omega;
    float midTheta = (oldTheta + currPose.theta) / 2;

    float oldX = currPose.x;
    float oldY = currPose.y;

    // float R = 0;
    // if (!((twist.ur - twist.ul) == 0)){
    //     R = ROBOT_RADIUS * ((twist.ur + twist.ul) / (twist.ur - twist.ul));
    // }

    currPose.x = oldX + dt * cos(midTheta) * u;
    currPose.y = oldY + dt * sin(midTheta) * u;

#ifdef __NAV_DEBUG__
    TeleplotPrint("x", currPose.x);
    TeleplotPrint("y", currPose.y);
    TeleplotPrint("theta", currPose.theta);
    //TeleplotPrint("R", R);
    // TeleplotPrint("sin", (sin(currPose.theta) - sin(oldTheta)));
    // TeleplotPrint("cos", (-cos(currPose.theta) + cos(oldTheta)));
#endif


}

/**
 * Sets a destination in the lab frame.
 */
void Robot::SetDestination(const Pose& dest)
{
    /**
     * TODO: Turn on LED, as well.
     */
    Serial.print("Setting dest to: ");
    Serial.print(dest.x);
    Serial.print(", ");
    Serial.print(dest.y);
    Serial.print('\n');

    destPose = dest;
    robotState = ROBOT_DRIVE_TO_POINT;
}

bool Robot::CheckReachedDestination(void)
{
    bool retVal = false;
    /**
     * TODO: Add code to check if you've reached destination here.
     */

    return retVal;
}

void Robot::DriveToPoint(void)
{
    if(robotState == ROBOT_DRIVE_TO_POINT)
    {
        float errorX = destPose.x - currPose.x;
        float errorY = destPose.y - currPose.y;
        float errorDist = sqrt(pow(errorX,2) + pow(errorY, 2));
        float errorAng = atan2(errorX,-errorY) - PI/2;
        float angleTarget = errorAng - currPose.theta;

        float kix = 0;
        float kiy = 0;
        float kp = 90.0;
        float kpy = 90.0;
        if (errorX == lastx && errorX > 2){
            kix = 150;
        }

        if (errorY == lasty && errorY > 2){
            kiy = 150;
        }

        float ul = cos(angleTarget) * kp - sin(angleTarget) * kpy + cos(angleTarget) * kix - sin(angleTarget) * kiy;
        float ur = cos(angleTarget) * kp + sin(angleTarget) * kpy + cos(angleTarget) * kix + sin(angleTarget) * kiy;

        chassis.SetMotorEfforts(ul,ur);
        if (abs(errorX) < 2 && abs(errorY) < 2){
            robotState = ROBOT_DONE;
        }
        lastx = errorX;
        lasty = errorY;


#ifdef __NAV_DEBUG__
        TeleplotPrint("errorX", errorX);
        TeleplotPrint("errorY", errorY);
        TeleplotPrint("errorDist", errorDist);
        TeleplotPrint("errorAng", errorAng);
        TeleplotPrint("theta2", angleTarget);
        TeleplotPrint("ul", ul);
        TeleplotPrint("ur", ur);
#endif

        /**
         * TODO: Call chassis.SetMotorEfforts() to command the motion, based on your calculations above.
         */
        
    }
}

void Robot::HandleDestination(void)
{
    /**
     * TODO: Stop and change state. Turn off LED.
     */
}