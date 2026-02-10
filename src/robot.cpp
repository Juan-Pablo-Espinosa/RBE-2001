#include "robot.h"
#include <Romi32U4Buttons.h>

Romi32U4ButtonA buttonA;

Pose path[] = {Pose(0,42.9,0), Pose(43.7,42.9,0), Pose(43.3,84.9,0), Pose(42.4,0,0), Pose(-41.1, 126.6,0), Pose(0,0,0)};
int pathN = 0;
bool flag = 0;

void Robot::InitializeRobot(void)
{
    chassis.InititalizeChassis();

    /**
     * TODO: Set pin 13 HIGH when navigating and LOW when destination is reached.
     * Need to set as OUTPUT here.
     */
}

void Robot::EnterIdleState(void)
{
    chassis.Stop();

    Serial.println("-> IDLE");
    robotState = ROBOT_IDLE;
}

/**
 * The main loop for your robot. Process both synchronous events (motor control),
 * and asynchronous events (distance readings, etc.).
*/
void Robot::RobotLoop(void) 
{
    Twist velocity;
    if(chassis.ChassisLoop(velocity))
    {
        // We do FK regardless of state
        UpdatePose(velocity);
        
        if (buttonA.isPressed()){
            buttonA.waitForRelease();
            flag = 1;
        }

        if (flag){
            robotState = ROBOT_DRIVE_TO_POINT;
            SetDestination(path[pathN]);
        }
        
        if(robotState == ROBOT_DRIVE_TO_POINT)
        {
            DriveToPoint();
            if(CheckReachedDestination()) HandleDestination();
        }
        if (robotState == ROBOT_DONE){
            chassis.Stop();
            pathN++;
            if (pathN > sizeof(path) / sizeof(path[0])){pathN = 0;}

        }
    }
}
