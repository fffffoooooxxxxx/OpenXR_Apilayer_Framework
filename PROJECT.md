# Fox API Layer 项目文档

## 项目概述

| 项目 | 说明 |
|------|------|
| **名称** | Fox API Layer (`XR_APILAYER_FOX_apilayer`) |
| **类型** | OpenXR 1.0 API Layer (Implicit) |
| **用途** | 调试/开发用途的日志透传 API Layer 框架 |
| **编译器** | Visual Studio 2022 (MSVC v143, C++17) |
| **目标平台** | Windows x64 |

---

## 目录结构

```
openxr_apilayer_framework/
├── fox_apilayer.sln                              # Visual Studio 解决方案
├── README.md                                     # 项目说明
├── PROJECT.md                                    # 本文档
│
├── fox_apilayer/                                 # 主项目目录
│   ├── XR_APILAYER_FOX_apilayer.vcxproj          # VS2022 项目文件
│   ├── XR_APILAYER_FOX_apilayer.vcxproj.filters  # VS 筛选器文件
│   ├── XR_APILAYER_FOX_apilayer.json             # OpenXR Layer JSON Manifest
│   ├── XR_APILAYER_FOX_apilayer.def              # DLL 导出定义
│   ├── pch.h / pch.cpp                           # 预编译头
│   ├── entry.cpp                                 # DLL 入口点 & Loader 接口
│   ├── dispatch.h / dispatch.cpp                 # API 分发表 & 基类
│   ├── fox_log.h / fox_log.cpp                   # 日志系统
│   └── layer.cpp                                 # Layer 实现（自定义逻辑入口）
│
├── scripts/                                      # 工具脚本
│   ├── Install-Layer.ps1                         # 注册 API Layer
│   └── Uninstall-Layer.ps1                       # 注销 API Layer
│
├── external/                                     # 外部依赖
│   ├── OpenXR-SDK/                               # OpenXR SDK 头文件
│   ├── OpenXR-SDK-Source/                        # OpenXR SDK 源码
│   ├── OpenXR-CTS/                               # OpenXR 合规测试套件
│   └── OpenXR-MixedReality/                      # OpenXR 混合现实示例
│
└── bin/                                          # 构建输出 (编译后生成)
    └── x64/
        ├── Debug/
        │   ├── XR_APILAYER_FOX_apilayer.dll      # Layer DLL
        │   ├── XR_APILAYER_FOX_apilayer.pdb      # 调试符号
        │   ├── XR_APILAYER_FOX_apilayer.json     # Manifest 副本
        │   ├── Install-Layer.ps1                 # 安装脚本副本
        │   └── Uninstall-Layer.ps1               # 卸载脚本副本
        └── Release/
            └── (同上)
```

---

## 架构设计

### 调用链架构

```
┌──────────────────────────────────┐
│  OpenXR Application              │
│  (调用 xrCreateInstance 等)       │
├──────────────────────────────────┤
│  OpenXR Loader                   │
│  (加载 API Layer 和 Runtime)      │
├──────────────────────────────────┤
│  Fox API Layer                   │ ◄── 本项目
│  (拦截 → 记录日志 → 转发)         │
├──────────────────────────────────┤
│  [其他 API Layer]                │
├──────────────────────────────────┤
│  OpenXR Runtime                  │
│  (实际功能实现)                    │
└──────────────────────────────────┘
```

### 代码架构

```
entry.cpp                          dispatch.h / dispatch.cpp         layer.cpp
┌──────────────────┐              ┌──────────────────────┐         ┌─────────────────┐
│ xrNegotiate...() │              │ class OpenXrApi      │         │ class FoxApiLayer│
│ xrCreateApi...() │──creates──►  │   (虚函数基类)        │◄─继承──│  : OpenXrApi     │
│ fox_xrXxx()      │──calls───►  │   存储上游函数指针     │         │  (重写虚函数)     │
│ trampolines      │              │   默认转发到上游       │         │  (自定义逻辑)     │
└──────────────────┘              └──────────────────────┘         └─────────────────┘
```

---

## 核心文件说明

### entry.cpp — DLL 入口点

