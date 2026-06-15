#pragma once
#include <cstdint>
#include <array>

namespace modbus {

/** CRC-16-Modbus 查表法实现
 * 多项式: 0xA001 (bit-reversed of 0x8005)
 * 初始值: 0xFFFF
 *
 * 性能: 查表法比逐位计算快 8-10x
 */
inline uint16_t crc16(const uint8_t* data, size_t len) {
    static const std::array<uint16_t, 256> table = [] {
        std::array<uint16_t, 256> t{};
        for (uint16_t i = 0; i < 256; i++) {
            uint16_t crc = i;
            for (int j = 0; j < 8; j++) {
                crc = (crc & 1) ? (crc >> 1) ^ 0xA001 : (crc >> 1);
            }
            t[i] = crc;
        }
        return t;
    }();

    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 0xFF];
    }
    return crc;
}

/** 验证 Adu 的 CRC 校验 */
inline bool crc_verify(const uint8_t* adu, size_t adu_len) {
    if (adu_len < 3) return false;
    size_t data_len = adu_len - 2;
    uint16_t computed = crc16(adu, data_len);
    uint16_t received = static_cast<uint16_t>(adu[data_len])
                      | (static_cast<uint16_t>(adu[data_len + 1]) << 8);
    return computed == received;
}

} // namespace modbus
