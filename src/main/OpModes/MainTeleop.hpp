// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Base/RobotManager.h"
#include "wpi/opmode/PeriodicOpMode.hpp"
#include "wpi/driverstation/Gamepad.hpp"

namespace OpModes {
	class MainTeleop : public wpi::PeriodicOpMode {
		public:
			~MainTeleop() override;

			void Start() override;
			void Periodic() override;
			void End() override;
		private:
			Base::RobotManager robot;
            wpi::Gamepad gamepad1 {0};
	};
};