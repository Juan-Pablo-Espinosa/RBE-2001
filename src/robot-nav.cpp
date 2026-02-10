/**
 * robot-nav.cpp is where you should put navigation routines.
 */

#include "robot.h"

void Robot::UpdatePose(const Twist& twist)
{
    float omega = twist.omega;
    float u = twist.u;

    float oldTheta = currPose.theta;
    currPose.theta = oldTheta + 0.02*omega;

    float oldX = currPose.x;
    float oldY = currPose.y;

    float R = 0;
    if (!((twist.ur - twist.ul) == 0)){
        R = ROBOT_RADIUS * ((twist.ur + twist.ul) / (twist.ur - twist.ul));
    }

    currPose.x = oldX + R * (sin(currPose.theta) - sin(oldTheta));
    currPose.y = oldY + R * (cos(oldTheta) - cos(currPose.theta));

#ifdef __NAV_DEBUG__
    TeleplotPrint("x", currPose.x);
    TeleplotPrint("y", currPose.y);
    TeleplotPrint("theta", currPose.theta);
    TeleplotPrint("R", R);
    TeleplotPrint("sin", (sin(currPose.theta) - sin(oldTheta)));
    TeleplotPrint("cos", (-cos(currPose.theta) + cos(oldTheta)));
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
        /**
         * TODO: Add your IK algorithm here. 
         */

#ifdef __NAV_DEBUG__
        // Print useful stuff here.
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