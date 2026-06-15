package com.reson.rocketmq.consumer;
import org.apache.rocketmq.spring.annotation.RocketMQMessageListener;
import org.apache.rocketmq.spring.core.RocketMQListener;
import org.springframework.stereotype.Component;

@Component
@RocketMQMessageListener(topic = "device-command-topic", consumerGroup = "cmd-consumer")
public class InstructionConsumer implements RocketMQListener<String> {
    @Override
    public void onMessage(String cmd) {
        // 真实: 通过 MQTT/CoAP 下发指令到设备
        System.out.println("[Consumer] 下发指令: " + cmd);
    }
}
