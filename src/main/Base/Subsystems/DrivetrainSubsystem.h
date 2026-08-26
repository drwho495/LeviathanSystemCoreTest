#pragma once
#include "Subsystem.h"
#include <functional>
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

            void resetYaw();

            void setDrivetrainPolicy(DrivetrainPolicy newPolicy) {
                drivetrainPolicy = newPolicy;
            };

            DrivetrainPolicy getDrivetrainPolicy() {
                return drivetrainPolicy;
            };

            void setTeleopPerspectivePolicy(TeleopPerspectivePolicy newPolicy) {
                teleopPerspectivePolicy = newPolicy;
            };

            TeleopPerspectivePolicy getTeleopPerspectivePolicy() {
                return teleopPerspectivePolicy;
            };

            void setDrivePowers(double xPower, double yPower, double headingPower);
        private:
            wpi::OnboardIMU imu {wpi::OnboardIMU::MountOrientation::LANDSCAPE};

			first::a301::A301 driveRF1 {HAL_CANBusMap::HAL_CAN_BUS_D4};
			first::a301::A301 driveRF2 {HAL_CANBusMap::HAL_CAN_BUS_D5};

			first::a301::A301 driveRR1 {HAL_CANBusMap::HAL_CAN_BUS_D6};
			first::a301::A301 driveRR2 {HAL_CANBusMap::HAL_CAN_BUS_D7};

			first::a301::A301 driveLF1 {HAL_CANBusMap::HAL_CAN_BUS_D0};
			first::a301::A301 driveLF2 {HAL_CANBusMap::HAL_CAN_BUS_D1};

			first::a301::A301 driveLR1 {HAL_CANBusMap::HAL_CAN_BUS_D2};
			first::a301::A301 driveLR2 {HAL_CANBusMap::HAL_CAN_BUS_D3};

            std::function<void(double)> setPowerDriveLF = [this](double power) {
                driveLF1.SetThrottle(power);
                driveLF2.SetThrottle(power);
            };

            std::function<void(double)> setPowerDriveLR = [this](double power) {
                driveLR1.SetThrottle(power);
                driveLR2.SetThrottle(power);
            };

            std::function<void(double)> setPowerDriveRF = [this](double power) {
                driveRF1.SetThrottle(power);
                driveRF2.SetThrottle(power);
            };

            std::function<void(double)> setPowerDriveRR = [this](double power) {
                driveRR1.SetThrottle(power);
                driveRR2.SetThrottle(power);
            };

            wpi::MecanumDrive driveBase {
                setPowerDriveLF,
                setPowerDriveLR,
                setPowerDriveRF,
                setPowerDriveRR
            };

            DrivetrainPolicy drivetrainPolicy = DrivetrainPolicy::TELEOP;
            TeleopPerspectivePolicy teleopPerspectivePolicy = TeleopPerspectivePolicy::FIELD_RELATIVE;

            double teleopXPower = 0;
            double teleopYPower = 0;
            double teleopHeadingPower = 0;

            wpi::math::Rotation2d imuValue;
    };
};