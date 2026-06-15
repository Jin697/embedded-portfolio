package com.reson.device.controller;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.reson.device.dto.DeviceQueryDTO;
import com.reson.device.entity.Device;
import com.reson.device.mapper.DeviceMapper;
import com.reson.device.service.DeviceService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.*;
import java.util.List;
import java.util.Map;
@Tag(name = "设备管理")
@RestController
@RequestMapping("/api/devices")
@RequiredArgsConstructor
public class DeviceController {
    private final DeviceService deviceService;
    private final DeviceMapper  deviceMapper;
    @Operation(summary = "分页查询（支持筛选）")
    @GetMapping
    public Page<Device> list(@Valid DeviceQueryDTO query) {
        Page<Device> page = new Page<>(query.getPage(), query.getSize());
        return deviceMapper.selectPageWithFilter(page, query);
    }
    @Operation(summary = "设备详情")
    @GetMapping("/{id}")
    public Device detail(@PathVariable Long id) { return deviceService.getById(id); }
    @Operation(summary = "注册设备")
    @PostMapping
    public Map<String, Object> register(@Valid @RequestBody Device device) {
        deviceService.register(device);
        return Map.of("success", true, "id", device.getId());
    }
    @Operation(summary = "更新设备")
    @PutMapping("/{id}")
    public Map<String, Object> update(@PathVariable Long id, @RequestBody Device device) {
        device.setId(id); deviceService.updateById(device);
        return Map.of("success", true);
    }
    @Operation(summary = "删除设备")
    @DeleteMapping("/{id}")
    public Map<String, Object> delete(@PathVariable Long id) {
        deviceService.removeById(id);
        return Map.of("success", true);
    }
    @Operation(summary = "批量更新状态")
    @PatchMapping("/batch-status")
    public Map<String, Object> batchUpdateStatus(@RequestParam String status, @RequestBody List<Long> ids) {
        for (Long id : ids) deviceService.updateStatus(id, status);
        return Map.of("success", true, "count", ids.size());
    }
}
