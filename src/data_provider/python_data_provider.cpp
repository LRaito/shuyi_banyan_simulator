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
#include "string_utils.h"
#include <stack>

#include <chrono>

class TimeChecker
{
public:
    TimeChecker(std::string label)
        : label(std::move(label))
        , clock(std::chrono::system_clock::now())
    {
    }

    ~TimeChecker()
    {
        spdlog::debug("TimeChecker {}: {}", label, std::chrono::duration_cast<std::chrono::milliseconds>((std::chrono::system_clock::now() - clock)).count());
    }

private:
    std::string label;
    std::chrono::system_clock::time_point clock;
};

namespace py = pybind11;
using namespace py::literals;

class ExprManager
{
public:
    explicit ExprManager(PythonDataProvider* provider)
        : m_provider(provider)
    {
        for(auto&& data : m_provider->m_data)
        {
            data.second.updated = false;
        }
        m_global = py::dict("expr"_a = this);
    }

    void free()
    {
        m_global.clear(); //会析构ExprManager对象
    }

    bool has_error() const
    {
        return m_has_error;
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
        TimeChecker checker("calc " + key);
        if (StringUtils::starts_with(key, "$"))
        {
            return calc_inner(key);
        }

        const auto& it = m_provider->m_data.find(key);
        if (it != m_provider->m_data.end())
        {
            if (it->second.updated)
            {
                return it->second.value;
            }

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
            catch (py::error_already_set& e)
            {
                spdlog::warn("PythonDataProvider ExprManager::calc key:{} exception: {}", expr, e.what());
                m_has_error = true;
                it->second.value = nullptr;
                e.restore(); //不加这句error_already_set析构时阻塞
            }
            m_calc_stack.pop();
            it->second.updated = true;
            return it->second.value;
        }
        m_has_error = true;
        return py::none();
    }

    py::object calc_inner(const std::string& key)
    {
        if (key == "$counter")
        {
            return py::cast(++m_provider->m_counter);
        }
        else if (key == "$second")
        {
            return py::cast(time(nullptr) - m_provider->m_timestamp);
        }
        else if (key == "$time")
        {
            return py::cast(time(nullptr));
        }
        spdlog::warn("PythonDataProvider ExprManager::calc_inner unknown inner key: " + key);
        m_has_error = true;
        return py::none();
    }

private:
    PythonDataProvider* m_provider;
    py::dict m_global;
    std::stack<std::string> m_calc_stack;
    bool m_has_error = false;
};

PYBIND11_EMBEDDED_MODULE(simulator, m)
{
    py::class_<ExprManager>(m, "ExprManager")
        .def("set", &ExprManager::set)
        .def("get", &ExprManager::get)
        .def("calc", &ExprManager::calc);
}

PythonDataProvider::PythonDataProvider()
{
}

bool PythonDataProvider::load(const Config::ProviderConfig& config)
{
    m_counter = 0;
    m_timestamp = time(nullptr);

    try
    {
        for (const auto& item : config.data)
        {
            m_data.emplace(item.first, Data {json_to_expr(item.second), nullptr});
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
            m_data[item.key].expr = json_to_expr(item.value);
            m_data[item.key].value = nullptr;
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
    TimeChecker checker("read");
    static py::scoped_interpreter guard{}; //太慢，只执行1次
    py::module_::import("simulator");
    auto expr_manager = new ExprManager(this);

    for (auto& item : datas)
    {
        item.value = expr_manager->calc(item.key);
    }
    bool result = !expr_manager->has_error();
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
            it->second.expr = json_to_expr(item.value);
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
    const_cast<PythonDataProvider*>(this)->calc_all();

    nlohmann::json data;
    nlohmann::json expr;
    for (const auto& item : m_data)
    {
        data.emplace(item.first, item.second.value);
        expr.emplace(item.first, item.second.expr);
    }

    return {{"type", "python"}, {"data", data}, {"expr", expr}};
}

std::string PythonDataProvider::json_to_expr(const nlohmann::json& data)
{
    if (data.is_string())
    {
        return data.get<std::string>();
    }
    else if (data.is_null())
    {
        return "None";
    }
    else if (data.is_boolean())
    {
        return data == true ? "True" : "False";
    }
    else
    {
        return data.dump();
    }
}

bool PythonDataProvider::calc_all()
{
    TimeChecker checker("read");
    static py::scoped_interpreter guard{}; //太慢，只执行1次
    py::module_::import("simulator");
    auto expr_manager = new ExprManager(this);

    for (auto& item : m_data)
    {
        expr_manager->calc(item.first);
    }
    bool result = !expr_manager->has_error();
    expr_manager->free();
    return result;
}
