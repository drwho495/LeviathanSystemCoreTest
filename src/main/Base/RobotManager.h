#pragma once
#include "Subsystems/DrivetrainSubsystem.h"
#include "wpi/driverstation/Gamepad.hpp"

namespace Base {
    class RobotManager {
        public:
            RobotManager();

            void update();

            void setTeleopDrivePowers(double xPower, double yPower, double headingPower);

            const wpi::math::Rotation3d& getDrivetrainRotation() const {
                return drivetrain.getDrivetrainRotation();
            };

            const Eigen::Vector3d& getDrivetrainAcceleration() const {
                return drivetrain.getDrivetrainAcceleration();
            }

        private:
            DrivetrainSubsystem drivetrain;
    };
};