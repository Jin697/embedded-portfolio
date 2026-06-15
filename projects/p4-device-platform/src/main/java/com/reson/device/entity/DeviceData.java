package com.reson.device.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("t_device_data")
public class DeviceData {
    @TableId(type = IdType.AUTO)
    private Long id;

    private Long deviceId;         /* 关联设备 ID */
    private String metricKey;      /* 指标名: temperature, humidity, rpm */
    private BigDecimal metricValue;/* 指标值 */
    private String unit;           /* 单位: C, %, RPM */

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
