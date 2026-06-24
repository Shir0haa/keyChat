# ShirohaPlayer 音乐播放器 - 简历写法

## 项目名称
**ShirohaPlayer 跨平台音乐播放器** 

## 技术栈
- **开发语言**: C++17, QML
- **框架**: Qt 6 (Qt Quick/QML)
- **构建工具**: CMake
- **第三方库**: TagLib (音频元数据解析)
- **网络**: Qt Network (QNetworkAccessManager)
- **打包**: AppImage (Linux)

## 项目描述（简历版本）

### 版本一（简洁版）
> 基于 Qt/QML 开发的跨平台音乐播放器，实现本地音乐播放、网络音乐搜索、歌词同步显示等功能。使用 C++17 结合 QML 实现前后端分离架构，集成 TagLib 库解析音频元数据，通过 Qt Network 实现与后端 API 的数据交互。

### 版本二（详细版）
> 独立开发的跨平台桌面音乐播放器，采用 Qt Quick/QML 构建现代化 UI 界面，C++ 负责核心业务逻辑。
> - **UI 层**: 使用 QML 实现响应式界面，包含首页推荐、歌单管理、搜索、播放详情、歌词同步等模块
> - **业务层**: 封装 HttpUtils 网络请求模块，实现与 NeteaseCloudMusicApi 后端的数据交互
> - **数据层**: 集成 TagLib 库解析本地音频文件的元数据（标题、艺术家、专辑、封面）
> - **架构设计**: 采用 C++ 与 QML 混合编程模式，通过 setContextProperty 实现跨语言数据绑定
> - **部署**: 使用 CMake 构建，支持 AppImage 打包实现 Linux 免安装运行

## 核心亮点

1. **C++/QML 混合编程**: C++ 负责网络请求、文件IO、音频元数据解析等核心逻辑，QML 负责 UI 展示，通过信号槽机制实现跨语言通信
2. **音频元数据处理**: 使用 TagLib 库读取 MP3/FLAC 等格式的 ID3 标签信息，包括封面图片的 Base64 编码提取
3. **网络架构**: 封装 QNetworkAccessManager 实现 HTTP 请求，对接 NeteaseCloudMusicApi 获取在线音乐资源
4. **本地文件系统**: 实现 FileIO 类处理本地文件读写，支持歌单数据持久化存储
5. **跨平台部署**: 通过 CMake 实现跨平台构建，使用 AppImage 打包技术实现 Linux 下的即下即用

## 可选的简历模块

### 如果你有截图/演示
可以在项目旁边附上应用截图链接，展示 UI 设计能力

### 如果你想强调某个方面
- **强调架构**: "采用 MVC 架构，QML 作为 View 层，C++ 作为 Model 和 Controller 层"
- **强调网络**: "实现完整的 RESTful API 对接，支持音乐搜索、歌单获取、歌词获取等功能"
- **强调 UI**: "使用 QML 实现现代化 Material Design 风格界面，支持动画过渡效果"
