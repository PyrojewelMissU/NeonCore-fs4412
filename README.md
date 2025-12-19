# 赛博朋克控制台 - 项目部署指南

## 项目概述

这是一个嵌入式系统项目，包含：
- **Qt5桌面应用**：具有赛博朋克风格UI，支持AI聊天、语音识别、串口通信
- **ARM裸机固件**：运行在FS4412开发板上，支持LED控制、蜂鸣器、传感器读取

---

## 一、Qt应用部署

### 1.1 环境要求
- Qt 5.x（建议5.12+）
- Qt Creator（可选）
- 编译器：MinGW（Windows）或 GCC（Linux/Mac）
- 所需Qt模块：
  - Qt5Core
  - Qt5Gui
  - Qt5Widgets
  - Qt5SerialPort
  - Qt5Multimedia
  - Qt5Network

### 1.2 配置百度API密钥

**重要**：在使用AI聊天和语音识别功能前，必须配置百度API密钥。

#### 文心一言AI聊天（新版本）

文心一言已改为只使用一个 **API Key**（不再需要 Secret Key）。

1. 打开 [pro/aichat.cpp](pro/aichat.cpp)
2. 找到构造函数 `AIChat::AIChat`（第15-16行）
3. 替换默认密钥：
```cpp
m_apiKey = "your_api_key_here";  // 替换为您的API Key
```

或者在 [pro/widget_new.cpp](pro/widget_new.cpp) 中动态设置：
```cpp
aichat->setApiKey("your_api_key");  // 取消注释并替换
```

#### 语音识别

4. 打开 [pro/httppost.h](pro/httppost.h)
5. 替换百度语音识别密钥（第15-16行）：
```cpp
const QString client_id = "your_client_id";           // 替换
const QString client_secret = "your_client_secret";   // 替换
```

