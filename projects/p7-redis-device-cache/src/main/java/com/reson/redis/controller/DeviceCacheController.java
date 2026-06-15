package com.reson.redis.controller;
import com.reson.redis.service.DeviceStateService;
import org.springframework.web.bind.annotation.*;
import java.util.Map;

@RestController
@RequestMapping("/api/devices")
public class DeviceCacheController {
    private final DeviceStateService svc;
    public DeviceCacheController(DeviceStateService svc) { this.svc = svc; }

    @GetMapping("/{id}/state")
    public Map<String, String> getState(@PathVariable String id) {
        return Map.of("deviceId", id, "state", svc.getDeviceState(id));
    }

    @PutMapping("/{id}/state")
    public Map<String, String> updateState(@PathVariable String id, @RequestParam String state) {
        svc.updateDeviceState(id, state);
        return Map.of("deviceId", id, "state", state, "updated", "true");
    }
}
