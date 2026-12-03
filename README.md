# 园区录像归档巡检与回放定位系统

值班人员想查“哪一路摄像头在哪段时间没有录像可回放”，通常只能拖动时间轴逐段找。ZoneMinder 按事件保存录像和起止时间。巡检程序直接扫描事件索引，为每个空档给出摄像头、起止时间和相邻的录像编号，值班人员可以据此定位回放。

## 从四条索引找到一个空档

[events.tsv](project-extensions/video-archive-audit/events.tsv) 用毫秒表示时间，每行有摄像头编号、事件编号、开始时间和结束时间。两个摄像头的记录交错排列。

| 摄像头 | 前一段录像 | 后一段录像 | 巡检结果 |
| --- | --- | --- | --- |
| 1 | 事件 100，1000–2000 ms | 事件 101，2600–2900 ms | 2000–2600 ms 空缺，共 600 ms |
| 2 | 事件 200，1000–2000 ms | 事件 201，2000–2700 ms | 首尾相接 |

容差设为 0 时，程序输出以下一条记录。容差设为 600 ms 时只剩表头，因为只报告**严格超过**容差的间隔。

```text
monitor_id	previous_event	next_event	gap_start_ms	gap_end_ms	gap_ms
1	100	101	2000	2600	600
```

## 重叠录像怎样计入覆盖范围

巡检程序按摄像头、开始时间和事件编号排序，逐路维护当前覆盖到的最远结束时间，以及达到这个边界的事件编号。短录像嵌在长录像中时，扫描会继续使用长录像的结束时间；否则下一段录像可能被错误标为空档。切换摄像头时，覆盖区间重新开始计算。

实际使用时，用 [事件导出查询](project-extensions/video-archive-audit/export_events.sql) 从 MySQL 读取已结束、时长为正的录像。查询时区应与库中时间一致。报告反映事件索引的覆盖情况；对于移动侦测录像，业务上的静默期本身也可能表现为空档。

## 复现与回归

在仓库根目录执行，需要 Linux、g++ 和 Python 3。

```sh
cd project-extensions/video-archive-audit
g++ -std=c++17 -Wall -Wextra -Werror event_gaps.cpp -o event_gaps
./event_gaps 0 < events.tsv
./event_gaps 600 < events.tsv
python3 test.py
```

回归测试另用乱序、嵌套和短时抖动的索引核对覆盖边界，也检查重复事件编号、结束早于开始及额外字段的输入。格式错误会给出行号并以状态码 2 退出。
