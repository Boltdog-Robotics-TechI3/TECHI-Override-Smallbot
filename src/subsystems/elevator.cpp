#include "main.h"

ElevatorState elevatorState = ElevatorState::EL_IDLE;

//Expressed in motor encoder units
double const elevatorBottomHeight = 0, elevatorHandoffHeight = 0, elevatorTopHeight = 3200; //3350 maybe //Update        <<<<<<<<<<<<<<
double scoringElevatorHeight = 0, targetHeight;

PIDController elevatorPID(1, 0, 0); //Update PID values               <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<

pros::Task elevatorStateMachine = pros::Task([]() {
    while(1){
        //Set targetHeight here. Write only
        switch (elevatorState)
        {
            case EL_IDLE:
                //Go to bottom and hold
                ///targetHeight = elevatorBottomHeight;
                break;
            case EL_SCORING:
                //Go to score height and hold
                targetHeight = scoringElevatorHeight;
                break;
            case EL_HANDOFF:
                //Go to handoff height and hold
                targetHeight = elevatorHandoffHeight;
                break;
            case MANUAL:
                //Override height
                targetHeight += 1 * controller.get_analog(ANALOG_LEFT_Y); //Tune      <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
                std::clamp(targetHeight, elevatorBottomHeight, elevatorTopHeight);
                break;
        }

        pros::delay(20);
    }
});

//Start elevaotor at bottom height
void elevatorInit() { elevatorState = ElevatorState::EL_IDLE; }

void elevatorPeriodic()
{
    //Remember to update offset values later                 <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
    if (controller.get_digital(DIGITAL_UP)) { scoringElevatorHeight += 10; }
    if (controller.get_digital(DIGITAL_DOWN)) { scoringElevatorHeight -= 10; }
    
    if (controller.get_digital(DIGITAL_LEFT)) { scoringElevatorHeight = 3000; }
    if (controller.get_digital(DIGITAL_RIGHT)) { scoringElevatorHeight = 200; }


    targetHeight = scoringElevatorHeight;

    //targetHeight read only
    //Does this comparison have an error range?                     <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
    double position = elevator_mg.get_position();

    int rats = std::clamp(int(elevatorPID.calculate(position, targetHeight)), -127, 127) + 10;

    std::cout << scoringElevatorHeight << "   " << targetHeight << "   " << position << "   " << rats << std::endl;

    if (position != targetHeight) { elevator_mg.move(rats); }
}

void setElevatorState(ElevatorState state) { elevatorState = state; }

ElevatorState getElevatorState() { return elevatorState; }