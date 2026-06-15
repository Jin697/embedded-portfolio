package com.reson.device.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("t_dict_item")
public class DictItem {
    @TableId(type = IdType.AUTO)
    private Long id;

    private String dictCode;       /* 字典编码: DEVICE_TYPE, DEVICE_STATUS ... */
    private String itemKey;        /* 字典项 key */
    private String itemValue;      /* 字典项 value */
    private Integer sortOrder;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
