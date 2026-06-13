#include <gtest/gtest.h>

#include "PiSubmarine/Battery/Telemetry/Protobuf/ErrorCode.h"

namespace PiSubmarine::Battery::Telemetry::Protobuf
{
    TEST(ErrorCodeTest, ConvertsToErrorCode)
    {
        const auto errorCode = make_error_code(ErrorCode::SerializationFailed);

        EXPECT_EQ(errorCode.value(), static_cast<int>(ErrorCode::SerializationFailed));
        EXPECT_STREQ(errorCode.category().name(), "PiSubmarine.Battery.Telemetry.Protobuf");
    }
}
