package com.reson.rocketmq.task;
import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("async_task_record")
public class AsyncTaskRecord {
    @TableId(type = IdType.AUTO)
    private Long id;
    private String deviceId;
    private String command;
    private String status;    /* PENDING / SUCCESS / FAILED / RETRYING */
    private int    retryCount;
    private String errorMsg;
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
