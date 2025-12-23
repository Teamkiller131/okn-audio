# okn-audio (OmniKillerNexus Audio Module)

`okn-audio` 提供跨平台的音频播放、混音、3D 空间化、效果链、流式播放、后台解码、资源与打包对接、热更新和调试可观测性。优先支持 Windows / Linux / macOS，iOS/Android 预留后续实现。

## 功能范围
- 音频类型：BGM、SFX、VO、环境、UI。
- 编解码：WAV、OGG(Vorbis)、MP3、FLAC、AAC、Opus。
- 流式与异步：大文件流式（BGM/长语音），解码线程/回放线程分离，Job/任务化队列。
- DSP/效果链：EQ、压缩、Limiter、Reverb、Delay、滤波、声像/包络；离线烘焙接口。
- 3D/空间化：HRTF、距离衰减、空气吸收、遮挡/遮蔽、房间声、阻尼、Doppler、监听器姿态。
- 混音/路由：多总线/子混音、侧链、Duck、优先级与语音上限管理。
- 采样率/缓冲：动态采样率、重采样，低延迟 vs 省电模式。
- 后端：WASAPI/XAudio2、CoreAudio、ALSA/PulseAudio、AAudio/OpenSL（可切换/回退），ASIO 占位。
- 资源与管线：与 okn-asset 对接导入/压缩/打包/变体；DRM/加密流占位。
- 平台钩子：前后台/焦点/音量键由 okn-platform 事件钩子承接。
- 可观测性：日志、性能统计（XRuns/underrun）、波形/频谱可视化 Hook。
- 内存：对接 okn-memory（池/arena），大缓冲可用平台 VM。

## 目录结构（概要）
- `include/okn/audio/`：公共 API、配置、后端接口、混音/语音/总线、DSP、流式、解码、重采样、IO、内存/Job 适配、资产桥接、热更新、DRM、本地化、日志/剖析/指标、CLI 命令。
- `src/`：与头文件对应的实现。
- `samples/`：播放、空间化、效果、流式、CLI 示例。
- `tests/`：后端、混音、DSP、流式、解码、重采样、热更新、DRM、CLI 测试占位。
- `CMakeLists.txt`：主工程与 samples/tests 子目录。

## CMake 选项
- `BUILD_SAMPLES` (ON/OFF) 构建示例
- `BUILD_TESTS` (ON/OFF) 构建测试
- `OKN_AUDIO_ENABLE_STREAMING` (ON/OFF) 流式/长音频
- `OKN_AUDIO_ENABLE_DSP` (ON/OFF) 效果链
- `OKN_AUDIO_ENABLE_SPATIAL` (ON/OFF) 空间化/HRTF
- `OKN_AUDIO_ENABLE_BACKENDS` (ON/OFF) 平台后端
- `OKN_AUDIO_ENABLE_HOTRELOAD` (ON/OFF) 热更新
- `OKN_AUDIO_ENABLE_DRM` (ON/OFF) DRM/加密流占位
- `OKN_AUDIO_ENABLE_CLI` (ON/OFF) CLI 工具
- `OKN_AUDIO_ENABLE_PROFILE_HOOKS` (ON/OFF) 剖析钩子
- `OKN_AUDIO_ENABLE_LOG_HOOKS` (ON/OFF) 日志钩子
- `OKN_AUDIO_ENABLE_MEMORY_HOOKS` (ON/OFF) 分配器钩子

## 构建
```bash
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build . -j
```

## 集成要点
- 后端可切换/回退，前后台/焦点/音量键通过 okn-platform 的 platform_hooks 交互。
- 异步/流式：解码/IO/上传可任务化，适配 okn-platform 的 Job/线程。
- 资源：asset_bridge/pack_bridge/variant_bridge 对接 okn-asset（导入/打包/多语言变体）。
- 内存：alloc_hooks/buffer_pool 对接 okn-memory；大缓冲可用平台 VM。
- 可观测性：log_hooks/profile_hooks/report/metrics 输出到上层监控或可视化工具。