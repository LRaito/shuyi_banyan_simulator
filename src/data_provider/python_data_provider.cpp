/**
 * @file python_data_provider.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/13
 *
 */
#include "python_data_provider.h"
#include "pybind11/embed.h"
#include "pybind11_json/pybind11_json.hpp"
#include "spdlog/spdlog.h"
#include <stack>

namespace py = pybind11;
using namespace py::literals;

class ExprManager
{
public:
    explicit ExprManager(PythonDataProvider* provider)
        : m_provider(provider)
    {
        m_global = py::dict("expr"_a = this);
    }

    void free()
    {
        m_global.clear(); //会析构ExprManager对象
    }

    void set(const py::object& value)
    {
        m_provider->m_data[m_calc_stack.top()].value = value;
    }

    py::object get(const std::string& key)
    {
        auto it = m_provider->m_data.find(key);
        if (it != m_provider->m_data.end())
        {
            return it->second.value;
        }
        return py::none();
    }

    py::object calc(const std::string& key)
    {
        {
            auto it = m_provider->m_inner.find(key);
            if (it != m_provider->m_inner.end())
            {
                return calc_inner(key, it->second);
            }
        }

        const auto& it = m_provider->m_data.find(key);
        if (it != m_provider->m_data.end())
        {
            m_calc_stack.push(key);
            const auto& expr = it->second.expr;
            try
            {

                if (expr.find("expr.set") == std::string::npos)
                {
                    py::exec(fmt::format(R"(expr.set({}))", expr), m_global);
                }
                else
                {
                    py::exec(expr, m_global);
                }
            }
            catch (std::exception& e)
            {
                spdlog::warn("PythonDataProvider ExprManager::exec key:{} exception: {}", expr, e.what());
                it->second.value = nullptr;
            }
            m_calc_stack.pop();
            return it->second.value;
        }
        return py::none();
    }

    nlohmann::json calc_inner(const std::string& key, PythonDataProvider::Data& data)
    {
        if (key == "$counter")
        {
             data.value = data.value.get<int>()+1;
             return data.value;
        }
        else if (key == "$second")
        {
            return time(nullptr) - data.value.get<uint64_t>();
        }
        return nullptr;
    }

private:
    PythonDataProvider* m_provider;
    py::dict m_global;
    std::stack<std::string> m_calc_stack;
};

PYBIND11_EMBEDDED_MODULE(simulator, m)
{
    py::class_<ExprManager>(m, "ExprManager")
        .def("set", &ExprManager::set)
        .def("get", &ExprManager::get)
        .def("calc", &ExprManager::calc);
}

bool PythonDataProvider::load(const Config::ProviderConfig& config)
{
    m_inner["$counter"] = {.value = 0};
    m_inner["$second"] = {.value = time(nullptr)};

    try
    {
        for (const auto& item : config.data)
        {
            m_data.emplace(item.first, Data {item.second.get<std::string>(), nullptr});
        }
        return true;
    }
    catch (std::exception& e)
    {
        spdlog::warn("PythonDataProvider::load exception: {}", e.what());
        return false;
    }
}

bool PythonDataProvider::create(const std::vector<DataPair>& datas)
{
    try
    {
        for (const auto& item : datas)
        {
            m_data[item.key].expr = item.value.get<std::string>();
        }
        return true;
    }
    catch (std::exception& e)
    {
        spdlog::warn("PythonDataProvider::create exception: {}", e.what());
        return false;
    }
}

bool PythonDataProvider::read(std::vector<DataPair>& datas)
{
    bool result = true;
    // eval python expression
    py::scoped_interpreter guard{};
    py::module_::import("simulator");
    auto expr_manager = new ExprManager(this);

    for (auto& item : datas)
    {
        item.value = expr_manager->calc(item.key);
    }
    expr_manager->free();
    return result;
}
bool PythonDataProvider::update(const std::vector<DataPair>& datas)
{
    bool result = true;
    for (const auto& item : datas)
    {
        auto it = m_data.find(item.key);
        if (it == m_data.end())
        {
            result = false;
        }
        else
        {
            if (item.value.is_null())
            {
                it->second.expr = "None";
            }
            else
            {
                it->second.expr = item.value.dump();
            }
        }
    }
    return result;
}
bool PythonDataProvider::remove(const std::vector<std::string>& keys)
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
nlohmann::json PythonDataProvider::to_json() const
{
    nlohmann::json data;
    nlohmann::json expr;
    for (const auto& item : m_data)
    {
        data.emplace(item.first, item.second.value);
        expr.emplace(item.first, item.second.expr);
    }
    return {{"type", "python"}, {"data", data}, {"expr", expr}};
}
