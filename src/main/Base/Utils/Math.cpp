#include "Math.hpp"

namespace Base {
    namespace Utils {
        namespace Math {
            double degreesToRotations(double degrees) {
                return (degrees / 360.0) - 0.5;
            }

            double degreesToOffset(double degrees) {
                return degrees / 360.0;
            }

            double rotationsToDegrees(double rotations) {
                return rotations * 360.0;
            }
        }
    }
}