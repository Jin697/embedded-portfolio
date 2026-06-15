#include "modbus_types.h"
#include <iostream>

namespace modbus {

/** 虚拟从站模拟器 — 预置测试数据 */
void device_sim_init(SlaveMemory& mem) {
    // 保持寄存器预置: 设备型号 = 0x0001, 固件版本 = 0x0103
    mem.holding_regs[0] = 0x0001;
    mem.holding_regs[1] = 0x0103;

    // 输入寄存器模拟传感器值: 温度=250(25.0°C), 湿度=560(56.0%)
    mem.input_regs[0] = 250;
    mem.input_regs[1] = 560;

    // 线圈: 继电器 0=ON, 继电器 1=OFF
    mem.coils[0] = true;
    mem.coils[1] = false;

    std::cout << "[Sim] 虚拟从站初始化完成, 地址=1" << std::endl;
    std::cout << "[Sim] 保持寄存器[0]=0x0001 (设备型号)" << std::endl;
    std::cout << "[Sim] 输入寄存器[0]=250 (温度 25.0°C)" << std::endl;
}

} // namespace modbus
