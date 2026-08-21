#include "DrivetrainSubsystem.h"
#include <iostream>

namespace Base {
    DrivetrainSubsystem::DrivetrainSubsystem() {
        driveLF1.SetInverted(false);
        driveLR1.SetInverted(true);
        driveRF1.SetInverted(true);
        driveRR1.SetInverted(false);

        // driveLF2.SetInverted(driveLF1.GetInverted());
        // driveLR2.SetInverted(driveLR1.GetInverted());
        // driveRF2.SetInverted(driveRF1.GetInverted());
        // driveRR2.SetInverted(driveRR1.GetInverted());
    }

    void DrivetrainSubsystem::setDrivePowers(
        const double& xPower,
        const double& yPower,
        const double& headingPower
    )
    {
        // if (drivetrainPolicy == DrivetrainPolicy::TELEOP) {
            teleopXPower = xPower;
            teleopYPower = yPower;
            teleopHeadingPower = headingPower;
        // }
    }

    void DrivetrainSubsystem::update() {
        drivetrainRotation = imu.GetRotation3d();
        
        accelerationVector.x() = imu.GetAccelX().value();
        accelerationVector.y() = imu.GetAccelY().value();
        accelerationVector.z() = imu.GetAccelZ().value();

        // if (drivetrainPolicy == DrivetrainPolicy::TELEOP) {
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
                    drivetrainRotation.Z()
                );
            }
        // }
    }
}
