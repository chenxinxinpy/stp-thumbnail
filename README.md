# STPThumbnailHandler - STEP文件缩略图预览

在Windows 11文件资源管理器中为STP/STEP格式的3D模型生成缩略预览图。

## 系统要求

- Windows 10/11 (64位)
- Visual Studio 2022 或更高版本
- CMake 3.16+
- OpenCascade 7.6.0+

## 项目结构

```
stpyulan/
├── CMakeLists.txt          # CMake构建配置
├── register.bat            # 安装脚本（需要管理员权限）
├── unregister.bat          # 卸载脚本
├── README.md               # 本文档
└── src/
    ├── DllMain.cpp          # DLL入口点
    ├── ComPtr.h            # COM智能指针辅助类
    ├── StepRenderer.h      # STEP渲染器头文件
    ├── StepRenderer.cpp    # STEP渲染器实现（使用OpenCascade）
    ├── StepThumbnailProvider.h  # 缩略图提供者头文件
    ├── StepThumbnailProvider.cpp # 缩略图提供者实现
    └── STPThumbnailHandler.def  # DLL导出定义
```

## 构建步骤

### 1. 安装OpenCascade

从 https://dev.opencascade.org/release 下载OpenCascade 7.6.0或更高版本。

推荐安装到: `C:\OpenCascade`

### 2. 配置CMake

```bash
# 创建构建目录
mkdir build
cd build

# 配置CMake
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DOPENCASCADE_DIR=C:\OpenCascade\cmake ^
    ..

# 或者使用命令行构建
cmake --build . --config Release
```

### 3. 构建项目

```bash
cmake --build . --config Release
```

生成的DLL将位于: `build\bin\STPThumbnailHandler.dll`

### 4. 安装

1. 以管理员身份运行 `register.bat`
2. 重启Windows资源管理器或注销后重新登录

### 5. 测试

打开文件资源管理器，导航到包含.stp或.step文件的文件夹，应该能看到3D模型的缩略预览图。

## 卸载

以管理员身份运行 `unregister.bat`

## 工作原理

1. **Shell扩展**: 通过实现`IThumbnailProvider`接口，Windows文件资源管理器可以请求我们的DLL生成缩略图
2. **文件加载**: 使用OpenCascade的STEPControlSTEP/ST_Reader读取P文件
3. **3D渲染**: 使用OpenCascade的V3d视图进行3D渲染
4. **位图输出**: 将渲染结果转换为Windows HBITMAP返回给Shell

## 已知问题

- 当前渲染实现为简化版本，实际生产环境需要完善OpenCascade 3D视图渲染
- 需要正确配置OpenCascade的路径才能编译
- 某些复杂的STEP文件可能加载失败

## 技术参考

- [Windows Shell扩展开发文档](https://docs.microsoft.com/en-us/windows/win32/shell/shell-extensions)
- [OpenCascade官方文档](https://dev.opencascade.org/doc/overview/html/index.html)
- [Thumbnail Provider实现](https://docs.microsoft.com/en-us/windows/win32/shell/how-to-implement-thumbnail-providers)

## 许可证

MIT License
