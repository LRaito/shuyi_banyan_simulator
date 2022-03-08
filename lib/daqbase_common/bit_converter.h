/**
 * @file bit_converter.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief 二进制和数值转换，避免strict aliasing导致直接使用指针转换出现问题
 * @version 0.1
 * @date 2021-11-2
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once

#include <cstdint>
#include <cstring>
#include <algorithm>

/**
 * @brief 二进制和数值转换
 *
 * @code
 * int32_t v = 10;
 * char buffer[4];
 *
 * // 转换int32_t为小端序buffer
 * BitConverter().set_int32(v).dump(buffer, 4);
 * // 转换小端序buffer为int32
 * v = BitConverter().set(buffer, 4).to_int32();
 *
 * // 转换int32_t为大端序buffer
 * BitConverter().set_int32(v).set_big().dump(buffer, 4);
 * // 转换大端序buffer为int32
 * v = BitConverter().set_big().set(buffer, 4).to_int32();
 * @endcode
 * 
 * @example test_bit_converter.cpp
 */
class BitConverter
{
public:

    /**
     * @brief 构造函数，默认是小端字节序状态
     * 
     */
    BitConverter()
    {
        clear();
    }

    /**
     * @brief 清空数据
     * 
     */
    void clear()
    {
        memset(&m_conv, 0, sizeof(Converter));
    }

    /**
     * @brief 设定输入输出二进制为大端字节序
     *
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_big() {
        m_endian = ENDIAN_BIG;
        return *this;
    }

    /**
     * @brief 设定输入输出二进制为小端字节序
     * @note 默认为小端字节序，可不用设置
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_little() {
        m_endian = ENDIAN_LITTLE;
        return *this;
    }

    /**
     * @brief 将通过setxxx设定的数据转换为二进制
     * @note 输出字节序受set_big()和set_little()影响
     * @param[out] out 输出的起始地址
     * @param len 期望长度
     * @return size_t 实际输出长度
     */
    size_t dump(void* out, size_t len)
    {
        len = std::min(len, sizeof(Converter));
        memcpy(out, m_conv.data, len);
        if (m_endian == ENDIAN_BIG)
        {
            std::reverse((uint8_t*)out, (uint8_t*)out + len);
        }
        return len;
    }

    /**
     * @brief 写入二进制数据
     * @note 写入字节序受set_big()和set_little()影响
     * @param buffer 待写入的起始地址
     * @param len 期望写入的长度
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set(const void* buffer, size_t len)
    {
        clear();
        len = std::min(len, sizeof(Converter));
        memcpy(m_conv.data, buffer, len);
        if (m_endian == ENDIAN_BIG)
        {
            std::reverse(m_conv.data, m_conv.data + len);
        }
        return *this;
    }

    /**
     * @brief 写入int16数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_int16(int16_t v)
    {
        clear();
        m_conv.v_int16 = v;
        return *this;
    }

    /**
     * @brief 写入int32数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_int32(int32_t v)
    {
        clear();
        m_conv.v_int32 = v;
        return *this;
    }

    /**
     * @brief 写入int64数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_int64(int64_t v)
    {
        clear();
        m_conv.v_int64 = v;
        return *this;
    }

    /**
     * @brief 写入uint16数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_uint16(uint16_t v)
    {
        clear();
        m_conv.v_uint16 = v;
        return *this;
    }

    /**
     * @brief 写入uint32数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_uint32(uint32_t v)
    {
        clear();
        m_conv.v_uint32 = v;
        return *this;
    }

    /**
     * @brief 写入uint64数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_uint64(uint64_t v)
    {
        clear();
        m_conv.v_uint64 = v;
        return *this;
    }

    /**
     * @brief 写入float数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_float(float v)
    {
        clear();
        m_conv.v_float = v;
        return *this;
    }

    /**
     * @brief 写入double数据
     * 
     * @param v 数值
     * @return BitConverter& 对象本身，用于级联
     */
    BitConverter& set_double(double v)
    {
        clear();
        m_conv.v_double = v;
        return *this;
    }

    /**
     * @brief 转换为int16
     * 
     * @return int16_t 数值 
     */
    int16_t to_int16() const
    {
        return m_conv.v_int16;
    }

    /**
     * @brief 转换为int32
     * 
     * @return int32_t 数值 
     */
    int32_t to_int32() const
    {
        return m_conv.v_int32;
    }

    /**
     * @brief 转换为int64
     * 
     * @return int64_t 数值 
     */
    int64_t to_int64() const
    {
        return m_conv.v_int64;
    }

    /**
     * @brief 转换为uint16
     * 
     * @return uint16_t 数值 
     */
    uint16_t to_uint16() const
    {
        return m_conv.v_uint16;
    }

    /**
     * @brief 转换为uint32
     * 
     * @return uint32_t 数值 
     */
    uint32_t to_uint32() const
    {
        return m_conv.v_uint32;
    }

    /**
     * @brief 转换为uint64
     * 
     * @return uint64_t 数值 
     */
    uint64_t to_uint64() const
    {
        return m_conv.v_uint64;
    }

    /**
     * @brief 转换为float
     * 
     * @return float 数值 
     */
    float to_float() const
    {
        return m_conv.v_float;
    }

    /**
     * @brief 转换为double
     * 
     * @return double 数值 
     */
    double to_double() const
    {
        return m_conv.v_double;
    }

private:
    union Converter {
        char data[0];
        int16_t v_int16;
        int32_t v_int32;
        int64_t v_int64;
        uint16_t v_uint16;
        uint32_t v_uint32;
        uint64_t v_uint64;
        float v_float;
        double v_double;
    } m_conv{};

    enum Endian
    {
        ENDIAN_LITTLE,
        ENDIAN_BIG,
    } m_endian = ENDIAN_LITTLE;
};