**如何获取密钥**：
1. 访问 [百度智能云千帆大模型平台](https://console.bce.baidu.com/qianfan/)
2. 创建应用：
   - **文心一言**：创建应用后获取 API Key（一个密钥即可）
   - **语音识别**：创建应用后获取 client_id 和 client_secret（两个密钥）
3. 将获取的密钥填入对应位置

### 1.3 配置串口

打开 [pro/serialport.cpp](pro/serialport.cpp)，修改串口名称：
```cpp
pserial->setPortName("COM5");  // Windows上修改为实际串口号，如COM3
// Linux: "/dev/ttyUSB0"
// Mac: "/dev/cu.usbserial-xxx"
```

### 1.4 编译Qt项目

**方法1：使用Qt Creator**
1. 打开Qt Creator
2. 文件 → 打开文件或项目 → 选择 `pro/pro.pro`
3. 配置构建套件（Kit）
4. 点击左下角绿色三角形运行

**方法2：命令行编译**
```bash
cd pro
qmake pro.pro
make         # Linux/Mac
mingw32-make # Windows MinGW
```

生成的可执行文件：
- Windows: `pro/release/pro.exe`
- Linux: `pro/pro`

---

## 二、ARM固件部署

### 2.1 环境要求
- 交叉编译工具链：`arm-none-eabi-gcc`
- Make工具
- FS4412开发板
- USB转串口线（连接PC与开发板）
- TFTP服务器（可选，用于网络加载）

### 2.2 安装交叉编译工具链

**Ubuntu/Debian**:
```bash
sudo apt-get install gcc-arm-none-eabi
```

**Windows**:
下载并安装 [GNU Arm Embedded Toolchain](https://developer.arm.com/downloads/-/gnu-rm)

### 2.3 编译ARM固件

```bash
cd fs4412-project-full
make
```

成功后生成：
- `fs4412.elf` - 带符号的可执行文件（用于调试）
- `fs4412.bin` - 二进制文件（用于烧录）

**清理编译文件**:
```bash
make clean
```

### 2.4 部署到开发板

**方法1：TFTP网络加载**（推荐用于开发调试）
```bash
# 复制到TFTP目录
./run.sh

# 或手动复制
sudo cp fs4412.bin ~/fs4412/tftpboot/
```

然后在开发板U-Boot中：
```
tftp 40000000 fs4412.bin
go 40000000
```

**方法2：SD卡烧录**
1. 将 `fs4412.bin` 复制到SD卡
2. 使用开发板烧录工具烧写到指定地址

**方法3：USB下载**
使用厂商提供的下载工具（如DNW）通过USB直接下载

---

## 三、功能使用说明

### 3.1 连接硬件

1. 将USB转串口线连接到FS4412开发板的UART2接口
2. USB另一端连接到PC
3. 给开发板上电
4. 在PC设备管理器（Windows）或`ls /dev/tty*`（Linux）查看串口号

### 3.2 启动应用

1. 先启动ARM固件（开发板上电）
2. 启动Qt应用
3. Qt应用会自动连接配置的串口

**正常启动标志**：
- 开发板LED闪烁3次
- Qt应用状态栏显示"状态：就绪"

### 3.3 主要功能

#### A. AI聊天功能
1. 在"AI聊天"标签页
2. 输入框输入文字
3. 点击"发送"按钮或按Enter
4. 等待AI回复（通常2-5秒）
5. 点击"清空"可清除对话历史

#### B. 语音识别
1. 点击"按下录音"按钮并保持按住
2. 对着麦克风说话
3. 松开按钮
4. 自动识别并显示文本结果

#### C. LED控制
| 按钮 | 功能 |
|-----|------|
| LED全开 | 打开所有4个LED |
| LED全关 | 关闭所有LED |
| 流水灯 | LED依次点亮的动画效果 |
| 呼吸灯 | LED渐亮渐灭效果 |

#### D. 音乐播放
- 点击"播放音乐"：播放预设音乐
- 点击"停止音乐"：停止播放

#### E. 传感器读取
- 点击"读取传感器"：显示温度、光照等数据

### 3.4 通信协议

Qt → ARM指令示例：
```
LED_ON\n              # 打开所有LED
LED_FLOW[100]\n       # 流水灯模式，间隔100ms
SENSOR_READ[TEMP]\n   # 读取温度传感器
```

ARM → Qt响应示例：
```
[OK]LED ON executed\n
[DATA]TEMP:25.6:C\n
[ERROR]E01:Unknown command\n
```

完整协议文档见：[通信协议.md](通信协议.md)

---

## 四、故障排查

### 4.1 Qt应用问题

**问题：无法连接串口**
- 检查串口号是否正确
- 确认串口未被其他程序占用
- Windows：检查设备管理器中串口驱动是否正常
- Linux：确认当前用户有串口权限 `sudo usermod -a -G dialout $USER`

**问题：AI不回复**
- 检查API密钥是否正确配置
- 确认网络连接正常
- 查看Qt Creator的"应用程序输出"窗口的错误信息

**问题：语音识别失败**
- 检查麦克风权限
- 确认音频文件路径 `F://1.pcm` 可写
- 更换为其他路径（修改 `widget.cpp` 中的路径）

**问题：界面样式不显示**
- 确认 `cyberpunk.qss` 已添加到 `qrc.qrc`
- 重新运行 `qmake` 重新生成资源文件

### 4.2 ARM固件问题

**问题：编译失败 "command not found: arm-none-eabi-gcc"**
- 未安装交叉编译工具链，参见2.2节

**问题：LED不亮**
- 检查LED硬件连接
- 确认GPIO初始化代码正确
- 使用串口发送简单指令测试：`1\n`

**问题：串口无响应**
- 检查UART初始化是否执行
- 波特率是否匹配（115200）
- 使用串口调试助手测试硬件连接

**问题：开发板不启动**
- 检查电源供电
- 确认固件烧录成功
- 检查启动地址是否正确（0x40000000）

---

## 五、开发调试

### 5.1 Qt应用调试

**在Qt Creator中调试**：
1. 设置断点
2. 按F5启动调试
3. 查看"应用程序输出"查看qDebug()信息

**查看网络请求**：
在 `aichat.cpp` 和 `httppost.cpp` 中添加：
```cpp
qDebug() << "Request:" << requestData;
qDebug() << "Response:" << replyData;
```

### 5.2 ARM固件调试

**使用UART打印调试信息**：
```c
#include "command.h"
uart_send_string("[DEBUG]LED 0 ON\n");
```

**LED状态指示**：
```c
// 进入某个函数时点亮LED0
led_on(0);
// 函数执行完毕熄灭LED0
led_off(0);
```

---

## 六、扩展开发

### 6.1 添加新的串口命令

**步骤**：
1. 在 `通信协议.md` 中定义新指令
2. 在 `include/command.h` 中声明函数
3. 在 `driver/command.c` 中实现函数
4. 在 `command_execute()` 中添加分支

**示例**：添加蜂鸣器频率控制
```c
// command.h
void cmd_set_freq(Command *cmd);

// command.c
void cmd_set_freq(Command *cmd) {
    if (cmd->param_count > 0) {
        int freq = string_to_int(cmd->params[0]);
        // 调用PWM设置频率
        command_send_response("OK", "Freq set");
    }
}

// 在command_execute中添加
else if (str_compare(cmd->cmd_name, "SET_FREQ")) {
    cmd_set_freq(cmd);
}
```

### 6.2 添加Qt界面控件

1. 在Qt Creator中打开 `widget.ui`
2. 拖拽添加控件（按钮、文本框等）
3. 右键控件 → 转到槽 → 选择信号（如clicked()）
4. 在生成的槽函数中实现功能

---

## 七、项目文件说明

### Qt项目文件
```
pro/
├── main.cpp           - Qt程序入口
├── widget.{h,cpp,ui}  - 主窗口
├── aichat.{h,cpp}     - AI聊天模块（百度文心一言）
├── httppost.{h,cpp}   - HTTP请求封装（语音识别）
├── audiocapture.{h,cpp} - 音频录制
├── serialport.{h,cpp} - 串口通信
├── cyberpunk.qss      - 赛博朋克样式表
├── icons/             - SVG图标资源
├── qrc.qrc            - Qt资源文件
└── pro.pro            - Qt项目配置
```

### ARM固件文件
```
fs4412-project-full/
├── main.c             - 固件入口（使用main_new.c替代）
├── Makefile           - 构建脚本
├── config.mk          - 驱动对象列表
├── include/
│   ├── exynos_4412.h  - 寄存器定义
│   └── command.h      - 指令解析头文件
├── driver/
│   ├── led.c          - LED驱动
│   ├── uart.c         - UART驱动
│   ├── pwm.c          - PWM驱动
│   ├── music.c        - 音乐播放
│   ├── drm.c          - 显示驱动
│   └── command.c      - 指令解析器
├── start/
│   └── start.S        - 启动汇编代码
└── lib/               - ARM标准库
```

---

## 八、许可和支持

本项目为教学示例项目，可自由修改和扩展。

如遇问题，请检查：
1. [通信协议.md](通信协议.md) - 通信协议说明
2. [CLAUDE.md](CLAUDE.md) - 代码架构说明
3. 源代码注释

祝您使用愉快！🚀
