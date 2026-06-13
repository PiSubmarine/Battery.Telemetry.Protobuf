#include "PiSubmarine/Battery/Telemetry/Protobuf/Deserializer.h"

#include <chrono>

#include "Battery.pb.h"
#include "PiSubmarine/Battery/Telemetry/Protobuf/ErrorCode.h"
#include "PiSubmarine/Error/Api/MakeError.h"

namespace PiSubmarine::Battery::Telemetry::Protobuf
{
    namespace
    {
        [[nodiscard]] Error::Api::Error MakeBatteryTelemetryError(
            const Error::Api::ErrorCondition condition,
            const ErrorCode code)
        {
            return Error::Api::MakeError(condition, make_error_code(code));
        }
    }

    Deserializer::Deserializer(const ::PiSubmarine::Telemetry::Api::IRawSource& rawSource)
        : m_RawSource(rawSource)
    {
    }

    Error::Api::Result<Api::State> Deserializer::GetState() const
    {
        const auto rawResult = m_RawSource.GetRaw();
        if (!rawResult.has_value())
        {
            return std::unexpected(rawResult.error());
        }

        ::pisubmarine::battery::telemetry::protobuf::State protoState;
        if (!protoState.ParseFromArray(reinterpret_cast<const char*>(rawResult->data()), static_cast<int>(rawResult->size())))
        {
            return std::unexpected(MakeBatteryTelemetryError(
                Error::Api::ErrorCondition::ContractError,
                ErrorCode::DeserializationFailed));
        }

        Api::State state{};
        try
        {
            state = Api::State{
                .PackVoltage = Volts{protoState.pack_voltage()},
                .ChargerVoltage = Volts{protoState.charger_voltage()},
                .PackCurrent = Amperes{protoState.pack_current()},
                .ChargerCurrent = Amperes{protoState.charger_current()},
                .ChargerTemperature = Celsius{protoState.charger_temperature()},
                .PackTemperature = Celsius{protoState.pack_temperature()},
                .MonitorTemperature = Celsius{protoState.monitor_temperature()},
                .RemainingCapacity = AmpereHours{protoState.remaining_capacity()},
                .StateOfCharge = NormalizedFraction{protoState.state_of_charge()}};
        }
        catch (...)
        {
            return std::unexpected(MakeBatteryTelemetryError(
                Error::Api::ErrorCondition::ContractError,
                ErrorCode::InvalidPayload));
        }

        if (protoState.has_time_to_full_milliseconds())
        {
            state.TimeToFull = std::chrono::milliseconds{protoState.time_to_full_milliseconds()};
        }

        if (protoState.has_time_to_empty_milliseconds())
        {
            state.TimeToEmpty = std::chrono::milliseconds{protoState.time_to_empty_milliseconds()};
        }

        return state;
    }
}
