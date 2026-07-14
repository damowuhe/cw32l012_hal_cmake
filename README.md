# CW32L012 HAL 库 — CMake + GCC + pyOCD 工程模板

[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![MCU](https://img.shields.io/badge/MCU-CW32L012C8T6-green)](https://www.whxy.com)
[![Core](https://img.shields.io/badge/Core-Cortex--M0+-lightgrey)]()

**武汉芯源 CW32L012 的 STM32 HAL 风格硬件抽象层**，API 对标 STM32F1 HAL，CMake + GCC + pyOCD + VSCode 一键调试。

> **免责声明**：本项目仅供学习参考，使用过程中出现的任何问题作者不承担任何责任。

---

## 一、这是什么

CW32L012 是武汉芯源出品的一款 Cortex-M0+ 低功耗 MCU，主频最高 96MHz，64KB Flash，8KB RAM。

这个项目把 CW32L012 的寄存器操作封装成了 **STM32 HAL 风格的 API**。如果你之前用过 STM32CubeMX 生成的代码，迁移过来几乎零学习成本。

## 二、你需要准备什么

### 硬件

| 东西 | 说明 |
|------|------|
| CW32L012 开发板 | 官方 StartKit（LED 在 PB08/PB09）或社区最小系统板（LED 在 PC13） |
| CMSIS-DAP 调试器 | 任何 DAPLink 兼容的都行 |
| USB 转串口（可选） | 看串口输出用 |

### 软件

| 工具 | 版本 | 怎么装 |
|------|------|--------|
| CMake | ≥ 3.22 | `winget install Kitware.CMake` |
| arm-none-eabi-gcc | ≥ 12.2 | [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) 下载，解压到 `E:/STM32_Projects/arm-gnu-toolchain-15.2...` |
| Python | ≥ 3.9 | `winget install Python.Python` |
| pyOCD | ≥ 0.42 | `pip install pyocd pyelftools` |
| VSCode | 最新 | `winget install Microsoft.VisualStudioCode` |
| Cortex-Debug 插件 | 最新 | VSCode 扩展商店搜 `cortex-debug` |

### 环境变量

把 ARM 工具链的 `bin` 目录加到系统 PATH：

```
E:\STM32_Projects\arm-gnu-toolchain-15.2.rel1-mingw-w64-x86_64-arm-none-eabi\bin
```

或者改 `.vscode/launch.json` 里的 `toolchainPath` 指向你实际的路径。

## 三、怎么用

### 1. 克隆项目

```bash
git clone https://github.com/damowuhe/cw32l012-hal-cmake.git
cd cw32l012-hal-cmake
```

### 2. 编译

```bash
cmake --preset Debug
cmake --build build/Debug
```

输出：
```
Memory region  Used Size  Region Size  %age Used
RAM:           2088 B     8 KB         25.49%
FLASH:         3060 B     64 KB        4.67%
```

### 3. 烧录

把 CMSIS-DAP 调试器接上 CW32 板子的 SWD 口（PA13/SWDIO, PA14/SWCLK, GND, 3.3V），然后：

```bash
python flash_cw32.py
```

看到 `Verify SP=0x20002000 OK` 就说明烧录成功了。

### 4. 调试（VSCode 一键）

打开 VSCode，按 **F5**，会自动：

1. 编译
2. 烧录
3. 启动 pyOCD GDB 服务器
4. 停在 `HAL_GPIO_TogglePin` 这一行

之后：

| 按键 | 作用 |
|------|------|
| **F5** | 继续运行（LED 自由闪烁） |
| **F10** | 单步跳过 |
| **F11** | 单步进入 |
| **Shift+F11** | 跳出当前函数 |
| 鼠标悬停 | 看变量值 |
| 左侧 PERIPHERALS 面板 | 看外设寄存器（已加载 SVD） |

> **注意**：每次改了代码都要重新烧录。如果只是调试同一份固件，按 F5 就行。

## 四、代码怎么写（教程）

### 最简例子：LED 闪烁

`Core/Src/main.c`：

```c
#include "main.h"
#include "gpio.h"

void SystemClock_Config(void);

int main(void)
{
    SystemClock_Config();  // HSI 96MHz
    HAL_Init();            // 配置 SysTick 1ms
    MX_GPIO_Init();       // 初始化 GPIO

    while (1) {
        HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);  // 翻转 LED
        HAL_Delay(500);                              // 等 500ms
    }
}
```

`Core/Src/gpio.c`：

```c
#include "gpio.h"

void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOC_CLK_ENABLE();   // 开 GPIOC 时钟

    gpio.Pin   = LED_Pin;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;  // 推挽输出
    gpio.Pull  = GPIO_NOPULL;
    HAL_GPIO_Init(LED_GPIO_Port, &gpio);
}
```

`Core/Inc/main.h`：

```c
#include "cw32l012_hal.h"

#define LED_Pin       GPIO_PIN_13
#define LED_GPIO_Port CW_GPIOC
```

### 改 LED 引脚

如果你用的是**官方 StartKit**（LED 在 PB08），改 `main.h`：

```c
#define LED_Pin       GPIO_PIN_8
#define LED_GPIO_Port CW_GPIOB
```

然后 `gpio.c` 里时钟也改：

```c
__HAL_RCC_GPIOB_CLK_ENABLE();
```

### 改主频

`SystemClock_Config()` 里改两处就行：

| 想要的主频 | HSIDivider | FlashLatency |
|-----------|------------|-------------|
| 96MHz | `RCC_HSI_DIV1` | `FLASH_LATENCY_3` |
| 48MHz | `RCC_HSI_DIV2` | `FLASH_LATENCY_1` |
| 24MHz | `RCC_HSI_DIV4` | `FLASH_LATENCY_0` |
| 8MHz | `RCC_HSI_DIV12` | `FLASH_LATENCY_0` |

```c
void SystemClock_Config(void)
{
    // 1. 先设 Flash 等待周期（提频前必须先做！）
    uint32_t cr2 = CW_SYSCTRL->CR2 & 0xFFFFU;
    cr2 = (cr2 & ~(7UL << 4)) | (1UL << 4);  // 1WS for 48MHz
    CW_SYSCTRL->CR2 = 0x5A5A0000U | cr2;

    // 2. 配置 HSI
    RCC_OscInitTypeDef osc = {0};
    osc.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState        = RCC_HSI_ON;
    osc.HSIDivider      = RCC_HSI_DIV2;   // 48MHz
    HAL_RCC_OscConfig(&osc);

    // 3. 总线时钟
    RCC_ClkInitTypeDef clk = {0};
    clk.ClockType      = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_HSI;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_1);
}
```

### 串口打印

```c
#include "usart.h"

extern UART_HandleTypeDef huart1;

int main(void)
{
    SystemClock_Config();
    HAL_Init();
    MX_USART1_UART_Init();   // PA9=TX, PA10=RX, 115200

    char msg[] = "Hello CW32!\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t *)msg, sizeof(msg)-1, 1000);
    // ...
}
```

### HAL API 速查

```c
// === GPIO ===
HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);
HAL_GPIO_WritePin(GPIOx, Pin, GPIO_PIN_SET);   // 写高
HAL_GPIO_WritePin(GPIOx, Pin, GPIO_PIN_RESET); // 写低
HAL_GPIO_TogglePin(GPIOx, Pin);                 // 翻转
HAL_GPIO_ReadPin(GPIOx, Pin);                   // 读

// === 时钟 ===
__HAL_RCC_GPIOA_CLK_ENABLE();   // 开 GPIOA 时钟
__HAL_RCC_UART1_CLK_ENABLE();   // 开 UART1 时钟
__HAL_RCC_TIM1_CLK_ENABLE();   // 开 TIM1 时钟
__HAL_RCC_SPI1_CLK_ENABLE();   // 开 SPI1 时钟
__HAL_RCC_I2C1_CLK_ENABLE();   // 开 I2C1 时钟
__HAL_RCC_ADC1_CLK_ENABLE();   // 开 ADC 时钟

// === 系统 ===
HAL_Init();            // 配置 SysTick，1ms 中断
HAL_Delay(1000);       // 阻塞等 1000 毫秒
uint32_t t = HAL_GetTick();  // 获取系统 tick（毫秒）
```

## 五、项目文件结构

```
cw32l012-hal-cmake/
├── CMakeLists.txt               # CMake 主配置
├── CMakePresets.json            # 预设（Debug/Release）
├── flash_cw32.py                # 烧录脚本（pyOCD）
├── cw32l012_flash.ld            # 链接脚本（Flash 64KB, RAM 8KB）
├── cw32l012.svd                 # SVD 外设寄存器描述（调试用）
├── startup_cw32l012x8.s        # 启动汇编（向量表 + Reset_Handler）
│
├── .vscode/
│   ├── launch.json              # Cortex-Debug 调试配置
│   └── tasks.json               # 一键编译+烧录任务
│
├── cmake/
│   ├── cw32cubemx/CMakeLists.txt # HAL 库源文件列表
│   └── gcc-arm-none-eabi.cmake   # ARM 工具链配置
│
├── Core/
│   ├── Inc/
│   │   ├── main.h               # HAL 总头文件 + LED 引脚宏
│   │   ├── gpio.h               # MX_GPIO_Init 声明
│   │   └── cw32l012_it.h       # 中断函数声明
│   └── Src/
│       ├── main.c               # 主函数 + 时钟配置
│       ├── gpio.c               # GPIO 初始化
│       ├── cw32l012_it.c       # SysTick / HardFault 中断处理
│       ├── cw32l012_hal_msp.c  # HAL MSP 初始化
│       ├── syscalls.c           # newlib 系统调用（_write 等）
│       └── sysmem.c             # _sbrk 堆管理
│
└── Drivers/
    ├── CMSIS/cw32l012/          # CMSIS-Core + 设备头文件（cw32l012.h）
    └── CW32L0xx_HAL_Driver/
        ├── Inc/                  # HAL 模块头文件
        └── Src/                  # HAL 模块源文件
```

## 六、常见问题

### 1. 烧录失败 "already open"

上一次调试没正常退出，pyOCD 还占着 USB。杀掉重来：

```bash
taskkill /F /IM pyocd.exe
python flash_cw32.py
```

### 2. 调试时卡在 `HardFault_Handler`

通常是 GPIO 时钟没开就去访问 GPIO 寄存器了。检查 `__HAL_RCC_xxx_CLK_ENABLE()` 有没有调。

### 3. 调试时卡在 `HAL_Delay` 里的 `while` 循环

这是**正常的**！HAL_Delay 就是在等 SysTick 中断累加 tick。按 F5 继续运行就行。

### 4. LED 不亮

CW32 的 GPIO 方向和 STM32 **相反**：`DIR=0` 是输出，`DIR=1` 是输入。另外 CW32 默认是模拟模式，必须先把 `ANALOG` 位清零。HAL GPIO 驱动已经处理了这些。

### 5. 为什么不用 OpenOCD

这个项目最初用的是 AT32 专用 OpenOCD 版本，它的 flash 驱动不兼容 CW32L012（会去读 AT32 特有的地址导致失败）。后来换成 pyOCD，通过自定义 Python 脚本直接操作 CW32 的 Flash 控制器。如果你有支持 CW32 的 OpenOCD 版本，也可以换回去。

### 6. NVIC_SetPriority 会导致 HardFault

CW32L012 的 Cortex-M0+ 实现中，`SCB->SHP` 寄存器不可写（写进去就死机）。`HAL_Init()` 里已经绕过了这个问题，直接用寄存器配置 SysTick。

## 七、已知限制

- **TIM / SPI / I2C / ADC 的 HAL 驱动是空壳**，返回 HAL_OK 但不操作硬件。需要用到的话要自己实现。
- **不支持 HSE 外部晶振**（代码里有框架但没测过）。
- **仅支持 CMSIS-DAP 调试器**，J-Link / ST-Link 没测过。

## 八、许可

MIT License © 2025 damowuhe

## 参考

- [CW32L012 用户手册](https://www.whxy.com)
- [pyOCD 文档](https://pyocd.io)
- [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads)
- [Cortex-Debug 插件](https://github.com/Marus/cortex-debug)
