# STP Thumbnail Handler

Windows Shell 扩展，用于在 Windows Explorer 中显示 STEP/STP 3D 文件的缩略图预览。

## 功能特性

- 在 Windows Explorer 中直接预览 STEP/STP 文件的 3D 模型缩略图
- 使用 GDI+ 进行高性能图片渲染
- 使用 trimesh + stl-thumb 进行 3D 模型渲染
- 支持 Windows 10/11 (64位)

## 系统要求

- Windows 10/11 64位
- Python 3.12 (可选，安装程序会自动检测)
- stl-thumb (可选，安装程序会自动检测)
- Visual C++ Runtime 2019

## 安装方法

### 方法一：使用安装程序（推荐）

1. 下载最新版本
2. 右键 `Install.bat` → "以管理员身份运行"
3. 按照提示完成安装

### 方法二：手动安装

1. 安装 Python 3.12
2. 安装 stl-thumb
3. 复制 `STPThumbnailHandler.dll` 和 `step_thumbnail.py` 到安装目录
4. 以管理员身份运行注册命令：
   ```powershell
   regsvr32 "C:\Program Files\STP Thumbnail Handler\STPThumbnailHandler.dll"
   ```

## 卸载方法

1. 以管理员身份运行 `Install.ps1 -Uninstall`
2. 或者使用 Windows "设置" → "应用" 卸载

## 使用方法

安装完成后，直接在 Windows Explorer 中浏览 STEP/STP 文件夹即可看到缩略图预览。

如果缩略图没有显示，可以尝试：
1. 按 F5 刷新
2. 重启 Windows Explorer
3. 运行 `ie4uinit.exe -show` 刷新缩略图缓存

## 依赖项

- Python 3.12: 用于加载和转换 STEP 文件
- stl-thumb: 用于渲染 3D 模型为图片
- Visual C++ Runtime 2019: 运行时库

安装程序会自动检测并安装缺少的依赖项。

## 已知问题

- 首次安装后可能需要等待几秒钟才能看到缩略图
- 如果缩略图显示为方块，请尝试刷新 Windows Explorer

## 技术细节

- CLSID: `{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}`
- 文件类型: `.stp`, `.step`
- 架构: x64 (64位)

## 版本历史

### v1.0
- 初始版本
- 使用 Python + trimesh + stl-thumb 渲染方案
- 使用 GDI+ 加载图片

## 许可证

MIT License

## 作者

stpyulan
