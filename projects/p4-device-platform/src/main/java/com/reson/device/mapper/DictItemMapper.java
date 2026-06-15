package com.reson.device.mapper;
import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.reson.device.entity.DictItem;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Select;
import java.util.List;
@Mapper
public interface DictItemMapper extends BaseMapper<DictItem> {
    @Select("SELECT * FROM t_dict_item WHERE dict_code = #{dictCode} ORDER BY sort_order")
    List<DictItem> selectByDictCode(String dictCode);
}
