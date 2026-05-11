# QtImageViewer

Qt 5.15.2 + OpenCV 4.8 图片查看器示例工程，目标环境为 Windows、VS2022、Qt 5.15.2 msvc2019_64。

## 功能

- 通过 OpenCV 读取图片文件并转换为 Qt 图像显示。
- 支持打开常见图片格式。
- 支持放大、缩小、原始大小、适应窗口。
- 读取文件时先使用 Qt 读取字节，再交给 OpenCV 解码，便于处理 Windows 中文路径。

## Windows Release 构建

请先安装：

- Qt 5.15.2 msvc2019_64
- Visual Studio 2022 C++ 桌面开发工具
- OpenCV 4.8 Windows 版本，默认路径示例：`C:/opencv/build`

在 VS2022 x64 Native Tools Command Prompt 中执行：

```bat
set OPENCV_DIR=C:/opencv/build
"D:\Qt\5.15.2\msvc2019_64\bin\qmake.exe" ImageViewer.pro -spec win32-msvc "CONFIG+=release"
nmake release
```

如果使用 Qt 自带 jom，也可以执行：

```bat
set OPENCV_DIR=C:/opencv/build
"D:\Qt\5.15.2\msvc2019_64\bin\qmake.exe" ImageViewer.pro -spec win32-msvc "CONFIG+=release"
"D:\Qt\Tools\QtCreator\bin\jom.exe" release
```

也可以在 VS2022 x64 Native Tools Command Prompt 中直接运行：

```bat
build_release_vs2022.bat
```

生成文件位于 `release\QtImageViewer.exe`。Release 构建时 `.pro` 会尝试把 `opencv_world480.dll` 复制到 `release` 目录；Qt 运行库可以用 `windeployqt` 部署：

```bat
"D:\Qt\5.15.2\msvc2019_64\bin\windeployqt.exe" --release release\QtImageViewer.exe
```

如果 OpenCV 安装在其他位置，请调整 `OPENCV_DIR` 环境变量。
