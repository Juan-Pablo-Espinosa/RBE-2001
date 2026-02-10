/**
 * TODO: Adjust these to get good FK updates. They're not horrible, but neither are they good.
 */

const float ROBOT_RADIUS = 7.0;
const float WHEEL_RADIUS = 3.5;
const float ROBOT_TICKS_PER_TURN = 1440;
const float LEFT_TICKS_PER_CM = ROBOT_TICKS_PER_TURN/(2*PI*WHEEL_RADIUS);
const float RIGHT_TICKS_PER_CM = ROBOT_TICKS_PER_TURN/(2*PI*WHEEL_RADIUS);

