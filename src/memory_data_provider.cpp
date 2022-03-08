/**
 * @file memory_data_provider.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#include "memory_data_provider.h"

bool MemoryDataProvider::load(const Config::ProviderConfig& config)
{
    m_data = config.data;
    return true;
}

bool MemoryDataProvider::create(const std::vector<DataPair>& datas)
{
    for (const auto &item : datas)
    {
        m_data[item.key] = item.value;
    }
    return true;
}

bool MemoryDataProvider::read(std::vector<DataPair>& datas)
{
    bool result = true;
    for (auto &item : datas)
    {
        auto it = m_data.find(item.key);
        if (it != m_data.end())
        {
            item.value = it->second;
        }
        else
        {
            item.value = nullptr;
            result = false;
        }
    }
    return result;
}

bool MemoryDataProvider::update(const std::vector<DataPair>& datas)
{
    bool result = true;
    for (const auto &item : datas)
    {
        auto it = m_data.find(item.key);
        if (it == m_data.end())
        {
            result = false;
        }
        else
        {
            it->second = item.value;
        }
    }
    return result;
}

bool MemoryDataProvider::remove(const std::vector<std::string>& keys)
{
    bool result = true;
    for (const auto& key : keys)
    {
        size_t cnt = m_data.erase(key);
        if (cnt == 0)
        {
            result = false;
        }
    }
    return result;
}

nlohmann::json MemoryDataProvider::to_json() const
{
    return {
        {"type", "memory"},
        {"data", m_data}
    };
}
