include("${_build_cmake_local}")

set(protobuf_MODULE_COMPATIBLE TRUE)
find_package(Protobuf CONFIG REQUIRED)

set(BATTERY_TELEMETRY_PROTO "${CMAKE_CURRENT_SOURCE_DIR}/PiSubmarine/Battery/Telemetry/Protobuf/Battery.proto")
protobuf_generate_cpp(BATTERY_TELEMETRY_PROTO_SRCS BATTERY_TELEMETRY_PROTO_HDRS "${BATTERY_TELEMETRY_PROTO}")

message("Adding library: ${PISUBMARINE_MODULE_NAME}")
add_library(${PISUBMARINE_MODULE_NAME}
        PiSubmarine/Battery/Telemetry/Protobuf/Deserializer.cpp
        PiSubmarine/Battery/Telemetry/Protobuf/ErrorCode.cpp
        PiSubmarine/Battery/Telemetry/Protobuf/Serializer.cpp
        "../public/PiSubmarine/Battery/Telemetry/Protobuf/Deserializer.h"
        "../public/PiSubmarine/Battery/Telemetry/Protobuf/ErrorCode.h"
        "../public/PiSubmarine/Battery/Telemetry/Protobuf/Serializer.h"
        ${BATTERY_TELEMETRY_PROTO_SRCS}
        ${BATTERY_TELEMETRY_PROTO_HDRS})
target_include_directories(${PISUBMARINE_MODULE_NAME} PUBLIC "../public" PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
PiSubmarineInitTarget(${PISUBMARINE_MODULE_NAME})

PiSubmarineAddDependency("https://github.com/PiSubmarine/Battery.Telemetry.Api.git" "")
target_link_libraries(${PISUBMARINE_MODULE_NAME} PUBLIC PiSubmarine.Battery.Telemetry.Api)

PiSubmarineAddDependency("https://github.com/PiSubmarine/Telemetry.Api.git" "")
target_link_libraries(${PISUBMARINE_MODULE_NAME} PUBLIC PiSubmarine.Telemetry.Api)

target_link_libraries(${PISUBMARINE_MODULE_NAME} PRIVATE protobuf::libprotobuf)