- **`xrNegotiateLoaderApiLayerInterface()`**: OpenXR Loader 调用的第一个函数，用于版本协商。导出给 Loader，返回 Layer 的 `xrGetInstanceProcAddr` 和 `xrCreateApiLayerInstance` 回调。
- **`xrCreateApiLayerInstance()`**: Loader 调用此函数创建 XrInstance。Layer 在此初始化分发表，将上游函数指针存储到 `OpenXrApi` 对象中。
- **`fox_xrXxx()` 跳板函数**: 每个被拦截的 OpenXR API 都有一个对应的 C 函数，负责记录日志并调用 `OpenXrApi` 虚方法。
- **`fox_xrGetInstanceProcAddr()`**: Layer 的核心路由函数。Loader 通过此函数解析所有 OpenXR 函数指针。若函数被 Layer 包装，则返回跳板函数；否则转发给上游。

### dispatch.h / dispatch.cpp — 分发表

- **`OpenXrApi` 类**: 存储所有上游 OpenXR 函数指针，提供虚方法默认实现（直接转发到上游）。
- **`SetGetInstanceProcAddr()`**: 在 Instance 创建后被调用，通过上游的 `xrGetInstanceProcAddr` 解析并缓存所有函数指针。
- **单例模式**: `GetInstance()` / `ResetInstance()` 管理全局唯一的 Layer 实例。

### layer.cpp — 自定义逻辑

- **`FoxApiLayer` 类**: 继承 `OpenXrApi`，重写需要自定义处理的虚方法。
- **默认行为**: 当前实现仅在关键 API（如 `xrCreateInstance`, `xrCreateSession`, `xrGetSystem`）中记录额外日志。
- **扩展点**: 开发者在此文件中添加自定义拦截逻辑。

### fox_log.h / fox_log.cpp — 日志系统

- 日志文件: `%LOCALAPPDATA%\fox_apilayer\logs\fox_apilayer.log`
- 支持 4 个日志级别: `Debug`, `Info`, `Warning`, `Error`
- 同时输出到 `OutputDebugString()`（可通过 DebugView 查看）
- 线程安全（使用 `std::mutex`）
- 带时间戳格式: `[2026-04-17 10:30:45.123][INFO] message`

### XR_APILAYER_FOX_apilayer.json — Layer Manifest

OpenXR Loader 通过注册表找到此 JSON 文件来发现 API Layer：

```json
{
  "file_format_version": "1.0.0",
  "api_layer": {
    "name": "XR_APILAYER_FOX_apilayer",
    "library_path": ".\\XR_APILAYER_FOX_apilayer.dll",
    "api_version": "1.0",
    "implementation_version": "1",
    "description": "Fox OpenXR API Layer",
    "functions": {
      "xrNegotiateLoaderApiLayerInterface": "xrNegotiateLoaderApiLayerInterface"
    },
    "disable_environment": "DISABLE_XR_APILAYER_FOX_apilayer"
  }
}
```

---

## 拦截的 OpenXR API 列表

本 Layer 拦截了以下 OpenXR 1.0 核心 API（共 48 个函数）：

### Instance 管理
| 函数 | 日志级别 |
|------|---------|
| `xrDestroyInstance` | INFO |
| `xrGetInstanceProperties` | INFO |
| `xrPollEvent` | DEBUG |
| `xrResultToString` | DEBUG |
| `xrStructureTypeToString` | DEBUG |

### System
| 函数 | 日志级别 |
|------|---------|
| `xrGetSystem` | INFO |
| `xrGetSystemProperties` | INFO |
| `xrEnumerateEnvironmentBlendModes` | INFO |

### Session
| 函数 | 日志级别 |
|------|---------|
| `xrCreateSession` | INFO |
| `xrDestroySession` | INFO |
| `xrBeginSession` | INFO |
| `xrEndSession` | INFO |
| `xrRequestExitSession` | INFO |

### 帧循环
| 函数 | 日志级别 |
|------|---------|
| `xrWaitFrame` | DEBUG |
| `xrBeginFrame` | DEBUG |
| `xrEndFrame` | DEBUG |

### 空间
| 函数 | 日志级别 |
|------|---------|
| `xrEnumerateReferenceSpaces` | INFO |
| `xrCreateReferenceSpace` | INFO |
| `xrGetReferenceSpaceBoundsRect` | INFO |
| `xrCreateActionSpace` | INFO |
| `xrLocateSpace` | DEBUG |
| `xrDestroySpace` | INFO |

### 视图配置
| 函数 | 日志级别 |
|------|---------|
| `xrEnumerateViewConfigurations` | INFO |
| `xrGetViewConfigurationProperties` | INFO |
| `xrEnumerateViewConfigurationViews` | INFO |
| `xrLocateViews` | DEBUG |

