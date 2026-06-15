package com.reson.device.service;
import com.baomidou.mybatisplus.extension.service.IService;
import com.reson.device.entity.Device;
public interface DeviceService extends IService<Device> {
    void register(Device device);
    void updateStatus(Long id, String status);
}
