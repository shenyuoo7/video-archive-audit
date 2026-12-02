# 园区录像归档巡检与回放定位系统

针对同一摄像头的录像片段重叠、嵌套和中断，读取归档事件索引，按通道找出没有录像覆盖的时段。结果保留相邻录像编号和毫秒级边界，值班人员可据此定位需要回查的片段。

**[查看核心源码 · `event_gaps.cpp`](event_gaps.cpp)**

[export_events.sql](export_events.sql) · [test.py](test.py) · [events.tsv](events.tsv)

## 快速运行

在本仓库根目录运行。环境要求：Linux、支持 C++17 的 g++ 和 Python 3。

```sh
g++ -std=c++17 -Wall -Wextra -Werror event_gaps.cpp -o event_gaps
./event_gaps 0 < events.tsv
python3 test.py
```

## 验证范围

双路合成索引只在录像 100 与 101 之间报出 600 ms 空档，另一通道连续。用 GDB 断点核对该时长，将容差改为 600 ms 后重新运行，该条告警消失。

[输入格式、接口说明与更多用法](IMPLEMENTATION.md)

## 接口与来源

接口或数据格式参考 zoneminder。[来源与对应版本](UPSTREAM.md)
