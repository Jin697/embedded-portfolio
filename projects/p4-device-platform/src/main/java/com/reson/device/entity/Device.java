package com.reson.device.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("t_device")
public class Device {
    @TableId(type = IdType.AUTO)
    private Long id;

    private String deviceId;       /* 设备编号 */
    private String deviceName;     /* 设备名称 */
    private String deviceType;     /* 设备类型: TEMP_SENSOR, MOTOR, CAMERA */
    private String location;       /* 安装位置 */
    private String status;         /* ONLINE, OFFLINE, FAULT */
    private String firmwareVer;    /* 固件版本 */

    @TableField(value = "deleted", select = false)
    private Integer deleted;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
