package com.reson.device.dto;

import lombok.Data;

@Data
public class DeviceQueryDTO {
    private String deviceName;     /* 模糊搜索 */
    private String deviceType;     /* 设备类型精确筛选 */
    private String status;         /* 状态精确筛选 */
    private String location;       /* 位置模糊搜索 */
    private Integer page  = 1;
    private Integer size  = 20;
}
