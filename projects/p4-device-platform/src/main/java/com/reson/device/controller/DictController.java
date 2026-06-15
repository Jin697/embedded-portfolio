package com.reson.device.controller;
import com.reson.device.entity.DictItem;
import com.reson.device.mapper.DictItemMapper;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.*;
import java.util.List;
@Tag(name = "字典管理")
@RestController
@RequestMapping("/api/dict")
@RequiredArgsConstructor
public class DictController {
    private final DictItemMapper dictItemMapper;
    @Operation(summary = "获取字典项")
    @GetMapping("/{dictCode}")
    public List<DictItem> getDict(@PathVariable String dictCode) {
        return dictItemMapper.selectByDictCode(dictCode);
    }
}
