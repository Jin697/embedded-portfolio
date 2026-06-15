#include "modbus_types.h"
#include "crc16.h"
#include <iostream>
#include <vector>

namespace modbus {

class ModbusSlave {
    uint8_t      m_addr;
    SlaveMemory  m_memory;

public:
    explicit ModbusSlave(uint8_t addr) : m_addr(addr) {}

    /** 处理主站请求 → 返回响应帧 */
    std::vector<uint8_t> process(const std::vector<uint8_t>& raw) {
        if (!crc_verify(raw.data(), raw.size()))
            return build_exception(ILLEGAL_FUNCTION, 0);

        if (raw[0] != m_addr) return {};  // 地址不匹配，不响应

        FunctionCode func = static_cast<FunctionCode>(raw[1]);
        uint16_t start_addr = (static_cast<uint16_t>(raw[2]) << 8) | raw[3];
        uint16_t quantity   = (static_cast<uint16_t>(raw[4]) << 8) | raw[5];

        switch (func) {
        case READ_HOLDING_REGS: return handle_read_holding(start_addr, quantity);
        case READ_INPUT_REGS:   return handle_read_input(start_addr, quantity);
        case READ_COILS:        return handle_read_coils(start_addr, quantity);
        default:                return build_exception(func, ILLEGAL_FUNCTION);
        }
    }

private:
    std::vector<uint8_t> handle_read_holding(uint16_t addr, uint16_t count) {
        if (addr + count > SlaveMemory::HOLDING_SIZE)
            return build_exception(READ_HOLDING_REGS, ILLEGAL_DATA_ADDR);

        std::vector<uint8_t> resp;
        resp.push_back(m_addr);
        resp.push_back(READ_HOLDING_REGS);
        resp.push_back(static_cast<uint8_t>(count * 2));  // 字节数
        for (uint16_t i = 0; i < count; i++) {
            uint16_t val = m_memory.holding_regs[addr + i];
            resp.push_back(static_cast<uint8_t>(val >> 8));
            resp.push_back(static_cast<uint8_t>(val & 0xFF));
        }
        append_crc(resp);
        return resp;
    }

    std::vector<uint8_t> handle_read_input(uint16_t addr, uint16_t count) {
        if (addr + count > SlaveMemory::INPUT_SIZE)
            return build_exception(READ_INPUT_REGS, ILLEGAL_DATA_ADDR);
        std::vector<uint8_t> resp = {m_addr, READ_INPUT_REGS, static_cast<uint8_t>(count * 2)};
        for (uint16_t i = 0; i < count; i++) {
            uint16_t val = m_memory.input_regs[addr + i];
            resp.push_back(val >> 8); resp.push_back(val & 0xFF);
        }
        append_crc(resp);
        return resp;
    }

    std::vector<uint8_t> handle_read_coils(uint16_t addr, uint16_t count) {
        if (addr + count > SlaveMemory::COILS_SIZE)
            return build_exception(READ_COILS, ILLEGAL_DATA_ADDR);
        uint8_t byte_count = (count + 7) / 8;
        std::vector<uint8_t> resp = {m_addr, READ_COILS, byte_count};
        for (uint16_t b = 0; b < byte_count; b++) {
            uint8_t val = 0;
            for (int bit = 0; bit < 8 && (b * 8 + bit) < count; bit++) {
                if (m_memory.coils[addr + b * 8 + bit]) val |= (1 << bit);
            }
            resp.push_back(val);
        }
        append_crc(resp);
        return resp;
    }

    std::vector<uint8_t> build_exception(FunctionCode func, ExceptionCode ex) {
        std::vector<uint8_t> resp;
        resp.push_back(m_addr);
        resp.push_back(static_cast<uint8_t>(func) | 0x80);
        resp.push_back(static_cast<uint8_t>(ex));
        append_crc(resp);
        return resp;
    }

    void append_crc(std::vector<uint8_t>& frame) {
        uint16_t crc = crc16(frame.data(), frame.size());
        frame.push_back(static_cast<uint8_t>(crc & 0xFF));
        frame.push_back(static_cast<uint8_t>(crc >> 8));
    }
};

} // namespace modbus
