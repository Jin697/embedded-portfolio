package com.reson.rocketmq.scheduler;
import com.reson.rocketmq.task.AsyncTaskRecord;
import org.springframework.scheduling.annotation.Scheduled;
import org.springframework.stereotype.Component;
import java.util.List;

@Component
public class RetryScheduler {
    /** 每 5 分钟扫描失败任务 → 重试（最多 3 次） */
    @Scheduled(fixedDelay = 300_000)
    public void retryFailedTasks() {
        /* 真实: select * from async_task_record where status='FAILED' and retry_count<3 */
        System.out.println("[Retry] 扫描失败任务...");
    }
}
