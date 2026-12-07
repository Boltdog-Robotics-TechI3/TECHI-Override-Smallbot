// chat ;-;
#include "main.h"
#pragma once

inline const double wheelDiameter = 2.75;
inline const double trackWidth = 12.5;
inline const double gearRatio = 1;

// Drivetrain
inline pros::Controller controller(pros::E_CONTROLLER_MASTER);
inline pros::MotorGroup frontLeftDrive({2, -1});
inline pros::MotorGroup frontRightDrive({10, -9}); 
inline pros::MotorGroup backLeftDrive({11, -12});
inline pros::MotorGroup backRightDrive({20, -19});

inline XDrivetrain drivetrain(&frontLeftDrive, &frontRightDrive, &backLeftDrive, &backRightDrive, wheelDiameter, trackWidth, gearRatio);

inline pros::IMU imu(14);

inline TrackingWheel leftTrackingWheel (13,1,1,WheelPosition::VERTICAL); // need to fix and change

inline TrackingWheel rightTrackingWheel (18,1,1,WheelPosition::VERTICAL); // need to fix and change

inline OdomSensors odometry(&leftTrackingWheel, &rightTrackingWheel,&imu);

inline PIDController Lateral(6, 0.015, 5);
inline PIDController Turn(70, .2, 0);

inline XChassis chassis(&drivetrain, &odometry ,&Lateral, &Turn);

// Intake
inline pros::Motor intake(5);
inline pros::adi::Pneumatics intakeLift('A', false);

// Elevator
inline pros::MotorGroup elevator_mg({-18, 17});

// Wrist
inline pros::Motor wristLeft(15);
inline pros::Motor wristRight(-14);