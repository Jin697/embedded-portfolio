/**
 * modbus_sim — Modbus RTU 协议栈 CLI 工具
 *
 * 用法:
 *   ./modbus_sim --mode slave  --port /tmp/vmodbus0 --addr 1
 *   ./modbus_sim --mode master --port /tmp/vmodbus0 --cmd "read_holding 1 0 10"
 */

#include "modbus_types.h"
#include "crc16.h"
#include "modbus_slave.cpp"
#include "modbus_master.cpp"
#include "device_sim.cpp"
#include <iostream>
#include <cstring>

int main(int argc, char* argv[]) {
    const char* mode = "slave";
    uint8_t addr = 1;

    // Parse simple args
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--mode") == 0 && i + 1 < argc) mode = argv[++i];
        if (strcmp(argv[i], "--addr") == 0 && i + 1 < argc) addr = atoi(argv[++i]);
    }

    if (strcmp(mode, "slave") == 0) {
        std::cout << "=== Modbus RTU Slave (模拟从站) ===" << std::endl;
        modbus::SlaveMemory mem;
        modbus::device_sim_init(mem);

        modbus::ModbusSlave slave(addr);

        // 模拟收到一次主站请求: read holding regs addr=0 count=2
        std::vector<uint8_t> mock_req = {
            addr, 0x03, 0x00, 0x00, 0x00, 0x02
        };
        uint16_t crc = modbus::crc16(mock_req.data(), mock_req.size());
        mock_req.push_back(static_cast<uint8_t>(crc & 0xFF));
        mock_req.push_back(static_cast<uint8_t>(crc >> 8));

        std::cout << "[Slave] 收到请求: 读取保持寄存器[0..1]" << std::endl;
        auto resp = slave.process(mock_req);
        std::cout << "[Slave] 响应 (" << resp.size() << " 字节): ";
        for (auto b : resp) printf("%02X ", b);
        std::cout << std::endl;

    } else {
        std::cout << "=== Modbus RTU Master (主站) ===" << std::endl;

        // CRC 查表法单元测试
        uint8_t test[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x02};
        uint16_t crc = modbus::crc16(test, sizeof(test));
        printf("[CRC-16] 测试向量: %04X (预期: C40B)\n", crc);

        // 读取保持寄存器
        auto vals = modbus::master_read_holding_regs(addr, 0, 2);
        std::cout << "[Master] 读取结果: reg[0]=" << vals[0] << " reg[1]=" << vals[1] << std::endl;
    }
    return 0;
}