### Swapchain
| 函数 | 日志级别 |
|------|---------|
| `xrEnumerateSwapchainFormats` | INFO |
| `xrCreateSwapchain` | INFO |
| `xrDestroySwapchain` | INFO |
| `xrEnumerateSwapchainImages` | DEBUG |
| `xrAcquireSwapchainImage` | DEBUG |
| `xrWaitSwapchainImage` | DEBUG |
| `xrReleaseSwapchainImage` | DEBUG |

### 路径
| 函数 | 日志级别 |
|------|---------|
| `xrStringToPath` | DEBUG |
| `xrPathToString` | DEBUG |

### 动作系统
| 函数 | 日志级别 |
|------|---------|
| `xrCreateActionSet` | INFO |
| `xrDestroyActionSet` | INFO |
| `xrCreateAction` | INFO |
| `xrDestroyAction` | INFO |
| `xrSuggestInteractionProfileBindings` | INFO |
| `xrAttachSessionActionSets` | INFO |
| `xrGetCurrentInteractionProfile` | INFO |
| `xrGetActionStateBoolean` | DEBUG |
| `xrGetActionStateFloat` | DEBUG |
| `xrGetActionStateVector2f` | DEBUG |
| `xrGetActionStatePose` | DEBUG |
| `xrSyncActions` | DEBUG |
| `xrEnumerateBoundSourcesForAction` | INFO |
| `xrGetInputSourceLocalizedName` | INFO |

### 触觉反馈
| 函数 | 日志级别 |
|------|---------|
| `xrApplyHapticFeedback` | INFO |
| `xrStopHapticFeedback` | INFO |

> **注意**: 高频调用的函数（如帧循环、空间定位、动作状态查询）使用 DEBUG 级别，避免日志过多。

---

## 注册表位置

API Layer 通过 Windows 注册表注册：

| 范围 | 注册表路径 |
|------|-----------|
| 当前用户 | `HKCU\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit` |
| 系统级 | `HKLM\SOFTWARE\Khronos\OpenXR\1\ApiLayers\Implicit` |

注册表值为 JSON Manifest 文件的完整路径，类型为 `REG_DWORD`，值 `0` 表示启用。

---

## 构建配置

| 配置项 | 值 |
|--------|-----|
| 目标平台 | x64 |
| C++ 标准 | C++17 |
| 工具集 | v143 (VS2022) |
| 输出类型 | DLL |
| 预编译头 | pch.h |
| 包含目录 | `$(ProjectDir)`, `$(SolutionDir)external\OpenXR-SDK\include`, `$(SolutionDir)external\OpenXR-SDK\src\common` |
| 链接库 | kernel32.lib, user32.lib, advapi32.lib |
| 导出函数 | `xrNegotiateLoaderApiLayerInterface`, `getVersionString` |

---

## 日志示例输出

```
========================================
[2026-04-17 10:30:45.100] XR_APILAYER_FOX_apilayer initialized
========================================
[2026-04-17 10:30:45.101][INFO] === xrNegotiateLoaderApiLayerInterface called ===
[2026-04-17 10:30:45.101][INFO] Loader API version range: 1.0 - 1.1
[2026-04-17 10:30:45.101][INFO] Layer negotiation successful! Layer version: 1, API version: 1.0.0
[2026-04-17 10:30:45.105][INFO] === xrCreateApiLayerInstance called for XR_APILAYER_FOX_apilayer ===
[2026-04-17 10:30:45.105][INFO] Application: MyVRApp (version 1)
[2026-04-17 10:30:45.105][INFO] Engine: CustomEngine (version 1)
[2026-04-17 10:30:45.105][INFO] Extension requested: XR_KHR_D3D11_enable
[2026-04-17 10:30:45.110][INFO] Instance created successfully: 1234567890
[2026-04-17 10:30:45.110][INFO] fox_apilayer successfully chained into OpenXR API call chain!
[2026-04-17 10:30:45.110][INFO] [FoxApiLayer] xrCreateInstance - layer is active and chained!
[2026-04-17 10:30:45.115][INFO] fox_apilayer -> xrGetSystem(formFactor=1)
[2026-04-17 10:30:45.115][INFO] [FoxApiLayer] xrGetSystem
[2026-04-17 10:30:45.115][INFO] [FoxApiLayer] System acquired: 1
[2026-04-17 10:30:45.120][INFO] fox_apilayer -> xrCreateSession
[2026-04-17 10:30:45.120][INFO] [FoxApiLayer] xrCreateSession - session being created
[2026-04-17 10:30:45.120][INFO] [FoxApiLayer] Session created successfully: 9876543210
```
