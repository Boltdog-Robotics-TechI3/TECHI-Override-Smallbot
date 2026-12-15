#include "main.h"

void matchMidParkAuton() {    
	chassis.setPose(-5, 65, 0);
	chassis.startTracking();

	//score preload on alliance goal
	chassis.moveToPose({.targetPose={-24, 60, 0}, .timeout=1000, .maxMoveSpeed = 60});
	chassis.moveToPose({.targetPose={-24, 55, 0}, .timeout=5000, .maxMoveSpeed = 60});

	//grab wall stack 1
	chassis.moveToPose({.targetPose={-24, 63, 0}, .timeout=5000, .maxMoveSpeed = 60});

	// back to alliance goal
	chassis.moveToPose({.targetPose={-36, 52, 90}, .timeout=1000, .maxMoveSpeed = 60});
	chassis.moveToPose({.targetPose={-31, 48, 90}, .timeout=5000, .maxMoveSpeed = 60});

	// to stack behind
	chassis.moveToPose({.targetPose={-40, 48, 90}, .timeout=5000, .maxMoveSpeed = 60});

	// back to alliance goal
	chassis.moveToPose({.targetPose={-33, 32, 180}, .timeout=1000, .maxMoveSpeed = 60});
	chassis.moveToPose({.targetPose={-24, 40, 180}, .timeout=5000, .maxMoveSpeed = 60});

	// to stack behind
	chassis.moveToPose({.targetPose={-24, 30, 180}, .timeout=5000, .maxMoveSpeed = 60});

	// back to alliance goal
	chassis.moveToPose({.targetPose={-24, 40, 180}, .timeout=5000, .maxMoveSpeed = 60});
	chassis.setPose(-24, 41.5, 180);

	// to ground pin
	chassis.moveToPose({.targetPose={10, 24, -90}, .timeout=5000, .maxMoveSpeed = 60});

	// score on neutral goal
	// pros::delay(5000);
	chassis.moveToPose({.targetPose={9, 44, 90}, .timeout=3000, .maxMoveSpeed = 60, .maxTurnSpeed=80});	
	chassis.moveToPose({.targetPose={17, 48, 90}, .timeout=3000, .maxMoveSpeed = 60});
	chassis.setPose(16.5, 48, 90);

	// to wall stack
	chassis.moveToPose({.targetPose={12, 55, 30}, .timeout=1000, .smallErrorTimeout=500, .largeErrorTimeout=800, .maxMoveSpeed = 60, .maxTurnSpeed=60});
	chassis.moveToPose({.targetPose={24, 63, -10}, .timeout=2000, .maxMoveSpeed = 60});

	// back to neutral goal
	chassis.moveToPose({.targetPose={9, 55, 30}, .timeout=1000, .smallErrorTimeout=500, .largeErrorTimeout=800, .maxMoveSpeed = 60, .maxTurnSpeed=80});
	chassis.moveToPose({.targetPose={16, 48, 90}, .timeout=2000, .maxMoveSpeed = 60});

	// Rush mid
	chassis.moveToPose({.targetPose={0, 10, 90}, .timeout=2000, .smallErrorTimeout=500, .largeErrorTimeout=800, .maxMoveSpeed = 100, .smallMoveErrorRange = 2, .largeMoveErrorRange = 3});
	// chassis.moveToPose({.targetPose={8, 0, 90}, .timeout=1000, .maxMoveSpeed = 60});
}

void matchLoadCyclesAuton() {
    
	chassis.setPose(-65, -5, 90);
	chassis.startTracking();

	// score preload on neutral goal
	chassis.moveToPose({.targetPose={-60, -24, 90}, .timeout=1000, .smallErrorTimeout=500, .largeErrorTimeout=800, .maxMoveSpeed = 60, .smallMoveErrorRange = 2, .largeMoveErrorRange = 3});
	chassis.moveToPose({.targetPose={-54, -24, 90}, .timeout=5000, .maxMoveSpeed = 60});

    // grab wall stack
 	chassis.moveToPose({.targetPose={-63, -24, 90}, .timeout=5000, .maxMoveSpeed = 60});   

    // score on neutral goal
	chassis.moveToPose({.targetPose={-54, -24, 90}, .timeout=5000, .maxMoveSpeed = 60});
    chassis.setPose(-55.5, -24, 90);

    // grab grounded pin
    chassis.moveToPose({.targetPose={-60, -46, -110}, .timeout=5000, .maxMoveSpeed = 40, .maxTurnSpeed = 40});   

    // move to and score on alliance goal
    chassis.moveToPose({.targetPose={-57, 24, 90}, .timeout=5000, .smallErrorTimeout=500, .largeErrorTimeout=800, .maxMoveSpeed = 60, .smallMoveErrorRange = 2, .largeMoveErrorRange = 3, .maxTurnSpeed=20});
	chassis.moveToPose({.targetPose={-53, 24, 90}, .timeout=5000, .maxMoveSpeed = 60});
	chassis.setPose(-55.5, 24, 90);

    // grab wall stack 2
    chassis.moveToPose({.targetPose={-63, 24, 90}, .timeout=5000, .maxMoveSpeed = 60});  
    
    // score on alliance goal
	// controller.set_text(0, 0, chassis.getPose().to_string());
	pros::delay(200);
    chassis.moveToPose({.targetPose={-54, 24, 90}, .timeout=5000, .maxMoveSpeed = 60});
	// controller.set_text(0, 0, chassis.getPose().to_string());
	// pros::delay(5000);

    // load station cycles
	while (true) {
		chassis.moveToPose({.targetPose={-56, 60, 0}, .timeout=5000, .maxMoveSpeed = 60});
		chassis.moveToPose({.targetPose={-48, 30, 0}, .timeout=5000, .maxMoveSpeed = 60});
		chassis.setPose(-48, 31.5, 0);
	}
}
