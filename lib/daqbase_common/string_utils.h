/**
 * @file string_utils.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief 字符串的工具函数
 * @version 0.1
 * @date 2021-10-11
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <cctype>
#include <locale>
#include <sstream>
#include <iomanip>
#include <iostream>

namespace StringUtils
{

const std::string legalHexLetters = "0123456789ABCDEF0123456789abcdef";

/**
 * @brief 字符串分割
 *
 * @param s 待分割的字符串
 * @param[out] tokens 分割后结果
 * @param delimiters 分隔符
 */
inline void split(const std::string& s, std::vector<std::string>& tokens, const std::string& delimiters = " ")
{
    tokens.clear();
    std::string::size_type lastPos = s.find_first_not_of(delimiters, 0);
    std::string::size_type pos = s.find_first_of(delimiters, lastPos);
    while (std::string::npos != pos || std::string::npos != lastPos)
    {
        tokens.emplace_back(s.substr(lastPos, pos - lastPos));
        lastPos = s.find_first_not_of(delimiters, pos);
        pos = s.find_first_of(delimiters, lastPos);
    }
}

/**
 * @brief 判断字符串开头
 *
 * @param s 字符串
 * @param start 开头
 * @return true 字符串开头一致
 * @return false 字符串开头不一致
 */
inline bool starts_with(const std::string& s, const std::string& start)
{
    return s.rfind(start, 0) == 0;
}

/**
 * @brief 判断字符串结尾
 *
 * @param s 字符串
 * @param end 结尾
 * @return true 字符串结尾一致
 * @return false 字符串结尾不一致
 */
inline bool ends_with(const std::string& s, const std::string& end)
{
    if (s.length() >= end.length())
    {
        return (0 == s.compare(s.length() - end.length(), end.length(), end));
    }
    return false;
}

/**
 * @brief 去除头部空白
 *
 * @param[inout] s 字符串
 */
inline void ltrim(std::string& s)
{
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), std::not1(std::ptr_fun<int, int>(std::isspace))));
}

/**
 * @brief 去除尾部空白
 *
 * @param[inout] s 字符串
 */
inline void rtrim(std::string& s)
{
    s.erase(std::find_if(s.rbegin(), s.rend(), std::not1(std::ptr_fun<int, int>(std::isspace))).base(), s.end());
}

/**
 * @brief 去除头尾空白
 *
 * @param[inout] s 字符串
 */
inline void trim(std::string& s)
{
    ltrim(s);
    rtrim(s);
}

/**
 * @brief 去除头部空白
 *
 * @param s 字符串
 * @return std::string 结果
 */
inline std::string ltrim_copy(std::string s)
{
    ltrim(s);
    return s;
}

/**
 * @brief 去除尾部空白
 *
 * @param s 字符串
 * @return std::string 结果
 */
inline std::string rtrim_copy(std::string s)
{
    rtrim(s);
    return s;
}

/**
 * @brief 去除头尾空白
 *
 * @param s 字符串
 * @return std::string 结果
 */
inline std::string trim_copy(std::string s)
{
    trim(s);
    return s;
}

/**
 * @brief 格式化字符串
 *
 * @param format 字符串格式
 * @param s 字符串
 * @return std::string 结果
 */
template <typename... Args>
inline std::string str_format(const std::string& format, Args... args)
{
    auto size_buf = std::snprintf(nullptr, 0, format.c_str(), args...) + 1;
    std::unique_ptr<char[]> buf(new (std::nothrow) char[size_buf]);

    if (!buf)
        return std::string("");

    std::snprintf(buf.get(), size_buf, format.c_str(), args...);
    return std::string(buf.get(), buf.get() + size_buf - 1);
}

inline int str2bin(char* num, int idx, int pos, char* hex_buf, int buf_len)
{
    unsigned char ch;
    num[pos] = 0;

    ch = (char)strtol(num, NULL, 16);
    // printf("pos=%d,idx %d,*p=%c,p-1=%c,offset %d,ch %02x num \"%s\"\n",pos,idx,*p,p[-1],cnt,hex_buf[idx-1],num);
    hex_buf[idx++] = ch;
    if (idx == buf_len)
        return -1;

    pos = 0;

    return ch;
}

/**
 * @brief 将数字字符串由十六进制表达("202020")转化为ascii表达("   ")
 *
 * @param hex_str 十六进制数字字符串
 * @param hex_buf ascii数字字符串
 * @return int 转化结果
 */
