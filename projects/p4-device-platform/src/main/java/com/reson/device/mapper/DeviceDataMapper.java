package com.reson.device.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.reson.device.entity.DeviceData;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.util.List;

@Mapper
public interface DeviceDataMapper extends BaseMapper<DeviceData> {

    @Select("SELECT metric_key, AVG(metric_value) as avg_val "
          + "FROM t_device_data "
          + "WHERE device_id = #{deviceId} "
          + "AND create_time >= #{startTime} "
          + "GROUP BY metric_key")
    List<Object[]> avgByDevice(@Param("deviceId") Long deviceId,
                                @Param("startTime") String startTime);
}
