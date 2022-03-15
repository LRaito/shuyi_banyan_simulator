/**
 * @file python_data_provider.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/13
 *
 */
#pragma once

#include "data_provider.h"

class PythonDataProvider : public DataProvider
{
public:
    bool load(const Config::ProviderConfig& config) override;
    bool create(const std::vector<DataPair>& datas) override;
    bool read(std::vector<DataPair>& datas) override;
    bool update(const std::vector<DataPair>& datas) override;
    bool remove(const std::vector<std::string>& keys) override;
    nlohmann::json to_json() const override;

private:
    friend class ExprManager;
    struct Data
    {
        std::string expr;
        nlohmann::json value;
    };

    std::unordered_map<std::string, Data> m_data;
    std::unordered_map<std::string, Data> m_inner;
};
