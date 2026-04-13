# Elevator Qt Project

Qt Widgets 电梯项目，结构保持前端 / 后端分层。

## 目录结构

- `src/frontend` / `include/frontend`
  Qt 窗口、页面布局、交互和楼层墙。
- `src/backend` / `include/backend`
  电梯业务逻辑、状态管理和控制器封装。
- `include/shared`
  前后端共享的枚举和状态结构。
- `build/qt`
  编译输出和运行依赖。
- `scripts/build.ps1`
  实际构建脚本。
- `build.ps1`
  根目录构建入口。

## 构建

```powershell
powershell -ExecutionPolicy Bypass -File D:\Elevator\build.ps1
```

生成程序：`D:\Elevator\build\qt\ElevatorQt.exe`
