# PvZ Music Player

#### 介绍
PvZ 专属音乐播放器，支持直接播放官方的 `.mo3` 音乐文件，可以像游戏中一样实时控制鼓点播放。

项目目前还很不成熟，以后会更新（作者可能会更新得很佛系，但是由于我自己在用，所以一定会更新的），望大家见谅。

---

#### 安装教程

本项目依赖 `SDL-Mixer-X`（Zlib 许可证），且需要官方的 `.mo3` 音乐文件。

1. **SDL-Mixer-X**：  
   这是一个独立的开源音频库（Zlib 许可证），你可以自行编译，然后将生成的 `.a` 文件放在本程序同级目录下。
   
   由于项目尚在早期，作者目前直接使用了 PvZ-Portable 项目构建过程中生成的 `libSDL2_mixer_ext.a` 文件（位于 `pvz-portable/build/src/SexyAppFramework/sound/SDL-Mixer-X/` 目录）。如果你嫌麻烦，也可以采用同样的方式，或者按照 SDL-Mixer-X 官方文档自行编译。

2. **官方的 `.mo3` 文件**：  
   你需要自行获取游戏的 `main.pak` 文件。正版用户可以在游戏安装目录中找到该文件，然后使用社区工具（如 `pvz_resourses_parser`）解包得到 `mainmusic.mo3`。请将该文件放在本程序同级目录下，否则无法正常加载。

3. 完成上述准备工作后，进入本程序同级目录，执行以下命令编译并运行：
   ```bash
   g++ -o pvz-music-player main.cpp libSDL2_mixer_ext.a -lopenmpt -lSDL2 -lm -lpthread
   ./pvz-music-player
   ```

---

#### 使用说明

- 运行后出现曲目菜单，输入数字选择即可播放。
- 输入 `p` 可暂停或恢复播放。
- 输入 `b` 可实时开启或关闭鼓点（这是本程序的一个独特功能，普通播放器无法像游戏中一样实时控制鼓点开关）。
- 输入 `q` 可退出程序。

---

#### 参与贡献

欢迎提交 Issues 和 Pull Requests。

---

#### 致谢

- 感谢 **PvZ-Portable**（LGPL-3.0）项目，本程序的音乐偏移量数据参考自该项目。本程序是一个独立项目，不包含 PvZ-Portable 的代码。
- 感谢 **SDL-Mixer-X**（Zlib 许可证），这是本程序的底层音频播放依赖。
- 感谢 **libopenmpt**（BSD-3-Clause 许可证），这是本程序解码 `.mo3` 等跟踪器音乐文件的底层依赖。
- 感谢 **pvz_resourses_parser**（GPL-3.0），虽然本程序没有直接依赖它，但解包工作是由该工具完成的。