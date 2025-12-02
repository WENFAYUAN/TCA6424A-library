TCA6424A Arduino 库
一个用于在 Arduino 环境下（特别是 Raspberry Pi Pico RP2040）控制德州仪器 (TI) TCA6424A 低电压 24 位 I2C 和 SMBus I/O 扩展器的 Arduino 库。

简介
TCA6424A 是一款 I2C/SMBus 兼容的 I/O 扩展器，可通过两条 I2C 线（SDA 和 SCL）控制多达 24 个 GPIO 引脚。当您的主控（如 Arduino UNO、ESP32、Raspberry Pi Pico）引脚数量不足时，该芯片非常有用。

本库旨在简化 TCA6424A 与 Arduino 项目的集成，提供直观的 API 来配置引脚方向（输入/输出）和读写引脚电平。

安装
方法一：作为 Arduino 库安装（推荐）
将 TCA6424A.h 和 TCA6424A.cpp 文件放入一个名为 TCA6424A 的新文件夹中。
将此 TCA6424A 文件夹复制到你的 Arduino 库目录下。
Windows: 我的电脑 > 文档 > Arduino > libraries
macOS: ~/Documents/Arduino/libraries/
Linux: ~/Arduino/libraries/
重启 Arduino IDE。
在 Sketch 中通过 #include <TCA6424A.h> 引用此库。
方法二：直接包含在项目中
将 TCA6424A.h 和 TCA6424A.cpp 文件直接复制到你的 Arduino sketch 项目文件夹中。
在你的 .ino 文件中通过 #include "TCA6424A.h" 引用头文件（注意使用双引号 ""）。
初始化
使用 TCA6424A 前，需要先创建对象并进行初始化。

1. 包含库文件
#include <Wire.h>     // 必须包含 Arduino 的 I2C 库
#include <TCA6424A.h> // 如果作为库安装
// 或
// #include "TCA6424A.h" // 如果直接放在项目文件夹中

2. 创建 TCA6424A 对象
// 使用默认 I2C 地址 (0x22) 和默认的 Wire (I2C0)
TCA6424A tca;

// 或者，指定自定义 I2C 地址 (例如 A0,A1,A2 全部接 VCC，地址变为 0x23)
// TCA6424A tca(0x23);

// 或者，在 RP2040 上使用非默认的 I2C 总线 (例如 Wire1，连接到 GPIO24/25)
// TCA6424A tca(0x22, &Wire1); // 第二个参数是指向 TwoWire 对象的指针

3. 初始化 I2C 总线和 TCA6424A 芯片
void setup() {
  Serial.begin(115200); // 用于调试
  while(!Serial);       // 等待串口连接 (可选)

  // 如果使用 Wire1 (例如 RP2040 GPIO24/25)，需要先配置
  #ifdef USE_WIRE1
    Wire1.setSDA(24);
    Wire1.setSCL(25);
    Wire1.begin();
  #else
    Wire.begin(); // 初始化默认的 I2C (Wire)
  #endif

  // 初始化 TCA6424A 芯片
  if (!tca.begin()) {
    Serial.println("TCA6424A 初始化失败！");
    while (1); // 停止程序
  }
  Serial.println("TCA6424A 初始化成功！");
}
4.使用方法
配置引脚模式 (输入/输出)
在读取或写入引脚之前，必须配置其方向。

配置单个引脚模式
// pinMode(pin, mode)
// pin: 0-23 (P0.0 - P0.7, P1.0 - P1.7, P2.0 - P2.7)
// mode: INPUT 或 OUTPUT
tca.pinMode(5, OUTPUT); // 设置 P0.5 为输出
tca.pinMode(10, INPUT); // 设置 P1.2 为输入

配置所有引脚模式
此方法更高效，尤其适用于初始化阶段。
// pinModeAll(port0_config, port1_config, port2_config)
// config: 8位值，每个bit代表一个引脚。1=输入, 0=输出。

// 将所有24个引脚都设置为输入
tca.pinModeAll(0xFF, 0xFF, 0xFF);

// 将所有24个引脚都设置为输出
tca.pinModeAll(0x00, 0x00, 0x00);

