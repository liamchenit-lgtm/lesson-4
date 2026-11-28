#include "main.h"
#include <cmath>
#include "pros/adi.hpp"
#include "pros/rtos.hpp"
#include "pros/motors.hpp"
#include "pros/vision.hpp"

using namespace pros;

// Every time "LEFT_WHEELS_PORT" is used, it will be replaced with the value 1.
#define LEFT_WHEELS_PORT 1
#define RIGHT_WHEELS_PORT 2
#define ARM_PORT 3
#define CLAW_PORT 4
#define IMU_PORT 7

// Drivetrian definitions
Motor left_wheels (LEFT_WHEELS_PORT);
Motor right_wheels (RIGHT_WHEELS_PORT);

/**
 * This function is called when the center button on the V5 LCD is pressed.
 * It can be used to perform actions such as starting a program or displaying
 * a message.
 */
void on_center_button() {
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Hello PROS User!");

	pros::lcd::register_btn1_cb(on_center_button);
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}





















/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */

// ======================== Time Based =======================

void timebase_autonomous() {
	// Example times in milliseconds: measure and adjust these on your robot.
	// Time-based code cannot sense the wall or measure an exact distance.
	// Both motors must be configured so positive velocity drives forward.
	const int stem_time = 3000;      // Start -> junction, 1 m from the wall
	const int two_meter_time = 8000; // Time to travel 2 m at 50 RPM
	const int turn_90_time = 1000;   // Time to turn right 90 degrees

	// 1) Drive forward to the junction (1 m away from the wall).
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(50);
	pros::delay(stem_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 2a) Turn right 90 degrees.
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(-50);
	pros::delay(turn_90_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 2b) Drive forward 2 m.
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(50);
	pros::delay(two_meter_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 3) Reverse 2 m to the junction.
	left_wheels.move_velocity(-50);
	right_wheels.move_velocity(-50);
	pros::delay(two_meter_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 4a) Turn right 180 degrees to face the other side.
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(-50);
	pros::delay(2 * turn_90_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 4b) Drive forward 2 m.
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(50);
	pros::delay(two_meter_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 5) Reverse 2 m to the junction.
	left_wheels.move_velocity(-50);
	right_wheels.move_velocity(-50);
	pros::delay(two_meter_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 6a) Turn right 90 degrees to face the starting position.
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(-50);
	pros::delay(turn_90_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);

	// 6b) Drive back to the starting position.
	left_wheels.move_velocity(50);
	right_wheels.move_velocity(50);
	pros::delay(stem_time);

	// Stop briefly before the next movement.
	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	pros::delay(200);
}



// ==========================================================================================================================================================
// ===================================================================== Motor Encoding =====================================================================
// ==========================================================================================================================================================

// An encoder measures how far the MOTOR has turned.
// 360 motor degrees = one full motor revolution, NOT a 360-degree robot turn.

void motor_encoding_autonomous() {
	left_wheels.set_encoder_units(E_MOTOR_ENCODER_DEGREES);
	right_wheels.set_encoder_units(E_MOTOR_ENCODER_DEGREES);

	// Starting examples from the lesson, NOT measured distances or turns.
	// Adjust these on your robot to reach the junction, travel 2 m, and turn 90 degrees.
	const int forward_degrees = 4500; // how to come out with the right value？
	const int two_meter_degrees = 1500;
	const int turn_degrees = 700;

	// A time limit prevents waiting forever if a motor gets stuck.
	const int timeout = 15000; // milliseconds
	int elapsed_time = 0;

	// ------------------ 1) Forward to the junction (aim for 1 m from the wall). ------------------
	// Reset the encoder readings to zero.
	left_wheels.tare_position();
	right_wheels.tare_position();

	// move_relative(degrees, speed): turn this many degrees at 100 RPM.
	left_wheels.move_relative(forward_degrees, 100);
	right_wheels.move_relative(forward_degrees, 100);

	// These commands start the motors but do not wait for them!
	// fabs means absolute value: how far are we from the target?
	// || means OR: keep waiting if either motor is more than 10 degrees away.
	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 2a) Turn right: left motor forward, right motor backward. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(turn_degrees, 100);
	right_wheels.move_relative(-turn_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 2b) Forward 2 m. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(two_meter_degrees, 100);
	right_wheels.move_relative(two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 3) Reverse 2 m: both targets are negative. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(-two_meter_degrees, 100);
	right_wheels.move_relative(-two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 4a) Turn right 180 degrees: twice the 90-degree target. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(2 * turn_degrees, 100);
	right_wheels.move_relative(-2 * turn_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 4b) Forward 2 m along the other arm. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(two_meter_degrees, 100);
	right_wheels.move_relative(two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 5) Reverse 2 m to the junction. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(-two_meter_degrees, 100);
	right_wheels.move_relative(-two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 6a) Turn right to face the starting position. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(turn_degrees, 100);
	right_wheels.move_relative(-turn_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);

	// ------------------ 6b) Forward back to the starting position. ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(forward_degrees, 100);
	right_wheels.move_relative(forward_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}

	left_wheels.move_velocity(0);
	right_wheels.move_velocity(0);
	if (elapsed_time >= timeout) return; // Stop the route if this step timed out.
	pros::delay(200);
}


