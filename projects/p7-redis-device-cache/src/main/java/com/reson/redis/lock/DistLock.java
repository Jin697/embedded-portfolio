package com.reson.redis.lock;
import java.lang.annotation.*;
@Target(ElementType.METHOD) @Retention(RetentionPolicy.RUNTIME)
public @interface DistLock {
    String prefix() default "device";
    String key();
    long waitTime() default 3;
    long leaseTime() default 10;
}
