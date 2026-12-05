#include "IntakeSubsystem.h"
#include "Base/Utils/Math.hpp"

namespace Base {
    IntakeSubsystem::IntakeSubsystem() {
        clawMotor.SetInverted(true);
        clawMotor.SetAbsoluteEncoderRangeOffset(0);
    }

    void IntakeSubsystem::update() {
        clawMotor.SetAbsolutePositionWithSpeed(
            Utils::Math::degreesToRotations(clawAngle) + Utils::Math::degreesToOffset(Constants::CLAW_OFFSET),
            255
        );        
    }

    void IntakeSubsystem::setClawAngle(double newPosition) {
        clawPosition = ClawPosition::CUSTOM;

        clawAngle = newPosition;
    }

    void IntakeSubsystem::openClaw() {
        clawPosition = ClawPosition::OPEN;

        clawAngle = Constants::CLAW_OPEN_POSITION;
    }

    void IntakeSubsystem::closeClaw() {
        clawPosition = ClawPosition::CLOSE;

        clawAngle = Constants::CLAW_CLOSE_POSITION;
    }

    void IntakeSubsystem::toggleClaw() {
        if (clawPosition == ClawPosition::OPEN) {
            closeClaw();
        } else {
            openClaw();
        }
    }
} 