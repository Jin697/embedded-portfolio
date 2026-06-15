package com.reson.device.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.reson.device.entity.Device;
import com.reson.device.dto.DeviceQueryDTO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

@Mapper
public interface DeviceMapper extends BaseMapper<Device> {

    @Select("<script>"
          + "SELECT * FROM t_device WHERE deleted = 0"
          + "<if test='q.deviceName != null and q.deviceName != \"\"'>"
          + " AND device_name LIKE CONCAT('%', #{q.deviceName}, '%')"
          + "</if>"
          + "<if test='q.deviceType != null and q.deviceType != \"\"'>"
          + " AND device_type = #{q.deviceType}"
          + "</if>"
          + "<if test='q.status != null and q.status != \"\"'>"
          + " AND status = #{q.status}"
          + "</if>"
          + "<if test='q.location != null and q.location != \"\"'>"
          + " AND location LIKE CONCAT('%', #{q.location}, '%')"
          + "</if>"
          + " ORDER BY create_time DESC"
          + "</script>")
    Page<Device> selectPageWithFilter(Page<Device> page,
                                       @Param("q") DeviceQueryDTO query);
}
