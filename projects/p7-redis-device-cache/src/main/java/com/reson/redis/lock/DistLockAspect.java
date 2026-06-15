package com.reson.redis.lock;
import org.aspectj.lang.ProceedingJoinPoint;
import org.aspectj.lang.annotation.*;
import org.redisson.api.RLock;
import org.redisson.api.RedissonClient;
import org.springframework.stereotype.Component;
import java.util.concurrent.TimeUnit;

@Aspect
@Component
public class DistLockAspect {
    private final RedissonClient redisson;
    public DistLockAspect(RedissonClient redisson) { this.redisson = redisson; }

    @Around("@annotation(distLock)")
    public Object around(ProceedingJoinPoint pjp, DistLock distLock) throws Throwable {
        String lockKey = distLock.prefix() + ":" + distLock.key();
        RLock lock = redisson.getLock(lockKey);
        boolean acquired = lock.tryLock(distLock.waitTime(), distLock.leaseTime(), TimeUnit.SECONDS);
        if (!acquired) throw new RuntimeException("获取分布式锁失败: " + lockKey);
        try { return pjp.proceed(); }
        finally { if (lock.isHeldByCurrentThread()) lock.unlock(); }
    }
}
