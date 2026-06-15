package com.reson.rocketmq.producer;
import org.apache.rocketmq.spring.core.RocketMQTemplate;
import org.apache.rocketmq.spring.support.RocketMQHeaders;
import org.springframework.messaging.Message;
import org.springframework.messaging.support.MessageBuilder;
import org.springframework.stereotype.Component;

@Component
public class CommandProducer {
    private final RocketMQTemplate template;
    public CommandProducer(RocketMQTemplate t) { this.template = t; }

    /** 发送普通异步指令 */
    public void sendCommand(String deviceId, String cmd) {
        Message<String> msg = MessageBuilder.withPayload(cmd)
            .setHeader(RocketMQHeaders.KEYS, deviceId)
            .build();
        template.send("device-command-topic", msg);
    }

    /** 发送延时指令（OTA 预约升级），delayLevel: 1s/5s/10s/30s/1m/... */
    public void sendDelayed(String deviceId, String cmd, int delayLevel) {
        Message<String> msg = MessageBuilder.withPayload(cmd)
            .setHeader(RocketMQHeaders.KEYS, deviceId)
            .build();
        template.syncSend("device-delay-topic", msg, 3000, delayLevel);
    }

    /** 发送顺序消息（固件升级分片） */
    public void sendOrderly(String deviceId, String cmd) {
        Message<String> msg = MessageBuilder.withPayload(cmd)
            .setHeader(RocketMQHeaders.KEYS, deviceId)
            .build();
        template.syncSendOrderly("device-orderly-topic", msg, deviceId);
    }

    /** 发送事务消息（指令+数据库状态一致性） */
    public void sendTransaction(String deviceId, String cmd, long taskId) {
        Message<String> msg = MessageBuilder.withPayload(cmd)
            .setHeader(RocketMQHeaders.TRANSACTION_ID, taskId)
            .setHeader(RocketMQHeaders.KEYS, deviceId)
            .build();
        template.sendMessageInTransaction("device-transaction-topic", msg, null);
    }
}
