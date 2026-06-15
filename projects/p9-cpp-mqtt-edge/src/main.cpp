/**
 * mqtt_edge — C++ 边缘 MQTT 数据采集服务
 *
 * 三线程架构:
 *   Thread 1: Collector  — 从串口读传感器原始数据
 *   Thread 2: Reporter   — MQTT 上报（含离线缓存补传）
 *   Thread 3: Main       — 信号处理 + 主循环
 *
 * 依赖: libmosquitto, sqlite3, nlohmann/json
 */

#include <iostream>
#include <thread>
#include <atomic>
#include <csignal>

// Forward declarations
void collector_run(const char* serial_port, std::atomic<bool>& stop);
void reporter_run(const char* broker_uri, std::atomic<bool>& stop);

std::atomic<bool> g_stop{false};

static void signal_handler(int) { g_stop = true; }

int main(int argc, char* argv[]) {
    const char* serial_port = (argc > 1) ? argv[1] : "/dev/ttyUSB0";
    const char* broker_uri  = (argc > 2) ? argv[2] : "tcp://broker.emqx.io:1883";

    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    std::cout << "[Main] 边缘网关启动" << std::endl;
    std::cout << "[Main] 串口: " << serial_port << std::endl;
    std::cout << "[Main] Broker: " << broker_uri << std::endl;

    std::thread collector(collector_run, serial_port, std::ref(g_stop));
    std::thread reporter(reporter_run, broker_uri, std::ref(g_stop));

    while (!g_stop) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "[Main] 正在关闭..." << std::endl;
    collector.join();
    reporter.join();
    std::cout << "[Main] 已关闭" << std::endl;
    return 0;
}
