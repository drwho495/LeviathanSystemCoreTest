#include "RobotManager.h"

namespace Base {
    RobotManager::RobotManager() = default;

    void RobotManager::setTeleopDrivePowers(double xPower, double yPower, double headingPower) {
        if (drivetrain.getDrivetrainPolicy() != DrivetrainPolicy::TELEOP) {
            drivetrain.setDrivetrainPolicy(DrivetrainPolicy::TELEOP);
        }
        
        drivetrain.setDrivePowers(xPower, yPower, headingPower);
    }

    void RobotManager::update() {
        drivetrain.update();
    }
}