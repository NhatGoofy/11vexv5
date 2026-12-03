#include "vex.h"

/**
 * Resets the constants for auton movement.
 * Modify these to change the default behavior of functions like
 * drive_distance(). For explanations of the difference between
 * drive, heading, turning, and swinging, as well as the PID and
 * exit conditions, check the docs.
 */

void default_constants(){
   // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  // chassis.set_drive_constants(7, 0.5, 0, 2.9, 0.5);
  ///chassis.set_heading_constants(6, 0.8, 0, 1.0, 0);
 // chassis.set_turn_constants(12, 0.3, .03, 3, 15); 
// Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
 chassis.set_drive_constants(12, 0.9,0.0 , 6.8, 0.2);
  chassis.set_heading_constants(5, 0.8, 0.0, 5.5, 0);
 // chassis.set_turn_constants(12, .4, .03, 3, 15);
  chassis.set_turn_constants(12, 0.3, 0.02, 2.05, 5);
  //chassis.set_swing_constants(12, .3, .001, 2, 15);


  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1.5, 100, 5000);
  chassis.set_turn_exit_conditions(1.5, 100, 3000);
  chassis.set_swing_exit_conditions(1.5, 100, 3000);

   // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  //chassis.set_drive_constants(12, 0.45, 0.02, 2, 0.2);
 // chassis.set_heading_constants(6, 0.35, 0, 1., 0);
 // chassis.set_turn_constants(12, 0.15, 0.01, 0.8, 3);  
  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  //chassis.set_drive_exit_conditions(1.5, 50, 1500);
  //chassis.set_turn_exit_conditions(1.2, 20, 1000);
 // chassis.set_swing_exit_conditions(1, 300, 300);
}

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 12;
  chassis.drive_max_voltage = 8;
  chassis.drive_settle_error = 3;
  chassis.boomerang_lead = .5;
  chassis.drive_min_voltage = 0;
}

/**
 * The expected behavior is to return to the start position.
 */

void drive_test(){
 chassis.drive_distance(36);
 
}

/**
 * The expected behavior is to return to the start angle, after making a complete turn.
 */

void turn_test(){
  chassis.turn_to_angle(5);
  chassis.turn_to_angle(30);
  chassis.turn_to_angle(90);
  chassis.turn_to_angle(225);
  chassis.turn_to_angle(0);
}

/**
 * Should swing in a fun S shape.
 */

void swing_test(){
  chassis.left_swing_to_angle(90);
  chassis.right_swing_to_angle(0);
}

/**
 * A little of this, a little of that; it should end roughly where it started.
 */

void full_test(){
  chassis.drive_distance(24);
  chassis.turn_to_angle(-45);
  chassis.drive_distance(-36);
  chassis.right_swing_to_angle(-90);
  chassis.drive_distance(24);
  chassis.turn_to_angle(0);
}

/**
 * Doesn't drive the robot, but just prints coordinates to the Brain screen 
 * so you can check if they are accurate to life. Push the robot around and
 * see if the coordinates increase like you'd expect.
 */

void odom_test(){
  chassis.set_coordinates(0, 0, 0);
  while(1){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5,20, "X: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "ForwardTracker: %f", chassis.get_ForwardTracker_position());
    Brain.Screen.printAt(5,100, "SidewaysTracker: %f", chassis.get_SidewaysTracker_position());
    task::sleep(20);
  }
}

/**
 * Should end in the same place it began, but the second movement
 * will be curved while the first is straight.
 */

void tank_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.turn_to_point(24, 24);
  chassis.drive_to_point(24,24);
  chassis.drive_to_point(0,0);
  chassis.turn_to_angle(0);
}
void drive(int speed, double time) {
    leftMotorA.spin(forward, speed, pct);
    leftMotorB.spin(forward, speed, pct);
    leftMotorC.spin(forward, speed, pct);

    rightMotorA.spin(forward, speed, pct);
    rightMotorB.spin(forward, speed, pct);
    rightMotorC.spin(forward, speed, pct);

    wait(time, seconds);

    leftMotorA.stop();
    leftMotorB.stop();
    leftMotorC.stop();

    rightMotorA.stop();
    rightMotorB.stop();
    rightMotorC.stop();
}
/**
 * Drives in a square while making a full turn in the process. Should
 * end where it started.
 */

