#include "DrivetrainSubsystem.h"
#include <iostream>

namespace Base {
    DrivetrainSubsystem::DrivetrainSubsystem() {
        driveRF1.SetInverted(true);
        driveRR1.SetInverted(true);
        driveLF1.SetInverted(false);
        driveLR1.SetInverted(false);

        driveLF2.SetInverted(driveLF1.GetInverted());
        driveLR2.SetInverted(driveLR1.GetInverted());
        driveRF2.SetInverted(driveRF1.GetInverted());
        driveRR2.SetInverted(driveRR1.GetInverted());
    }

    void DrivetrainSubsystem::resetYaw() {
        imu.ResetYaw();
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
                    -teleopHeadingPower,
                    90_deg
                );
            } else if (teleopPerspectivePolicy == TeleopPerspectivePolicy::FIELD_RELATIVE) {
                driveBase.DriveCartesian(
                    teleopXPower,
                    teleopYPower,
                    -teleopHeadingPower,
                    (imuValue.RotateBy(-90_deg) * -1)
                );
            }
        }
    }
}