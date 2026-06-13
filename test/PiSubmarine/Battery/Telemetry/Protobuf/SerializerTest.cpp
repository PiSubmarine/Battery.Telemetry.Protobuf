#include <chrono>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "PiSubmarine/Battery/Telemetry/Api/IProvider.h"
#include "PiSubmarine/Battery/Telemetry/Protobuf/Deserializer.h"
#include "PiSubmarine/Battery/Telemetry/Protobuf/Serializer.h"
#include "PiSubmarine/Telemetry/Api/IRawSourceMock.h"

namespace PiSubmarine::Battery::Telemetry::Protobuf
{
    class ProviderMock final : public Api::IProvider
    {
    public:
        MOCK_METHOD((Error::Api::Result<Api::State>), GetState, (), (const, override));
    };

    TEST(SerializerTest, RoundTripsBatteryState)
    {
        ProviderMock providerMock;
        const Api::State expectedState{
            .PackVoltage = Volts{14.7},
            .ChargerVoltage = Volts{16.8},
            .PackCurrent = Amperes{3.2},
            .ChargerCurrent = Amperes{1.5},
            .ChargerTemperature = Celsius{32.0},
            .PackTemperature = Celsius{28.0},
            .MonitorTemperature = Celsius{29.5},
            .RemainingCapacity = AmpereHours{5.25},
            .StateOfCharge = NormalizedFraction{0.62},
            .TimeToFull = std::chrono::milliseconds{123000},
            .TimeToEmpty = std::chrono::milliseconds{456000}};

        EXPECT_CALL(providerMock, GetState())
            .WillOnce(testing::Return(Error::Api::Result<Api::State>(expectedState)));

        Serializer serializer(providerMock);
        const auto rawResult = serializer.GetRaw();

        ASSERT_TRUE(rawResult.has_value());
        EXPECT_FALSE(rawResult->empty());

        ::PiSubmarine::Telemetry::Api::IRawSourceMock rawSourceMock;
        EXPECT_CALL(rawSourceMock, GetRaw())
            .WillOnce(testing::Return(Error::Api::Result<std::vector<std::byte>>(*rawResult)));

        Deserializer deserializer(rawSourceMock);
        const auto stateResult = deserializer.GetState();

        ASSERT_TRUE(stateResult.has_value());
        EXPECT_EQ(*stateResult, expectedState);
    }
}
