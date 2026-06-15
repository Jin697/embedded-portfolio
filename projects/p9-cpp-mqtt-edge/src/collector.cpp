#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>
#include <string>

/**
 * 串口数据采集线程
 * 实际应使用 POSIX termios 打开串口 /dev/ttyUSB*
 * 这里用模拟数据展示架构
 */
void collector_run(const char* port, std::atomic<bool>& stop) {
    std::cout << "[Collector] 打开串口: " << port << std::endl;

    unsigned seq = 0;
    while (!stop) {
        // 模拟传感器读数: 温度 22~28°C, 湿度 45~65%
        double temp = 22.0 + (seq % 60) * 0.1;
        double hum  = 45.0 + (seq % 40) * 0.5;

        std::cout << "[Collector] seq=" << seq
                  << " T=" << temp << "°C H=" << hum << "%"
                  << std::endl;

        // TODO: 写入队列 → reporter 线程消费
        seq++;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    std::cout << "[Collector] 已关闭" << std::endl;
}
