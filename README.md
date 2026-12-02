# 园区录像归档巡检与回放定位系统

ZoneMinder 实现摄像头采集、录像事件写入、事件查询与网页回放。归档巡检扩展读取事件索引，按通道输出录像覆盖缺口及相邻事件编号。

## 系统源码

系统采用 [zoneminder](https://github.com/ZoneMinder/zoneminder/tree/244b5f71940fbf4b06be9937ca54783b15b91687) 的源码快照，点击下列目录或文件即可查看实现。

- [摄像头采集入口](src/zmc.cpp)
- [录像事件写入](src/zm_event.cpp)
- [数据库结构](db/zm_create.sql.in)
- [监控页面](web/skins/classic/views/watch.php)
- [录像浏览与回放](web)

[原工程构建与运行说明](README.upstream.md)

## 本仓库扩展

**[查看核心源码 · `event_gaps.cpp`](project-extensions/video-archive-audit/event_gaps.cpp)**

[扩展说明、输入样例及运行步骤](project-extensions/video-archive-audit/README.md)。运行其中命令前，将当前目录切换到 `project-extensions/video-archive-audit`。

板级库或第三方依赖按原工程的 `.gitmodules` 固定版本，按构建说明初始化相应子模块。

原工程的 GitHub Actions 配置保存在 `.github/upstream-workflows/`，可在本地查阅。

