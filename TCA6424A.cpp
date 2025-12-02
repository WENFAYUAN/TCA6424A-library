#include "TCA6424A.h"

/**
 * @brief 构造函数实现
 */
TCA6424A::TCA6424A(uint8_t i2c_address, TwoWire *wire_instance) {
    _i2c_addr = i2c_address;
    _wire = wire_instance;
    // 初始化配置缓存为全1（输入模式）
    for (int i = 0; i < TCA6424A_PORT_COUNT; i++) {
        _config_regs[i] = 0xFF;
    }
}

/**
 * @brief 初始化 TCA6424A
 */
bool TCA6424A::begin() {
    // 在构造函数中已经初始化了 Wire 实例指针
    // 如果需要在这里做额外检查或配置，可以添加
    
    // 将所有引脚配置为输入模式作为默认状态
    // 配置寄存器：1=Input, 0=Output
    if (!writeRegister(TCA6424A_CONFIG_REG_P0, 0xFF)) return false;
    if (!writeRegister(TCA6424A_CONFIG_REG_P1, 0xFF)) return false;
    if (!writeRegister(TCA6424A_CONFIG_REG_P2, 0xFF)) return false;

    // 可选：初始化输出寄存器为低电平
    if (!writeRegister(TCA6424A_OUTPUT_REG_P0, 0x00)) return false;
    if (!writeRegister(TCA6424A_OUTPUT_REG_P1, 0x00)) return false;
    if (!writeRegister(TCA6424A_OUTPUT_REG_P2, 0x00)) return false;

    return true; // 初始化成功
}

/**
 * @brief 设置单个引脚模式
 */
bool TCA6424A::pinMode(uint8_t pin, uint8_t mode) {
    if (pin >= TCA6424A_TOTAL_PINS) {
        return false; // 引脚号无效
    }

    uint8_t port_num, bit_num;
    getPortAndBit(pin, port_num, bit_num);

    uint8_t config_reg_addr = TCA6424A_CONFIG_REG_P0 + port_num;
    
    // 更新缓存中的配置值
    if (mode == TCA6424A_MODE_INPUT) {
        _config_regs[port_num] |= (1 << bit_num); // Set bit to 1 for input
    } else { // Assume OUTPUT
        _config_regs[port_num] &= ~(1 << bit_num); // Clear bit to 0 for output
    }

    // 将更新后的配置写入芯片
    return writeRegister(config_reg_addr, _config_regs[port_num]);
}

/**
 * @brief 设置所有引脚模式
 */
bool TCA6424A::pinModeAll(uint8_t port0_config, uint8_t port1_config, uint8_t port2_config) {
    _config_regs[0] = port0_config;
    _config_regs[1] = port1_config;
    _config_regs[2] = port2_config;

    if (!writeRegister(TCA6424A_CONFIG_REG_P0, port0_config)) return false;
    if (!writeRegister(TCA6424A_CONFIG_REG_P1, port1_config)) return false;
    if (!writeRegister(TCA6424A_CONFIG_REG_P2, port2_config)) return false;
    return true;
}


/**
 * @brief 写入单个输出引脚电平
 */
bool TCA6424A::digitalWrite(uint8_t pin, uint8_t value) {
    if (pin >= TCA6424A_TOTAL_PINS) {
        return false; // 引脚号无效
    }

    // 检查引脚是否配置为输出
    uint8_t port_num, bit_num;
    getPortAndBit(pin, port_num, bit_num);
    if ((_config_regs[port_num] & (1 << bit_num)) == 0) { // Bit is 0, means it's an output
        // OK to proceed
    } else {
        // Pin is configured as input, writing has no effect on the pin state,
        // but we can still update the output register.
        // Depending on design choice, you might want to warn or return false here.
        // For now, we allow it as per typical GPIO behavior where you can set
        // the output register even if the pin is currently an input.
    }

    // 为了设置单个引脚，我们需要先读取当前整个端口的输出状态，
    // 修改目标位，然后写回整个字节。
    uint8_t output_reg_addr = TCA6424A_OUTPUT_REG_P0 + port_num;
    uint8_t current_port_state;

    if (!readRegister(output_reg_addr, &current_port_state)) {
        return false; // 无法读取当前状态
    }

    if (value == TCA6424A_HIGH) {
        current_port_state |= (1 << bit_num);
    } else {
        current_port_state &= ~(1 << bit_num);
    }

    return writeRegister(output_reg_addr, current_port_state);
}


