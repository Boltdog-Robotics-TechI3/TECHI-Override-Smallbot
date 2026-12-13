#include "main.h"
#include <cmath>

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	chassis.reset();
	initializeScreen();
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
 * Ru ns the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	chassis.startTracking();
	chassis.setPose(0, 0, 0);
	
	
	chassis.moveToPose({.targetPose={0, 30, 0}, .timeout=5000, .maxMoveSpeed = 80});
	controller.set_text(0, 0, chassis.getPose().to_string());
	//Moves forward and then barrels back till timeout. Speed does not affect
	chassis.moveToPose({.targetPose={0, 0, 0}, .timeout=5000, .maxMoveSpeed = 80});
	//controller.set_text(0, 0, chassis.getPose().to_string());
	//chassis.turnToAngle({.targetAngle=180, .timeout=5000});
	chassis.turnToAngle({.targetAngle=180, .timeout=5000, .maxTurnSpeed=127});
	chassis.moveToPose({.targetPose={0, 30, 0}, .timeout=5000000, .maxMoveSpeed = 127, .maxTurnSpeed = 127});
	controller.set_text(0, 0, chassis.getPose().to_string());
	// chassis.moveToPose({.targetPose={0, -30, 0}, .timeout=5000, .maxMoveSpeed = 127});
	// chassis.moveToPose({.targetPose={-35, 0, 0}, .timeout=5000, .maxMoveSpeed = 127});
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
	int leftX;
	int leftY;
	int rightX;
	chassis.startTracking();
	while (true) {
		if (controller.get_digital_new_press(DIGITAL_A))
		{
			autonomous();
		}
		if (controller.get_digital_new_press(DIGITAL_B))
		{
			imu.tare();
		}

		leftX = controller.get_analog(ANALOG_LEFT_X);
		leftY = controller.get_analog(ANALOG_LEFT_Y);
		rightX = controller.get_analog(ANALOG_RIGHT_X);

		chassis.fieldCentricDrive(leftX, leftY, rightX);

		controller.set_text(0, 0, chassis.getPose().to_string());
		// controller.set_text(0, 0, "V: " + std::to_string(verticalTrackingWheel.getDistance()) + " H: " + std::to_string(horizontalTrackingWheel.getDistance()));
		//intakePeriodic();
		// elevatorPeriodic();
		//wristPeriodic();

		/*if (controller.get_digital(DIGITAL_R2)){
			elevator_mg.move(40);
		}

		else if(controller.get_digital(DIGITAL_R1)) {
			elevator_mg.move(-40);
		}
		else {elevator_mg.move(0);}*/

		pros::delay(20);                               // Run for 20 ms then update
	}
}
