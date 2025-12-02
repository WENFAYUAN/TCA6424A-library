#ifndef TCA6424A_H
#define TCA6424A_H

#include <Arduino.h>
#include <Wire.h>

// --- 默认I2C地址 ---
// A0, A1, A2 引脚接地时的默认地址
#define TCA6424A_DEFAULT_ADDRESS    0x22 

// --- 寄存器地址 ---
#define TCA6424A_INPUT_REG_P0       0x00 // P0端口输入寄存器
#define TCA6424A_INPUT_REG_P1       0x01 // P1端口输入寄存器
#define TCA6424A_INPUT_REG_P2       0x02 // P2端口输入寄存器

#define TCA6424A_OUTPUT_REG_P0      0x04 // P0端口输出寄存器
#define TCA6424A_OUTPUT_REG_P1      0x05 // P1端口输出寄存器
#define TCA6424A_OUTPUT_REG_P2      0x06 // P2端口输出寄存器

#define TCA6424A_POLARITY_REG_P0    0x08 // P0端口极性反转寄存器 (通常不用)
#define TCA6424A_POLARITY_REG_P1    0x09 // P1端口极性反转寄存器
#define TCA6424A_POLARITY_REG_P2    0x0A // P2端口极性反转寄存器

#define TCA6424A_CONFIG_REG_P0      0x0C // P0端口配置寄存器 (1=输入, 0=输出)
#define TCA6424A_CONFIG_REG_P1      0x0D // P1端口配置寄存器
#define TCA6424A_CONFIG_REG_P2      0x0E // P2端口配置寄存器


// --- 常量定义 ---
#define TCA6424A_PORT_COUNT         3    // 3个端口: P0, P1, P2
#define TCA6424A_PINS_PER_PORT      8    // 每个端口8个引脚
#define TCA6424A_TOTAL_PINS         24   // 总共24个引脚

// 引脚模式
#define TCA6424A_MODE_OUTPUT        0
#define TCA6424A_MODE_INPUT         1

// 引脚电平
#define TCA6424A_LOW                0
#define TCA6424A_HIGH               1

/**
 * @brief TCA6424A I/O 扩展器控制类
 */
class TCA6424A {
public:
    /**
     * @brief 构造函数
     * @param i2c_address TCA6424A 的 I2C 地址 (默认 0x22)
     * @param wire_instance 指向 TwoWire 实例的指针 (例如 &Wire, &Wire1)
     */
    TCA6424A(uint8_t i2c_address = TCA6424A_DEFAULT_ADDRESS, TwoWire *wire_instance = &Wire);

    /**
     * @brief 初始化 TCA6424A
     * 配置 I2C 并将所有引脚设置为默认高阻态输入模式
     * @return true 初始化成功, false 失败
     */
    bool begin();

    /**
     * @brief 设置单个引脚的模式 (输入/输出)
     * @param pin 引脚号 (0-23)
     * @param mode 模式 (TCA6424A_MODE_OUTPUT 或 TCA6424A_MODE_INPUT)
     * @return true 成功, false 失败
     */
    bool pinMode(uint8_t pin, uint8_t mode);

    /**
     * @brief 设置所有引脚的模式
     * @param port0_config P0端口配置字节 (每个位对应一个引脚)
     * @param port1_config P1端口配置字节
     * @param port2_config P2端口配置字节
     * @return true 成功, false 失败
     */
    bool pinModeAll(uint8_t port0_config, uint8_t port1_config, uint8_t port2_config);

    /**
     * @brief 写入单个输出引脚的电平
     * @param pin 引脚号 (0-23)
     * @param value 电平 (TCA6424A_HIGH 或 TCA6424A_LOW)
     * @return true 成功, false 失败
     */
    bool digitalWrite(uint8_t pin, uint8_t value);

    /**
     * @brief 写入所有输出引脚的电平
     * @param port0_state P0端口输出状态字节
     * @param port1_state P1端口输出状态字节
     * @param port2_state P2端口输出状态字节
     * @return true 成功, false 失败
     */
    bool digitalWriteAll(uint8_t port0_state, uint8_t port1_state, uint8_t port2_state);

    /**
     * @brief 读取单个输入引脚的电平
     * @param pin 引脚号 (0-23)
     * @return 电平 (TCA6424A_HIGH 或 TCA6424A_LOW)，失败返回 -1
     */
    int digitalRead(uint8_t pin);

    /**
     * @brief 读取所有输入引脚的电平
     * @param port0_state 指向存储P0端口输入状态的变量
     * @param port1_state 指向存储P1端口输入状态的变量
     * @param port2_state 指向存储P2端口输入状态的变量
     * @return true 成功, false 失败
     */
    bool digitalReadAll(uint8_t *port0_state, uint8_t *port1_state, uint8_t *port2_state);

    /**
     * @brief 翻转单个输出引脚的电平
     * @param pin 引脚号 (0-23)
     * @return true 成功, false 失败
     */
    bool digitalToggle(uint8_t pin);

private:
    uint8_t _i2c_addr;          ///< I2C 地址
    TwoWire *_wire;             ///< I2C 接口实例指针
    uint8_t _config_regs[3];    ///< 缓存的配置寄存器值 (P0, P1, P2)

    /**
     * @brief 向指定寄存器写入一个字节
     * @param reg_addr 寄存器地址
     * @param data 要写入的数据
     * @return true 成功, false 失败
     */
    bool writeRegister(uint8_t reg_addr, uint8_t data);

    /**
     * @brief 从指定寄存器读取一个字节
     * @param reg_addr 寄存器地址
     * @param data_ptr 指向存储读取数据的变量的指针
     * @return true 成功, false 失败
     */
    bool readRegister(uint8_t reg_addr, uint8_t *data_ptr);

    /**
     * @brief 根据引脚号计算其所在的端口号和在该端口内的位序号
     * @param pin 引脚号 (0-23)
     * @param port_num 计算出的端口号 (0=P0, 1=P1, 2=P2)
     * @param bit_num 计算出的位序号 (0-7)
     */
    void getPortAndBit(uint8_t pin, uint8_t &port_num, uint8_t &bit_num);
};

#endif // TCA6424A_H