/**
 * @brief 写入所有输出引脚电平
 */
bool TCA6424A::digitalWriteAll(uint8_t port0_state, uint8_t port1_state, uint8_t port2_state) {
    if (!writeRegister(TCA6424A_OUTPUT_REG_P0, port0_state)) return false;
    if (!writeRegister(TCA6424A_OUTPUT_REG_P1, port1_state)) return false;
    if (!writeRegister(TCA6424A_OUTPUT_REG_P2, port2_state)) return false;
    return true;
}

/**
 * @brief 读取单个输入引脚电平
 */
int TCA6424A::digitalRead(uint8_t pin) {
    if (pin >= TCA6424A_TOTAL_PINS) {
        return -1; // 引脚号无效
    }

    uint8_t port_num, bit_num;
    getPortAndBit(pin, port_num, bit_num);

    uint8_t input_reg_addr = TCA6424A_INPUT_REG_P0 + port_num;
    uint8_t port_state;

    if (!readRegister(input_reg_addr, &port_state)) {
        return -1; // 读取失败
    }

    return (port_state & (1 << bit_num)) ? TCA6424A_HIGH : TCA6424A_LOW;
}

/**
 * @brief 读取所有输入引脚电平
 */
bool TCA6424A::digitalReadAll(uint8_t *port0_state, uint8_t *port1_state, uint8_t *port2_state) {
    if (!readRegister(TCA6424A_INPUT_REG_P0, port0_state)) return false;
    if (!readRegister(TCA6424A_INPUT_REG_P1, port1_state)) return false;
    if (!readRegister(TCA6424A_INPUT_REG_P2, port2_state)) return false;
    return true;
}

/**
 * @brief 翻转单个输出引脚电平
 */
bool TCA6424A::digitalToggle(uint8_t pin) {
     if (pin >= TCA6424A_TOTAL_PINS) {
        return false; // 引脚号无效
    }

    uint8_t port_num, bit_num;
    getPortAndBit(pin, port_num, bit_num);

    // 检查引脚是否配置为输出
    if ((_config_regs[port_num] & (1 << bit_num)) != 0) {
        // Pin is configured as input, toggling has no effect on the pin state.
        // We can choose to return false or just proceed (as setting output reg is allowed).
        // Let's proceed for consistency with digitalWrite.
    }

    uint8_t output_reg_addr = TCA6424A_OUTPUT_REG_P0 + port_num;
    uint8_t current_port_state;

    if (!readRegister(output_reg_addr, &current_port_state)) {
        return false; // 无法读取当前状态
    }

    // 翻转指定的位
    current_port_state ^= (1 << bit_num);

    return writeRegister(output_reg_addr, current_port_state);
}


// --- Private Helper Functions ---

/**
 * @brief 写入寄存器
 */
bool TCA6424A::writeRegister(uint8_t reg_addr, uint8_t data) {
    _wire->beginTransmission(_i2c_addr);
    _wire->write(reg_addr);
    _wire->write(data);
    return (_wire->endTransmission() == 0);
}

/**
 * @brief 读取寄存器
 */
bool TCA6424A::readRegister(uint8_t reg_addr, uint8_t *data_ptr) {
    _wire->beginTransmission(_i2c_addr);
    _wire->write(reg_addr);
    if (_wire->endTransmission(false) != 0) { // false to keep connection alive for restart
        return false;
    }

    if (_wire->requestFrom(_i2c_addr, (uint8_t)1) != 1) {
        return false; // 请求失败或未收到数据
    }

    if (_wire->available()) {
        *data_ptr = _wire->read();
        return true;
    }
    return false; // 应该不会到达这里，但以防万一
}

/**
 * @brief 计算端口和位
 */
void TCA6424A::getPortAndBit(uint8_t pin, uint8_t &port_num, uint8_t &bit_num) {
    port_num = pin / TCA6424A_PINS_PER_PORT; // 整除得到端口号
    bit_num = pin % TCA6424A_PINS_PER_PORT;  // 取余得到位序号
}