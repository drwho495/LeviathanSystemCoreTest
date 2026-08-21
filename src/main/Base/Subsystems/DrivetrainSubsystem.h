#pragma once
#include "Subsystem.h"
#include "wpi/drive/MecanumDrive.hpp"
#include "wpi/hardware/imu/OnboardIMU.hpp"

namespace Base {
    enum class DrivetrainPolicy {
        TELEOP,
        AUTONOMOUS
    };

    enum class TeleopPerspectivePolicy {
        FIELD_RELATIVE,
        DRIVER_RELATIVE
    };

    class DrivetrainSubsystem : Subsystem {
        public:
            DrivetrainSubsystem();

            void update() override;

            void setDrivetrainPolicy(const DrivetrainPolicy& newPolicy) {
                drivetrainPolicy = newPolicy;
            };

            const DrivetrainPolicy& getDrivetrainPolicy() const {
                return drivetrainPolicy;
            };

            void setTeleopPerspectivePolicy(const TeleopPerspectivePolicy& newPolicy) {
                teleopPerspectivePolicy = newPolicy;
            };

            const TeleopPerspectivePolicy& getTeleopPerspectivePolicy() const {
                return teleopPerspectivePolicy;
            };

            const wpi::math::Rotation3d& getDrivetrainRotation() const {
                return drivetrainRotation;
            };

            const Eigen::Vector3d& getDrivetrainAcceleration() const {
                return accelerationVector;
            }

            void setDrivePowers(
                const double& xPower,
                const double& yPower,
                const double& headingPower
            );

        private:
            wpi::OnboardIMU imu {wpi::OnboardIMU::MountOrientation::FLAT};

			first::a301::A301 driveLF1 {HAL_CANBusMap::HAL_CAN_BUS_D0};
			// first::a301::A301 driveLF2 {HAL_CANBusMap::HAL_CAN_BUS_D1};
			
            first::a301::A301 driveLR1 {HAL_CANBusMap::HAL_CAN_BUS_D2};
			// first::a301::A301 driveLR2 {HAL_CANBusMap::HAL_CAN_BUS_D3};
			
            first::a301::A301 driveRF1 {HAL_CANBusMap::HAL_CAN_BUS_D4};
			// first::a301::A301 driveRF2 {HAL_CANBusMap::HAL_CAN_BUS_D5};
			
            first::a301::A301 driveRR1 {HAL_CANBusMap::HAL_CAN_BUS_D6};
			// first::a301::A301 driveRR2 {HAL_CANBusMap::HAL_CAN_BUS_D7};

            // std::function<void(double)> setPowerDriveLF = [this](const double& power) {
            //     driveLF1.SetThrottle(power);
            //     driveLF2.SetThrottle(power);
            // };

            // std::function<void(double)> setPowerDriveLR = [this](const double& power) {
            //     driveLR1.SetThrottle(power);
            //     driveLR2.SetThrottle(power);
            // };

            // std::function<void(double)> setPowerDriveRF = [this](const double& power) {
            //     driveRF1.SetThrottle(power);
            //     driveRF2.SetThrottle(power);
            // };

            // std::function<void(double)> setPowerDriveRR = [this](const double& power) {
            //     driveRR1.SetThrottle(power);
            //     driveRR2.SetThrottle(power);
            // };

            // wpi::MecanumDrive driveBase {
            //     setPowerDriveLF,
            //     setPowerDriveLR,
            //     setPowerDriveRF,
            //     setPowerDriveRR
            // };

            wpi::MecanumDrive driveBase {
                driveLF1,
                driveLR1,
                driveRF1,
                driveRR1
            };

            DrivetrainPolicy drivetrainPolicy = DrivetrainPolicy::TELEOP;
            TeleopPerspectivePolicy teleopPerspectivePolicy = TeleopPerspectivePolicy::FIELD_RELATIVE;

            double teleopXPower = 0;
            double teleopYPower = 0;
            double teleopHeadingPower = 0;

            wpi::math::Rotation3d drivetrainRotation;
            Eigen::Vector3d accelerationVector;
    };
};