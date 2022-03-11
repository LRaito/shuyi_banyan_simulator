#include "spdlog/spdlog.h"
#include "simulator.h"

int main(int argc, const char* argv[])
{
    const char* log_level_env = std::getenv("log_level");
    std::string level;
    if (log_level_env)
    {
        level = log_level_env;
    }

    if (level == "trace")
    {
        spdlog::set_level(spdlog::level::trace);
    }
    else if (level == "debug")
    {
        spdlog::set_level(spdlog::level::debug);
    }
    else if (level == "warn")
    {
        spdlog::set_level(spdlog::level::warn);
    }
    else if (level == "critical")
    {
        spdlog::set_level(spdlog::level::critical);
    }

    spdlog::set_pattern("[%C/%m/%d %H:%M:%S.%e] [%t] [%^%l%$] %v");

    std::string config_file_path = "/usr/local/banyan/simulator/conf/simulator.json";
    if (argc > 1)
    {
        config_file_path = argv[1];
    }

    Simulator simulator;
    if(!simulator.load(config_file_path))
    {
        return EXIT_FAILURE;
    }
    return simulator.exec();
}
