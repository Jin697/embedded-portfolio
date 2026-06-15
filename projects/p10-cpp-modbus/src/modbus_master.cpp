#include "modbus_types.h"
#include "crc16.h"
#include <iostream>
#include <vector>
#include <stdexcept>

namespace modbus {

/** Modbus RTU 主站 — 构建请求帧 */
std::vector<uint8_t> master_build_request(uint8_t slave_addr, FunctionCode func,
                                           uint16_t start_addr, uint16_t quantity) {
    std::vector<uint8_t> frame;
    frame.push_back(slave_addr);
    frame.push_back(static_cast<uint8_t>(func));
    frame.push_back(static_cast<uint8_t>(start_addr >> 8));
    frame.push_back(static_cast<uint8_t>(start_addr & 0xFF));

    if (func == READ_COILS || func == READ_DISCRETE_INPUTS ||
        func == READ_HOLDING_REGS || func == READ_INPUT_REGS) {
        frame.push_back(static_cast<uint8_t>(quantity >> 8));
        frame.push_back(static_cast<uint8_t>(quantity & 0xFF));
    }

    // CRC
    uint16_t crc = crc16(frame.data(), frame.size());
    frame.push_back(static_cast<uint8_t>(crc & 0xFF));
    frame.push_back(static_cast<uint8_t>(crc >> 8));
    return frame;
}

/** 解析从站响应帧 → Adu */
Adu master_parse_response(const std::vector<uint8_t>& raw) {
    if (!crc_verify(raw.data(), raw.size()))
        throw std::runtime_error("CRC 校验失败");

    Adu adu;
    adu.slave_addr = raw[0];
    uint8_t func_raw = raw[1];

    if (func_raw & 0x80) {  // 异常响应
        adu.is_exception = true;
        adu.exception = static_cast<ExceptionCode>(raw[2]);
    } else {
        adu.func = static_cast<FunctionCode>(func_raw);
        adu.data.assign(raw.begin() + 2, raw.end() - 2);  // 去掉 CRC
    }
    return adu;
}

/** 读取保持寄存器 */
std::vector<uint16_t> master_read_holding_regs(uint8_t slave_addr,
                                                uint16_t start_addr, uint16_t count) {
    auto req = master_build_request(slave_addr, READ_HOLDING_REGS, start_addr, count);
    // 实际: 通过串口发送 + 等待响应，这里用模拟
    std::cout << "[Master] 发送: READ_HOLDING_REGS addr=" << slave_addr
              << " start=" << start_addr << " count=" << count << std::endl;
    std::vector<uint16_t> result(count, 0);
    return result;
}

} // namespace modbus
