// chat ;-;
#include "main.h"
#pragma once

inline const double wheelDiameter = 2.75;
inline const double trackWidth = 12.5;
inline const double gearRatio = 1;

// Drivetrain
inline pros::Controller controller(pros::E_CONTROLLER_MASTER);
inline pros::MotorGroup frontLeftDrive({2, -1});
inline pros::MotorGroup frontRightDrive({-10, 9}); 
inline pros::MotorGroup backLeftDrive({-11, 12});
inline pros::MotorGroup backRightDrive({-20,19});

inline XDrivetrain drivetrain(&frontLeftDrive, &frontRightDrive, &backLeftDrive, &backRightDrive, wheelDiameter, trackWidth, gearRatio);

inline pros::IMU imu(14);

inline TrackingWheel horizontalTrackingWheel(13, 2.08, -3.336, WheelPosition::HORIZONTAL); // need to fix and change

inline TrackingWheel verticalTrackingWheel(18, 2.08, -3.356, WheelPosition::VERTICAL); // need to fix and change

inline OdomSensors odometry(&verticalTrackingWheel, &horizontalTrackingWheel,&imu);

inline PIDController Lateral(10, 0.00015, 0);
inline PIDController Turn(100, 0, 0);

inline XChassis chassis(&drivetrain, &odometry, &Lateral, &Turn);

// Intake
inline pros::Motor intake(5);
inline pros::adi::Pneumatics intakeLift('A', false);

// Elevator
inline pros::MotorGroup elevator_mg({-18, 17});

// Wrist
inline pros::Motor wristLeft(15);
inline pros::Motor wristRight(-14);