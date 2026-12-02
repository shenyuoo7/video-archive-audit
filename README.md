# 园区录像归档巡检与回放定位系统

值班人员可以从录像事件索引查出哪一路摄像头、哪一段时间没有录像覆盖，并拿到缺口前后的两个事件编号，回到录像页面定位。巡检只读取索引，无需解码视频。

## 检查两路摄像头的录像缺口

示例的两个通道各有两段录像。[事件索引](project-extensions/video-archive-audit/events.tsv) 每行依次为摄像头编号、事件编号、开始和结束时间，时间单位是毫秒。

运行环境为 Linux、支持 C++17 的 g++ 和 Python 3。

```sh
cd project-extensions/video-archive-audit
g++ -std=c++17 -Wall -Wextra -Werror event_gaps.cpp -o event_gaps
./event_gaps 0 < events.tsv
python3 test.py
```

摄像头 1 的事件 100 在 2000 ms 结束，事件 101 在 2600 ms 开始。摄像头 2 的两段录像首尾相接。运行后只有一行缺口记录。

```text
monitor_id  previous_event  next_event  gap_start_ms  gap_end_ms  gap_ms
1           100             101         2000          2600        600
```

程序按摄像头和开始时间排序，扫描时保留已经覆盖的最远结束时间，嵌套片段不会缩短覆盖区间。命令的参数是允许的缺口毫秒数。改用 `./event_gaps 600 < events.tsv` 时，这条 600 ms 的记录也会被过滤。

核对实际录像时，用 [SQL 查询](project-extensions/video-archive-audit/export_events.sql) 导出已结束事件的这四列，再把导出结果传给同一条命令。

## 实现与文档

- [查看核心源码 · event_gaps.cpp](project-extensions/video-archive-audit/event_gaps.cpp)
- [摄像头采集入口](src/zmc.cpp) · [录像事件写入](src/zm_event.cpp) · [数据库结构](db/zm_create.sql.in) · [监控页面](web/skins/classic/views/watch.php) · [录像浏览与回放](web)
- [回归测试](project-extensions/video-archive-audit/test.py)

## 开源组件与许可

ZoneMinder 提供摄像头采集、录像归档与网页回放。 [ZoneMinder 固定版本](https://github.com/ZoneMinder/zoneminder/tree/244b5f71940fbf4b06be9937ca54783b15b91687) · [构建文档](README.upstream.md) · [许可说明](COPYING)
