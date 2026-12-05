#pragma once
#include "Subsystem.h"
#include "wpi/hal/CANBusMap.h"
#include "Base/Constants.hpp"

namespace Base {
	enum class ClawPosition : uint8_t {
		OPEN,
		CLOSE,
		CUSTOM,
	};

	class IntakeSubsystem : Subsystem {
		public:
			IntakeSubsystem();

			void update() override;

			void setClawAngle(double newPosition);
			void openClaw();
			void closeClaw();
			void toggleClaw();

		private:
			first::a301::A301 clawMotor {HAL_CANBusMap::HAL_CAN_BUS_D9};
			// first::a301::A301 intakeMotor2 {HAL_CANBusMap::HAL_CAN_BUS_D5};
	
			double clawAngle = Constants::CLAW_OPEN_POSITION;
			ClawPosition clawPosition = ClawPosition::OPEN;
	};
};