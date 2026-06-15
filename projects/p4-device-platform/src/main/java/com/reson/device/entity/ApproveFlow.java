package com.reson.device.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import java.time.LocalDateTime;

@Data
@TableName("t_approve_flow")
public class ApproveFlow {
    @TableId(type = IdType.AUTO)
    private Long id;

    private String flowNo;         /* 审批单号 */
    private String flowType;       /* 审批类型: DEVICE_REG, DEVICE_REPAIR */
    private Long bizId;            /* 业务单据 ID */
    private String title;
    private String status;         /* DRAFT, PENDING, APPROVED, REJECTED */
    private String applicant;      /* 申请人 */
    private String approver;       /* 审批人 */
    private String comment;        /* 审批意见 */

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