inline int hex_str_to_buf(const char* hex_str, char* hex_buf, int buf_len)
{
    char* p;
    int cnt = 0;
    char num[8];
    int idx = 0, pos = 0;

    for (p = (char*)hex_str; *p == ' '; p++)
    {
        cnt++; //滤掉开始空格
    }

    for (; *p != 0; p++)
    {
        // printf("cnt %d, *p %c\n",cnt,*p);
        if (*p == ' ')
        {
            if (p[-1] == ' ')
            { //连续空格
                pos = 0;
                continue;
            }
            if (str2bin(num, idx, pos, hex_buf, buf_len) == -1)
                return -1;
            continue;
        }
        else if (pos == 2)
        {
            if (str2bin(num, idx, pos, hex_buf, buf_len) == -1)
                return -1;
        }
        if (!isxdigit(*p))
            return -2;

        num[pos++] = *p;
        // printf("set pos %d %c\n",pos-1,*p);
        cnt++;
    }
    if (pos > 0)
    {
        if (str2bin(num, idx, pos, hex_buf, buf_len) == -1)
            return -1;
    }
    // printf("return %d,pos %d\n",idx,pos);
    return idx;
}

/**
 * @brief 将数字字符串由十六进制表达("202020")转化为ascii表达("   ")
 *
 * @param hex_str 十六进制数字字符串
 * @param hex_buf ascii数字字符串
 * @return int 转化是否成功。
 * -1：失败。字符串长度为0。
 * -2：失败。十六进制字符串包含非法字符。
 *  0：成功。
 */
inline int hex_str_to_byte_array(std::string hexStr, std::string& byteArray)
{
    if (hexStr.size() == 0)
    {
        byteArray = "";
        return -1;
    }

    std::stringstream ss;
    std::string num;
    int result;
    for (int i = hexStr.size() - 2; i >= -1; i = i - 2)
    {
        if (i == -1)
        {
            num.append(hexStr, 0, 1);
        }
        else
        {
            num.append(hexStr, i, 2);
        }

        for (int j = 0; j < num.size(); j++)
        {
            if (std::string::npos == legalHexLetters.find(num[j]))
            {
                return -2;
            }
        }

        ss << std::hex << num;
        ss >> result;

        num.clear();
        num = result;
        byteArray.insert(0, num);
        ss.clear();
        num.clear();
    }

    return 0;
}

/**
 * @brief 将数字字符串由ascii表达("   ")转化为十六进制表达("202020")
 *
 * @param str ascii数字字符串
 * @param hex_str 十六进制数字字符串
 * @return int 长度
 */
inline int str_to_hex_str(const char* str, char* hex_str, int buf_len)
{
    char *p, *pstr = hex_str;
    int size, len = buf_len;
    for (p = (char*)str; *p != 0; p++)
    {
        size = snprintf(pstr, len, " %02X", *p);
        len -= size;
        if (len <= 0)
            return -1;

        pstr += size;
    }

    *pstr = 0;

    return buf_len - len;
}

/**
 * @brief 将数字字符串由ascii表达("   ")转化为十六进制表达("202020")
 *
 * @param str ascii数字字符串
 * @param hex_str 十六进制数字字符串
 * @param isCapital 十六进制字符串是否大写。
 * @return int 转化是否成功
 * -1：转化失败。ascii字符串长度为0。
 *  0：成功。
 */
inline int byte_array_to_hex_str(std::string byteArray, std::string& hexStr, bool isCapital)
{
    if (byteArray.size() == 0)
    {
        hexStr = "";
        return -1;
    }

    std::string num;
    char num0, num1;
    int cptOffset = 16;
    hexStr.clear();
    for (int i = 0; i < byteArray.size(); i++)
    {
        if (isCapital)
        {
            cptOffset = 0;
        }
        num0 = legalHexLetters[(int)byteArray[i] % 0x10 + cptOffset];
        num1 = legalHexLetters[(int)byteArray[i] / 0x10 + cptOffset];
        num.push_back(num1);
        num.push_back(num0);
        hexStr.append(num);
        num.clear();
    }

    return 0;
}

inline std::string url_encode(const std::string& value)
{
    std::ostringstream encoder;
    encoder.fill('0');
    encoder << std::hex;

    for (char c : value)
    {
        // Keep alphanumeric and other accepted characters intact
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
        {
            encoder << c;
            continue;
        }

        // Any other characters are percent-encoded
        encoder << std::uppercase;
        encoder << '%' << std::setw(2) << int((unsigned char)c);
        encoder << std::nouppercase;
    }
    return encoder.str();
}

inline std::string url_decode(const std::string& value)
{
    std::string ret;
    char ch;
    int i, ii;
    for (i = 0; i < value.length(); i++)
    {
        if (int(value[i]) == 37)
        {
            sscanf(value.substr(i + 1, 2).c_str(), "%x", &ii);
            ch = static_cast<char>(ii);
            ret += ch;
            i = i + 2;
        }
        else
        {
            ret += value[i];
        }
    }
    return (ret);
}

} // namespace StringUtils