void holonomic_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.holonomic_drive_to_pose(0, 18, 90);
  chassis.holonomic_drive_to_pose(18, 0, 180);
  chassis.holonomic_drive_to_pose(0, 18, 270);
  chassis.holonomic_drive_to_pose(0, 0, 0);
}

void test(){
chassis.set_coordinates(0,0,0);
wait(0.5,sec);
chassis.turn_to_angle(90);
}
void testdrive1(){
chassis.set_coordinates(0,0,0);
wait(0.5,sec);
chassis.drive_to_point(0, 30);
wait(1,sec);
chassis.drive_to_point(0,0);
}
void point_40(){
showAutonTime = true;
  timer autonTimer;
autonTimer.reset();
odom_constants();
 gap.set(true);    // gap pin 1
 khop.stop(hold);
 wait(0.2, sec);
 khop.spinToPosition(-30, deg,false);
 motornang.spinFor(reverse,340,deg,false);
 wait(0.08,sec);
 chassis.drive_to_point(-46.5,0);
 chassis.turn_to_point(-46.5,10);
 chassis.drive_to_point(-46.5, -18);
 motornang.spinFor(fwd,300,deg,false);
 wait(0.1, sec);
 gap.set(false);
 Brain.Screen.printAt(1,120,"Pin 1: %.2f s\n", autonTimer.time(sec));
 wait(0.08,sec);
 chassis.drive_to_point(-47,-7);
 motornang.spinFor(fwd,40,deg,false);
 chassis.turn_to_point(-70,23);
 chassis.drive_to_point(-33, -18);
 chassis.drive_to_point(-28.5, -20.55); 
 wait(0.2,sec);
 gap.set(true);                                    // gap pin 2
 wait(100,msec);
 motornang.spinFor(reverse,600,deg,false);
 wait(0.1, sec);
 chassis.turn_to_point(0,-19);
 chassis.drive_to_point(-42, -22);
 motornang.spinFor(fwd,400,deg,false);
 wait(0.25, sec);
 gap.set(false);
 Brain.Screen.printAt(1,140,"Pin 2: %.2f s\n", autonTimer.time(sec));
 wait(0.05,sec);
 motornang.spinFor(fwd,200,deg,false);
 chassis.drive_to_point(-29,-21.4);
 chassis.turn_to_point(-15,-3);
 chassis.drive_to_point(-39.8, -35.7);
 chassis.drive_to_point(-43.2, -41.2);
 gap.set(true);                                       // gap pin 3
 wait(0.2, sec);
    khop.spinToPosition(600, deg,false);
 wait(0.1, sec);
 chassis.turn_to_angle(180,7);
 chassis.drive_to_point(-45.3, -27.7);
 wait(0.3, sec);
 gap.set(false);
 Brain.Screen.printAt(1,160,"Pin 3: %.2f s\n", autonTimer.time(sec));
  wait(0.1, sec);
}
void nhat(){
 chassis.drive_to_point(-46.7,-59);
 chassis.turn_to_angle(90);
 chassis.drive_to_point(-60,-59);
 chassis.drive_to_point(-61.7,-59,3,6,6);
 gap.set(true);
 wait(0.4,sec);
 motornang.spinFor(reverse,1200,deg,false);
 chassis.drive_to_point(-47,-59);
 chassis.turn_to_angle(180);
 chassis.drive_to_point(-46.7, -26.4);
 motornang.spinFor(fwd,600,deg,false);
 

}

void point50(){
  //chassis.set_coordinates(-61.8,0,270);
  chassis.drive_to_point(-47.74, 0);
  motornang.spinFor(reverse,350,deg,false);
  chassis.turn_to_angle(0);
  chassis.drive_to_point(-46,-18.26);
  motornang.spinFor(fwd,200,deg,false);
  wait(0.1, sec);
  gap.set(true);
  chassis.drive_to_point(-46, 7.41);

  
  
}