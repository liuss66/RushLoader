# RushLoader

RushLoader 是一个 Windows 桌面快捷启动器。主界面是一个圆形菜单，分为 6 个分区，每个分区可以配置 6 个应用、文件或文件夹。

## 功能

- 全局快捷键呼出主界面，默认 `Alt+F1`
- 6 个分区，每个分区 6 个启动项
- 系统托盘菜单
- 开机自启动
- 启动音效和悬停音效
- 自定义分区名称、启动项名称、路径、图标大小和 Logo

## 构建

当前发布分支是 Qt 版本，使用 qmake 工程文件：

```powershell
qmake RushLoader.pro
mingw32-make
```

依赖：

- Qt 5
- Qt Widgets
- Qt Multimedia
- Windows 平台

`qxtglobalshortcut5` 已作为源码随项目提交，用于全局快捷键。

## 配置文件

程序运行后会在当前工作目录生成 `config.ini`，该文件是本机配置，不应提交到仓库。
