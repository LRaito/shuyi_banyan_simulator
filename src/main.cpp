#include "spdlog/spdlog.h"
#include "simulator.h"

int main(int argc, const char* argv[])
{
    spdlog::set_level(spdlog::level::debug);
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
