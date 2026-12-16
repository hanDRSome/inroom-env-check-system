# 基于 STM32的室内环境检测系统

## 1.技术与框架

### 1.1 软件使用
- STM32CubeMx
- Vscode 
### 1.2 环境框架
- Cmake
- arm-none-eabi
### 1.3 存储方式
- git 
- 本地

## 2.软件与硬件
### 2.1 项目框架

```text
project/
├── CMakeLists.txt              # 顶层构建配置
├── cmake/                      # CMake 模块和工具链配置
├── User/                       # 编译代码
│   ├── app
│   ├── driver
│   └── bsp
├── Core/                       # MCU 核心代码
│   ├── Inc/
│   ├── Src/
│   ├── startup/
│   └── cmsis/
├── Drivers/                    # STM32 HAL / 外设驱动
│   └── STM32xxxx_HAL_Driver/
├── docs/                       # 文档和开发说明
├── tools/                      # 脚本、烧录工具
├── build/                      # 编译输出目录
├── .gitignore
├── README.md
└── .vscode                     # 环境配置
```
### 2.2 用户工作区
├── User/       
│   ├── app
│   ├── driver
│   └── bsp
### 2.3 硬件配置
- MQ-2
    data_pin: PA0
- SR501
    data_pin: PA1
- DHT11
    data_pin: PA2
- BH1750
    scl_pin: PB0
    sda_pin: PB1
- OLED
    scl_pin: PB7
    sda_pin: PB6
- fan
    pwm_pin: PA6
- DCDC-5V
- LDO-3.3V
- BATTERY
    3.7V锂电池
- OSC 
    8MHz
- LED
    PB9 8 
- 按键
    PB5 4 3 A15
## 3.目的
### 3.1 特点
- 可移植
- 高效率
- 可生产

### 3.2 要求
- 采集：
    人的经过
    烟雾的浓度
    温度，湿度
- 处理：
    灯光的开关
    风扇的速度
    防烟警告
- 控制
    手动调风,开关灯

### 3.3 问题
- 烟雾的阈值的取值
- 系统的启动开关的缺失
- 风扇的空间设计
- 蓝牙的原理图设计错误
- 缺失光亮判断控制灯光

### 3.4 下一次任务
- 光亮判断
- 风扇优化
- 烟雾阈值
- 任务分离