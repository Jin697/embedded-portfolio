package com.reson.rocketmq.consumer;
import org.apache.rocketmq.spring.annotation.RocketMQMessageListener;
import org.apache.rocketmq.spring.core.RocketMQListener;
import org.springframework.stereotype.Component;

@Component
@RocketMQMessageListener(topic = "device-delay-topic", consumerGroup = "ota-consumer")
public class OtaUpgradeConsumer implements RocketMQListener<String> {
    @Override
    public void onMessage(String msg) {
        // 真实: 检查设备在线 → 推送固件 URL → 监控升级进度
        System.out.println("[OTA] 开始升级任务: " + msg);
    }
}
