package com.reson.redis.service;
import com.reson.redis.lock.DistLock;
import org.springframework.cache.annotation.Cacheable;
import org.springframework.cache.annotation.CacheEvict;
import org.springframework.stereotype.Service;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;

@Service
public class DeviceStateService {
    private final Map<String, String> mockDB = new ConcurrentHashMap<>();

    public DeviceStateService() {
        mockDB.put("TH-001", "ONLINE");
        mockDB.put("TH-002", "OFFLINE");
    }

    /** 查缓存 → 未命中则回源 DB → 写回缓存 */
    @Cacheable(value = "device:state", key = "#deviceId", unless = "#result == null")
    public String getDeviceState(String deviceId) {
        String state = mockDB.get(deviceId);
        if (state == null) {
            /* 真实场景: deviceMapper.selectById(deviceId) */
            state = "UNKNOWN";
        }
        return state;
    }

    /** 更新设备状态 → 删缓存 + 分布式锁保护并发写 */
    @DistLock(prefix = "device", key = "#deviceId")
    @CacheEvict(value = "device:state", key = "#deviceId")
    public void updateDeviceState(String deviceId, String newState) {
        mockDB.put(deviceId, newState);
        /* 真实场景: deviceMapper.updateById(...) */
    }
}
