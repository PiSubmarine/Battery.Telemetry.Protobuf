# Battery.Telemetry.Protobuf

`PiSubmarine.Battery.Telemetry.Protobuf` adapts `Battery.Telemetry.Api` to and
from raw protobuf payloads.

- `Serializer` implements `Telemetry.Api::IRawSource` by querying a local
  `Battery::Telemetry::Api::IProvider`
- `Deserializer` implements `Battery::Telemetry::Api::IProvider` by reading
  bytes from a `Telemetry.Api::IRawSource`