// ==========================================================================================================================================================
// ===================================================================== IMU & Distance =====================================================================
// ==========================================================================================================================================================

// Task: Finish the code below so it completes the same T shape as above, but using IMU and distance sensor.

// Original IMU + distance exercise (reference only; not compiled).
/*

void autonomous() {

	// IMU and Distance Sensor definitions
	IMU imu (IMU_PORT); // IMU on port 1
	Distance dist_sensor (2); // Distance sensor on port 2

	left_wheels.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    right_wheels.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);

	const int timeout = 1500; // Timeout in milliseconds
	int elapsed_time = 0; // Initialize elapsed time

    // Calibrate IMU
    imu.reset();

    while (imu.is_calibrating()) {
		pros::delay(10);
	}

    // 1) ------------------------------------- Drive until 60cm from wall -------------------------------------
    // units are in mm
    while (dist_sensor.get() > 600) {  
        left_wheels.move(75);
        right_wheels.move(75);
        pros::delay(10);
    }

    // brake quickly stops motors, but does not stop further movement
    left_wheels.brake();
    right_wheels.brake();


	// 2) ------------------------------------- Turn 90° right -------------------------------------
    //Find the rotation goal, which is 90° more than the current
	// Spot turing where one wheel is powered forward and the other is powered backward
	// Alternatively a swerve turn only has one wheel powered
    double initial_heading = imu.get_heading();
    double target_heading = initial_heading + 75;
	// Why is the target heading lower than 90°?

    while (imu.get_heading() < target_heading - 2) {
		pros::delay(10);
        left_wheels.move(50);
        right_wheels.move(-50);
		pros::lcd::print(0, "Current Reading: %f", imu.get_heading());
    }

    left_wheels.brake();
    right_wheels.brake();

	// Move forward
	left_wheels.tare_position();
	right_wheels.tare_position();

	left_wheels.move_relative(1500, 100);
	right_wheels.move_relative(1500, 100);

	while ( elapsed_time < timeout && ( fabs(left_wheels.get_position() - left_wheels.get_target_position()) > 10 ||
		fabs(right_wheels.get_position() - right_wheels.get_target_position()) > 10) ){
		pros::delay(10);
		elapsed_time += 10; // Increment elapsed time by 10 ms
	}
	elapsed_time = 0;

}

// Now try using the IMU to drive straight!
*/


