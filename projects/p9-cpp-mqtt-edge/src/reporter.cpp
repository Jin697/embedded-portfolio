#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>
#include <deque>
#include <string>

// 模拟离线缓存队列
static std::deque<std::string> offline_cache;

/**
 * MQTT 上报线程
 * 实际应使用 libmosquitto 连接 broker
 */
void reporter_run(const char* broker, std::atomic<bool>& stop) {
    std::cout << "[Reporter] 连接 MQTT Broker: " << broker << std::endl;

    /* 连接状态机:
     *   ONLINE  → 实时发送
     *   OFFLINE → 缓存到 SQLite, 每 5s 尝试重连
     *   RECONNECTING → 重连成功后批量补传缓存数据
     */
    bool online = true;
    int cycle = 0;

    while (!stop) {
        if (online) {
            if (!offline_cache.empty()) {
                std::cout << "[Reporter] 补传 " << offline_cache.size()
                          << " 条离线数据" << std::endl;
                offline_cache.clear();
            }
            std::cout << "[Reporter] 上报 MQTT (在线)" << std::endl;
        } else {
            std::string data = "{\"ts\":" + std::to_string(cycle) + ",\"T\":25.3}";
            offline_cache.push_back(data);
            std::cout << "[Reporter] 离线缓存 " << data
                      << " (共" << offline_cache.size() << "条)" << std::endl;
        }
        cycle++;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }
    std::cout << "[Reporter] 已关闭" << std::endl;
}
