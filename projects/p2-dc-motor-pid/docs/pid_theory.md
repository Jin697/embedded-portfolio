# PID 控制理论基础

## 一、PID 基本公式

### 位置式 PID
$$u(t) = K_p e(t) + K_i \int_0^t e(\tau) d\tau + K_d \frac{de(t)}{dt}$$

### 增量式 PID（离散形式）
$$\Delta u[k] = K_p(e[k]-e[k-1]) + K_i e[k] + K_d(e[k]-2e[k-1]+e[k-2])$$

$$u[k] = u[k-1] + \Delta u[k]$$

**增量式的优势**：
- 不需要累加所有历史误差（内存友好）
- 输出增量不会跳变（无积分饱和风险）
- 手动/自动切换平滑

## 二、参数整定方法

### Ziegler-Nichols 临界比例度法

1. Ki=0, Kd=0
2. 逐步增大 Kp 直到系统**等幅振荡**（临界增益 Ku）
3. 记录振荡周期 Tu
4. 查表：

| 控制器 | Kp | Ki | Kd |
|--------|-----|-----|-----|
| P      | 0.5 Ku | - | - |
| PI     | 0.45 Ku | 1.2 Kp/Tu | - |
| PID    | 0.6 Ku | 2 Kp/Tu | Kp*Tu/8 |

## 三、常见问题与对策

| 问题 | 现象 | 对策 |
|------|------|------|
| 积分饱和 | 输出长时间卡在最大值 | 积分分离 / 输出限幅 |
| 微分冲击 | 设定值突变时输出跳变 | 微分先行（只对反馈求导） |
| 稳态振荡 | 围绕目标值小幅抖动 | 加入死区 / 减小 Ki |
| 超调过大 | 响应超出目标过多 | 减小 Kp 或增加 Kd |

## 四、电机控制中的 PID 离散化

对于电机速度控制，推荐采样周期为 10~50ms：
- 太快：微分项噪声放大
- 太慢：响应迟钝

PWM 占空比 = clamp(PID_output, 0%, 100%)

## 五、本文档使用的改进

```c
// 积分分离
if (fabsf(error) > pid->integral_limit) {
    I_term *= 0.2f;  // 大误差时积分衰减
}

// 死区
if (fabsf(error) < pid->deadband) return pid->output;

// 输出限幅
if (pid->output > pid->out_max) pid->output = pid->out_max;
```
