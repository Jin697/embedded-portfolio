package com.reson.device.controller;
import com.alibaba.excel.EasyExcel;
import com.reson.device.entity.Device;
import com.reson.device.service.DeviceService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.servlet.http.HttpServletResponse;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.*;
import java.io.IOException;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.util.List;
@Tag(name = "数据导出")
@RestController
@RequestMapping("/api/export")
@RequiredArgsConstructor
public class ExportController {
    private final DeviceService deviceService;
    @Operation(summary = "导出设备列表为 Excel")
    @GetMapping("/devices")
    public void exportDevices(HttpServletResponse response) throws IOException {
        List<Device> devices = deviceService.list();
        response.setContentType("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
        response.setCharacterEncoding("utf-8");
        String fileName = URLEncoder.encode("设备清单.xlsx", StandardCharsets.UTF_8);
        response.setHeader("Content-disposition", "attachment;filename=" + fileName);
        EasyExcel.write(response.getOutputStream(), Device.class).sheet("设备清单").doWrite(devices);
    }
}
