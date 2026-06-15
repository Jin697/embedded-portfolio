package com.reson.device.service.impl;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.reson.device.entity.Device;
import com.reson.device.mapper.DeviceMapper;
import com.reson.device.service.DeviceService;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
@Slf4j
@Service
public class DeviceServiceImpl extends ServiceImpl<DeviceMapper, Device>
        implements DeviceService {
    @Override
    public void register(Device device) {
        device.setStatus("ONLINE");
        save(device);
        log.info("Device registered: {} ({})", device.getDeviceId(), device.getDeviceName());
    }
    @Override
    public void updateStatus(Long id, String status) {
        Device device = getById(id);
        if (device != null) {
            device.setStatus(status);
            updateById(device);
            log.info("Device {} status -> {}", device.getDeviceId(), status);
        }
    }
}
