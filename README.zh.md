# 面向对象音乐播放器

English | [中文](README.zh.md)

一个使用 C++17 实现的命令行音乐播放列表管理器。项目以 `Song`、`Playlist`、`MusicPlayer` 和泛型 `LinkList<T>` 为核心，展示面向对象分层、模板编程与 RAII 资源管理。

> 当前版本专注于歌曲元数据和播放列表管理，不包含音频解码、声音输出或实际播放控制。

## 功能

- 按添加顺序展示歌曲
- 添加歌曲，拒绝空字段和完全重复的记录
- 按歌名精确搜索歌曲
- 按歌名删除首个匹配项
- 对非数字菜单输入、越界选项和 EOF 做安全处理

## 设计与实现

| 组件 | 职责 |
| --- | --- |
| `Song` | 封装歌名和艺术家信息，提供只读访问和格式化输出 |
| `LinkList<T>` | 提供泛型单向链表及追加、查找、删除、遍历操作 |
| `Playlist` | 实现重复校验、搜索和删除等业务规则 |
| `MusicPlayer` | 负责命令行交互、输入验证和结果展示 |

链表节点由 `std::unique_ptr` 独占持有，不需要手动 `delete`；尾指针用于在 O(1) 时间内追加歌曲，并保留用户的添加顺序。链表内部节点对业务层完全隐藏，避免外部代码直接改写指针结构。

### 复杂度

| 操作 | 时间复杂度 |
| --- | --- |
| 尾部添加 | O(1) |
| 按歌名查找 | O(n) |
| 按歌名删除 | O(n) |
| 展示全部歌曲 | O(n) |

## macOS 运行方法

### 环境

- macOS
- Apple Clang（可通过 `xcode-select --install` 安装）
- VS Code（可选）

### 终端构建与运行

```bash
make
make run
```

### 运行测试

```bash
make test
make sanitize
```

`make sanitize` 会启用 AddressSanitizer 和 UndefinedBehaviorSanitizer 检查内存与未定义行为。项目也保留了 `CMakeLists.txt`，已安装 CMake 3.20+ 的环境可使用标准 CMake/CTest 流程。

### VS Code

1. 在 VS Code 中打开项目根目录。
2. 按 `Cmd+Shift+B` 构建项目。
3. 在“终端 → 运行任务”中选择 `Run music player` 或 `Run tests`。
4. 安装 CodeLLDB 扩展后，可直接使用 `Debug music player` 启动调试。

## 工程结果

- 通过 Make 和 CMake 两种方式构建应用与测试程序
- 使用 `-Wall -Wextra -Wpedantic` 编译并消除警告
- 自动化验证添加顺序、去重、搜索、删除和空列表边界
- 通过 RAII 消除手动内存回收路径，并将链表实现与业务规则解耦

## 项目结构

```text
.
├── README.zh.md
├── README.md
├── LICENSE
├── CMakeLists.txt
├── Makefile
├── LinkList.h
├── MusicPlayer.h
├── Playlist.h
├── Song.h
├── main.cpp
├── tests.cpp
└── .vscode/
```

## 许可证

[MIT](LICENSE)

## 可继续扩展的方向

- 将播放列表序列化到本地文件
- 支持模糊搜索、多播放列表与排序
- 接入 macOS 音频框架，将元数据管理扩展为实际播放器
