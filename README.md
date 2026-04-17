# Fox API Layer (XR_APILAYER_FOX_apilayer)

## 简介

Fox API Layer 是一个符合 OpenXR 1.0 官方规范的 API Layer 框架项目。它作为一个透传（passthrough）层插入到 OpenXR 调用链中，拦截大部分 OpenXR 核心 API 调用并输出日志信息，以验证 API Layer 已成功链接到 OpenXR 函数调用链。所有实际的 OpenXR 功能仍由当前活跃的 OpenXR Runtime 实现。

## 特性

- 完整实现 OpenXR 1.0 核心 API 的拦截（约 50 个函数）
- 每个被拦截的 API 调用都会输出日志，确认 Layer 已成功链接
- 日志同时输出到文件和 Windows Debug Output（可通过 DebugView 查看）
- 虚函数架构，方便扩展自定义逻辑
- 符合 OpenXR Loader 规范的标准 JSON Manifest
- 提供安装/卸载 PowerShell 脚本

## 系统要求

- Windows 10/11 (x64)
- Visual Studio 2022 (v143 工具集)
- C++17 标准
- OpenXR SDK 头文件（已包含在 `external/OpenXR-SDK` 中）

## 快速开始

### 编译

1. 使用 Visual Studio 2022 打开 `fox_apilayer.sln`
2. 选择 `Debug|x64` 或 `Release|x64` 配置
3. 编译项目

### 安装

编译完成后，在输出目录中运行 PowerShell 脚本：

```powershell
# 当前用户安装（推荐）
.\Install-Layer.ps1

# 系统级安装（需管理员权限）
.\Install-Layer.ps1 -SystemWide
```

### 卸载

```powershell
.\Install-Layer.ps1 -Uninstall

# 或使用独立卸载脚本
.\Uninstall-Layer.ps1
```

### 临时禁用

设置环境变量即可临时禁用而不卸载：

```powershell
$env:DISABLE_XR_APILAYER_FOX_apilayer = "1"
```

## 查看日志

日志文件位于：
```
%LOCALAPPDATA%\fox_apilayer\logs\fox_apilayer.log
```

也可通过 [DebugView](https://learn.microsoft.com/en-us/sysinternals/downloads/debugview) 实时查看 Debug Output。

## 如何扩展

在 `layer.cpp` 中的 `FoxApiLayer` 类重写对应的虚函数即可添加自定义逻辑：

```cpp
XrResult xrEndFrame(XrSession session, const XrFrameEndInfo* frameEndInfo) override {
    // 在调用 Runtime 之前的自定义处理
    MyCustomPreProcessing(session, frameEndInfo);
    
    // 调用上游（Runtime 或下一个 Layer）
    XrResult result = OpenXrApi::xrEndFrame(session, frameEndInfo);
    
    // 在调用 Runtime 之后的自定义处理
    MyCustomPostProcessing(result);
    
    return result;
}
```

## 许可证

MIT License
