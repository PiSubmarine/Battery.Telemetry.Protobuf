#include "PiSubmarine/Battery/Telemetry/Protobuf/Serializer.h"

#include <string>

#include "Battery.pb.h"
#include "PiSubmarine/Battery/Telemetry/Protobuf/ErrorCode.h"
#include "PiSubmarine/Error/Api/MakeError.h"

namespace PiSubmarine::Battery::Telemetry::Protobuf
{
    Serializer::Serializer(const Api::IProvider& provider)
        : m_Provider(provider)
    {
    }

    Error::Api::Result<std::vector<std::byte>> Serializer::GetRaw() const
    {
        const auto stateResult = m_Provider.GetState();
        if (!stateResult.has_value())
        {
            return std::unexpected(stateResult.error());
        }

        ::pisubmarine::battery::telemetry::protobuf::State protoState;
        protoState.set_pack_voltage(stateResult->PackVoltage.Value);
        protoState.set_charger_voltage(stateResult->ChargerVoltage.Value);
        protoState.set_pack_current(stateResult->PackCurrent.Value);
        protoState.set_charger_current(stateResult->ChargerCurrent.Value);
        protoState.set_charger_temperature(stateResult->ChargerTemperature.Value);
        protoState.set_pack_temperature(stateResult->PackTemperature.Value);
        protoState.set_monitor_temperature(stateResult->MonitorTemperature.Value);
        protoState.set_remaining_capacity(stateResult->RemainingCapacity.Value);
        protoState.set_state_of_charge(static_cast<double>(stateResult->StateOfCharge));

        if (stateResult->TimeToFull.has_value())
        {
            protoState.set_time_to_full_milliseconds(stateResult->TimeToFull->count());
        }

        if (stateResult->TimeToEmpty.has_value())
        {
            protoState.set_time_to_empty_milliseconds(stateResult->TimeToEmpty->count());
        }

        std::string serialized;
        if (!protoState.SerializeToString(&serialized))
        {
            return std::unexpected(Error::Api::MakeError(
                Error::Api::ErrorCondition::DeviceError,
                make_error_code(ErrorCode::SerializationFailed)));
        }

        std::vector<std::byte> bytes;
        bytes.reserve(serialized.size());
        for (const char character : serialized)
        {
            bytes.push_back(static_cast<std::byte>(character));
        }

        return bytes;
    }
}
