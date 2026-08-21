#include "DrivetrainSubsystem.h"
#include <iostream>

namespace Base {
    DrivetrainSubsystem::DrivetrainSubsystem() {
        driveRF1.SetInverted(true);
        driveRR1.SetInverted(false);
        driveLF1.SetInverted(false);
        driveLR1.SetInverted(true);

        // setDriveRF = [this](double power) {
        //     this->driveRF1.SetThrottle(power);
        // };
    }

    void DrivetrainSubsystem::setDrivePowers(double xPower, double yPower, double headingPower) {
        if (drivetrainPolicy == DrivetrainPolicy::TELEOP) {
            teleopXPower = xPower;
            teleopYPower = yPower;
            teleopHeadingPower = headingPower;
        }
    }

    void DrivetrainSubsystem::update() {
        imuValue = imu.GetYaw();

        if (drivetrainPolicy == DrivetrainPolicy::TELEOP) {
            if (teleopPerspectivePolicy == TeleopPerspectivePolicy::DRIVER_RELATIVE) {
                driveBase.DriveCartesian(
                    teleopXPower,
                    teleopYPower,
                    teleopHeadingPower
                );
            } else if (teleopPerspectivePolicy == TeleopPerspectivePolicy::FIELD_RELATIVE) {
                driveBase.DriveCartesian(
                    teleopXPower,
                    teleopYPower,
                    teleopHeadingPower,
                    imuValue
                );
            }
        }
    }
}