void imb_autonomous() {
	IMU imu(IMU_PORT);        // Port 7
	Distance dist_sensor(6);  // Port 2 is already used by the right motor.

	left_wheels.set_brake_mode(E_MOTOR_BRAKE_BRAKE);
	right_wheels.set_brake_mode(E_MOTOR_BRAKE_BRAKE);
	left_wheels.set_encoder_units(E_MOTOR_ENCODER_DEGREES);
	right_wheels.set_encoder_units(E_MOTOR_ENCODER_DEGREES);
	left_wheels.brake();
	right_wheels.brake();

	const int timeout = 15000; // Maximum wait for each movement, in milliseconds
	const int two_meter_degrees = 1500; // Lesson example: adjust to actually travel 2 m!
	int elapsed_time = 0;

	// Calibrate before moving. Keep the robot still during calibration.
	if (imu.reset() == PROS_ERR) return;
	pros::delay(100);
	while (imu.is_calibrating() && elapsed_time < timeout) {
		pros::delay(10);
		elapsed_time += 10;
	}
	if (elapsed_time >= timeout || !std::isfinite(imu.get_rotation())) return;
	const double starting_angle = imu.get_rotation();
	double target_angle = starting_angle;

	// ------------------ 1) Drive until 1 m from the wall ------------------
	// Reset encoders so we can measure this part of the route for the return trip.
	left_wheels.tare_position();
	right_wheels.tare_position();
	elapsed_time = 0;

	while (elapsed_time < timeout) {
		const int distance = dist_sensor.get(); // Millimeters
		if (distance == PROS_ERR || distance <= 0 || distance >= 9999) {
			left_wheels.brake();
			right_wheels.brake();
			pros::lcd::set_text(0, "Check distance sensor");
			return;
		}
		if (distance <= 1000) break; // Reached 1 m from the wall
		left_wheels.move(50);
		right_wheels.move(50);
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout) return;
	pros::delay(200);

	// Save the distance traveled, expressed as average motor degrees.
	const double return_degrees =
		(left_wheels.get_position() + right_wheels.get_position()) / 2.0;
	if (!std::isfinite(return_degrees)) return;

	// ------------------ 2a) Turn right 90 degrees ------------------
	// get_rotation() keeps counting past 360 degrees, unlike get_heading().
	target_angle = starting_angle + 90;
	elapsed_time = 0;
	while (elapsed_time < timeout && imu.get_rotation() < target_angle - 2) {
		// Slow down near the target to reduce overshoot.
		int turn_power = 50;
		if (target_angle - imu.get_rotation() < 20) turn_power = 20;
		left_wheels.move(turn_power);
		right_wheels.move(-turn_power);
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout || !std::isfinite(imu.get_rotation())) return;
	pros::delay(200);

	// ------------------ 2b) Drive forward 2 m ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();
	left_wheels.move_relative(two_meter_degrees, 100);
	right_wheels.move_relative(two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout) return;
	pros::delay(200);

	// ------------------ 3) Reverse 2 m to the junction ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();
	left_wheels.move_relative(-two_meter_degrees, 100);
	right_wheels.move_relative(-two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout) return;
	pros::delay(200);

	// ------------------ 4a) Turn right 180 degrees (90 + 180 = 270 from the start) ------------------
	// get_rotation() keeps counting past 360 degrees, unlike get_heading().
	target_angle = starting_angle + 270;
	elapsed_time = 0;
	while (elapsed_time < timeout && imu.get_rotation() < target_angle - 2) {
		// Slow down near the target to reduce overshoot.
		int turn_power = 50;
		if (target_angle - imu.get_rotation() < 20) turn_power = 20;
		left_wheels.move(turn_power);
		right_wheels.move(-turn_power);
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout || !std::isfinite(imu.get_rotation())) return;
	pros::delay(200);

	// ------------------ 4b) Drive forward 2 m along the other arm ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();
	left_wheels.move_relative(two_meter_degrees, 100);
	right_wheels.move_relative(two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout) return;
	pros::delay(200);

	// ------------------ 5) Reverse 2 m to the junction ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();
	left_wheels.move_relative(-two_meter_degrees, 100);
	right_wheels.move_relative(-two_meter_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout) return;
	pros::delay(200);

	// ------------------ 6a) Turn right 90 degrees (270 + 90 = 360 from the start) ------------------
	// get_rotation() keeps counting past 360 degrees, unlike get_heading().
	target_angle = starting_angle + 360;
	elapsed_time = 0;
	while (elapsed_time < timeout && imu.get_rotation() < target_angle - 2) {
		// Slow down near the target to reduce overshoot.
		int turn_power = 50;
		if (target_angle - imu.get_rotation() < 20) turn_power = 20;
		left_wheels.move(turn_power);
		right_wheels.move(-turn_power);
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout || !std::isfinite(imu.get_rotation())) return;
	pros::delay(200);

	// ------------------ 6b) Drive back along the measured starting section ------------------
	left_wheels.tare_position();
	right_wheels.tare_position();
	left_wheels.move_relative(return_degrees, 100);
	right_wheels.move_relative(return_degrees, 100);

	elapsed_time = 0;
	while (elapsed_time < timeout &&
	       (std::fabs(left_wheels.get_target_position() - left_wheels.get_position()) > 10 ||
	        std::fabs(right_wheels.get_target_position() - right_wheels.get_position()) > 10)) {
		pros::delay(10);
		elapsed_time += 10;
	}
	left_wheels.brake();
	right_wheels.brake();
	if (elapsed_time >= timeout) return;
	pros::delay(200);

	pros::lcd::set_text(0, "T route complete");
}

// Enable only ONE routine at a time by commenting out the other two calls.
void autonomous() {
	// timebase_autonomous();
	// motor_encoding_autonomous();
	imb_autonomous();
}











/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {

	// Practice: Try using the code above to define the right wheels

	// Claw and arm definitions
	Motor claw (CLAW_PORT);
	Motor arm (ARM_PORT);
	arm.set_brake_mode(MOTOR_BRAKE_HOLD);

	// Controller definitions
	Controller master (CONTROLLER_MASTER);

	while (true) {
		// Finish the code so that the left stick controls the drive! (Tank drive)
		int power = master.get_analog(E_CONTROLLER_ANALOG_LEFT_Y);
		int turn = master.get_analog(E_CONTROLLER_ANALOG_RIGHT_X );

		//  Now try setting the left and right wheels to move based on the left and right analog sticks (Arcade Drive)
		// Think about the advantages and disadvantages of both

		// What input from the controller will control the turning?
		int left = power + turn;
		int right = power - turn;

		left_wheels.move(left);
		right_wheels.move(right);


		// Set the arm to move based on the left bumpers
		if (master.get_digital(DIGITAL_L1)) {
			arm.move_velocity(100);
		}
		else if (master.get_digital(DIGITAL_L2)) {
			arm.move_velocity(-100);
		}
		else {
			arm.move_velocity(0);
		}

		// Set the claw to move based on the right bumpers
		// Fill out the rest of the code using the example above for the claw!
		if (master.get_digital(DIGITAL_R1 )) {
			claw.move_velocity(100);
		}
		else if (master.get_digital(DIGITAL_R2 )) {
			claw.move_velocity(-100);
		}
		else {
			claw.move_velocity(0);
		}

		pros::delay(2);
	}
}
