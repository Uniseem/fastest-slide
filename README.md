# MISSIL - Brachistochrone Curve Solver

[中文](#中文)

## Overview
MISSIL is a Qt-based desktop application that solves and visualizes the Brachistochrone problem - finding the curve of fastest descent between two points under uniform gravity. The application computes both numerical solutions and the theoretical cycloid curve, providing comparative analysis and animated visualization.

## Features
- **Dual Solution Methods**: Computes both numerical approximation and exact cycloid solution
- **Interactive Visualization**: Animated plotting of the brachistochrone curve using QCustomPlot
- **Comparative Analysis**: Compares time results between numerical and theoretical solutions
- **Parameter Control**: Adjustable height, width, and resolution parameters
- **Real-time Animation**: Visual representation of the curve generation process

## Mathematical Background
The Brachistochrone problem is a classical problem in calculus of variations: find the shape of the curve down which a bead sliding from rest and accelerated by gravity will slip (without friction) from one point to another in the least time.

### Solutions Provided
1. **Numerical Solution**: Uses a discretized approach with binary search to approximate the fastest path
2. **Theoretical Solution**: The exact solution is a cycloid curve with parametric equations:
   - `x = a(θ - sinθ)`
   - `y = a(1 - cosθ)`
   - Total time: `t = θ√(a/g)`

## Installation

### Prerequisites
- Qt 6.8.2 or higher
- MinGW 64-bit compiler (Windows)
- qmake build system
- QCustomPlot library (included)

### Build Instructions
1. Open the project file `MISSIL.pro` in Qt Creator
2. Configure with MinGW 64-bit kit
3. Build the project (Debug or Release)
4. Run the executable `MISSIL.exe`

### Running Pre-built Version
The `fastest_slide发行版/` directory contains a standalone Windows executable with all required Qt dependencies.

## Usage
1. Launch the application
2. Enter the parameters:
   - **H**: Vertical height between points
   - **W**: Horizontal width between points  
   - **n**: Number of segments for numerical approximation
3. Click "计算" to compute both solutions
4. View the results:
   - Numerical solution time
   - Theoretical cycloid time
   - Visual comparison of both curves
5. Watch the animated curve generation

## Algorithms

### Numerical Solution (`solveBrachistochrone`)
1. Discretizes the vertical height into `n` segments
2. Uses binary search to find optimal parameter `c`
3. Computes velocity at each segment: `v = √(2*g*i*h)`
4. Calculates horizontal positions using iterative formula
5. Integrates time along the discretized path

### Theoretical Solution (`GetTime`)
1. Uses Newton's method to solve cycloid parameters `a` and `θ`
2. Solves system: `W = a(θ - sinθ)`, `H = a(1 - cosθ)`
3. Computes total time: `t = θ√(a/g)`
4. Generates cycloid points for visualization

## Project Structure
```
MISSIL源码/
├── main.cpp              # Application entry point
├── mainwindow.cpp/h/ui   # Main window implementation
├── qcustomplot.cpp/h     # Custom plotting library
├── MISSIL.pro           # Qt project file
└── README.md           # This file
```

## Physics Parameters
- Gravity acceleration: `g = 9.8 m/s²`
- Numerical tolerance: `1e-10`
- Maximum iterations: `1000` (Newton's method)

## License
This project is available for educational and personal use.

## Contributing
Feel free to fork the repository and submit pull requests for improvements.

---

<a id="中文"></a>
# MISSIL - 最速降线求解器

## 概述
MISSIL 是一个基于 Qt 的桌面应用程序，用于求解和可视化最速降线问题——在均匀重力作用下寻找两点之间下降最快的曲线。该应用程序计算数值解和理论摆线曲线，提供对比分析和动画可视化。

## 功能特点
- **双重求解方法**：计算数值近似解和精确摆线解
- **交互式可视化**：使用 QCustomPlot 的最速降线曲线动画绘制
- **对比分析**：比较数值解和理论解的时间结果
- **参数控制**：可调节的高度、宽度和分辨率参数
- **实时动画**：曲线生成过程的可视化表示

## 数学背景
最速降线问题是变分法中的经典问题：寻找一条曲线，使得在重力作用下从静止开始滑动的珠子（无摩擦）从一点滑到另一点的时间最短。

### 提供的解法
1. **数值解法**：使用离散化方法和二分搜索近似最快路径
2. **理论解法**：精确解是摆线曲线，参数方程为：
   - `x = a(θ - sinθ)`
   - `y = a(1 - cosθ)`
   - 总时间：`t = θ√(a/g)`

## 安装

### 环境要求
- Qt 6.8.2 或更高版本
- MinGW 64位编译器（Windows）
- qmake 构建系统
- QCustomPlot 库（已包含）

### 编译步骤
1. 在 Qt Creator 中打开项目文件 `MISSIL.pro`
2. 使用 MinGW 64位套件配置项目
3. 构建项目（Debug 或 Release 版本）
4. 运行可执行文件 `MISSIL.exe`

### 运行预编译版本
`fastest_slide发行版/` 目录包含独立的 Windows 可执行文件及其所需的 Qt 依赖库。

## 使用方法
1. 启动应用程序
2. 输入参数：
   - **H**：两点之间的垂直高度
   - **W**：两点之间的水平宽度
   - **n**：数值近似的分段数量
3. 点击"计算"计算两种解法
4. 查看结果：
   - 数值解时间
   - 理论摆线时间
   - 两种曲线的视觉对比
5. 观看曲线生成的动画

## 算法

### 数值解法（`solveBrachistochrone`）
1. 将垂直高度离散化为 `n` 个段
2. 使用二分搜索找到最优参数 `c`
3. 计算每个段的速度：`v = √(2*g*i*h)`
4. 使用迭代公式计算水平位置
5. 沿离散路径积分时间

### 理论解法（`GetTime`）
1. 使用牛顿法求解摆线参数 `a` 和 `θ`
2. 求解方程组：`W = a(θ - sinθ)`, `H = a(1 - cosθ)`
3. 计算总时间：`t = θ√(a/g)`
4. 生成摆线点用于可视化

## 项目结构
```
MISSIL源码/
├── main.cpp              # 应用程序入口点
├── mainwindow.cpp/h/ui   # 主窗口实现
├── qcustomplot.cpp/h     # 自定义绘图库
├── MISSIL.pro           # Qt 项目文件
└── README.md           # 本文件
```

## 物理参数
- 重力加速度：`g = 9.8 m/s²`
- 数值容差：`1e-10`
- 最大迭代次数：`1000`（牛顿法）

## 许可证
本项目可用于教育和个人用途。

## 贡献
欢迎 fork 本仓库并提交改进的 pull request。