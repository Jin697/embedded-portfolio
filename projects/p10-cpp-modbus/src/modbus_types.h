#pragma once
#include <cstdint>
#include <array>
#include <vector>

namespace modbus {

// 功能码
enum FunctionCode : uint8_t {
    READ_COILS            = 0x01,
    READ_DISCRETE_INPUTS  = 0x02,
    READ_HOLDING_REGS     = 0x03,
    READ_INPUT_REGS       = 0x04,
    WRITE_SINGLE_COIL     = 0x05,
    WRITE_SINGLE_REG      = 0x06,
    WRITE_MULTI_COILS     = 0x0F,
    WRITE_MULTI_REGS      = 0x10,
};

// 异常码
enum ExceptionCode : uint8_t {
    ILLEGAL_FUNCTION       = 0x01,
    ILLEGAL_DATA_ADDR      = 0x02,
    ILLEGAL_DATA_VALUE     = 0x03,
    SLAVE_DEVICE_FAILURE   = 0x04,
};

// ADU (Application Data Unit) — 从站地址 + PDU + CRC
struct Adu {
    uint8_t                slave_addr;
    FunctionCode           func;
    std::vector<uint8_t>   data;  // PDU body
    bool                   is_exception = false;
    ExceptionCode          exception;
};

// 从站内存模型
struct SlaveMemory {
    static constexpr int COILS_SIZE    = 256;
    static constexpr int DISCRETE_SIZE = 256;
    static constexpr int HOLDING_SIZE  = 1024;
    static constexpr int INPUT_SIZE    = 256;

    std::array<bool, COILS_SIZE>    coils{};
    std::array<bool, DISCRETE_SIZE> discrete_inputs{};
    std::array<uint16_t, HOLDING_SIZE> holding_regs{};
    std::array<uint16_t, INPUT_SIZE>    input_regs{};
};

} // namespace modbus
