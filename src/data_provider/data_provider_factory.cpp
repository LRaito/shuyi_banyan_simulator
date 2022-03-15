/**
 * @file data_provider_factory.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#include "data_provider_factory.h"
#include "memory_data_provider.h"
#include "python_data_provider.h"
#include "spdlog/spdlog.h"

std::unique_ptr<DataProvider> DataProviderFactory::create(const Config::ProviderConfig& config)
{
    std::unique_ptr<DataProvider> provider;
    const std::string& type = config.type;
    if (type == "memory")
    {
        provider = std::make_unique<MemoryDataProvider>();
    }
    else if (type == "python")
    {
        provider = std::make_unique<PythonDataProvider>();
    }
    else
    {
        spdlog::warn("DataProviderFactory::create unknown type '{}'", type);
    }

    if (provider && provider->load(config))
    {
        return provider;
    }
    return nullptr;
}