// 自定义配置：P0 全部输入，P1 全部输出，P2 前4位输入后4位输出
// P0: 0b11111111 (0xFF) -> 全部输入
// P1: 0b00000000 (0x00) -> 全部输出
// P2: 0b11110000 (0xF0) -> 前4位(7-4)输入，后4位(3-0)输出
tca.pinModeAll(0xFF, 0x00, 0xF0);

控制输出引脚电平
必须先将引脚配置为 OUTPUT 模式。

控制单个输出引脚
// digitalWrite(pin, value)
// pin: 0-23
// value: HIGH 或 LOW
tca.digitalWrite(5, HIGH);  // 设置 P0.5 为高电平
tca.digitalWrite(10, LOW);   // 设置 P1.2 为低电平

控制所有输出引脚
此方法最高效，用于批量设置。
// digitalWriteAll(port0_value, port1_value, port2_value)
// value: 8位值，每个bit代表一个引脚的输出电平。1=高电平, 0=低电平。

// 将所有24个引脚都设置为高电平 (前提是已配置为输出)
tca.digitalWriteAll(0xFF, 0xFF, 0xFF);
// 将所有24个引脚都设置为低电平
tca.digitalWriteAll(0x00, 0x00, 0x00);
// 自定义输出：P0 交替高低，P1 全部高，P2 全部低
// P0: 0b10101010 (0xAA)
// P1: 0b11111111 (0xFF)
// P2: 0b00000000 (0x00)
tca.digitalWriteAll(0xAA, 0xFF, 0x00);

读取输入引脚电平
必须先将引脚配置为 INPUT 模式。
读取单个输入引脚
// digitalRead(pin)
// pin: 0-23
// 返回: HIGH (1) 或 LOW (0)
int pinValue = tca.digitalRead(3); // 读取 P0.3 的电平
if (pinValue == HIGH) {
  Serial.println("P0.3 is HIGH");
} else {
  Serial.println("P0.3 is LOW");
}

读取所有输入引脚
此方法最高效，用于批量读取。
// digitalReadAll(&port0_state, &port1_state, &port2_state)
// state: 传入 uint8_t 类型变量的指针，函数会将读取到的8位值存入其中。
// 返回: true (成功), false (失败)
uint8_t p0_data, p1_data, p2_data;
if (tca.digitalReadAll(&p0_data, &p1_data, &p2_data)) {
  Serial.print("P0: 0b"); Serial.print(p0_data, BIN); Serial.print(" (0x"); Serial.print(p0_data, HEX); Serial.println(")");
  Serial.print("P1: 0b"); Serial.print(p1_data, BIN); Serial.print(" (0x"); Serial.print(p1_data, HEX); Serial.println(")");
  Serial.print("P2: 0b"); Serial.print(p2_data, BIN); Serial.print(" (0x"); Serial.print(p2_data, HEX); Serial.println(")");
  // 手动解析单个引脚，例如 P1.5
  bool p15_value = bitRead(p1_data, 5); // 读取 p1_data 的第5位
  Serial.print("P1.5 (from P1 data): ");
  Serial.println(p15_value ? "HIGH" : "LOW");
} else {
  Serial.println("读取所有引脚状态失败！");
}

注意事项
硬件连接：
确保 TCA6424A 的 VCC、GND、SDA、SCL 正确连接到主控。
I2C 总线需要上拉电阻（通常 4.7kΩ 至 10kΩ）连接到 VCC。
地址引脚 A0, A1, A2 必须连接到 VCC 或 GND 以设定正确的 I2C 地址。
输入引脚不应悬空，应连接确定的高或低电平（可通过上拉/下拉电阻）。
电流限制：查阅 TCA6424A 数据手册了解每个引脚的最大输出电流和芯片总电流限制，避免损坏芯片。
I2C 总线冲突：确保同一 I2C 总线上没有其他设备使用相同地址。
RP2040 非默认引脚：如果在 RP2040 上使用 Wire1 等非默认 I2C 引脚（如 GPIO24/25），必须在 tca.begin() 之前调用 Wire1.setSDA(), Wire1.setSCL(), Wire1.begin()。
