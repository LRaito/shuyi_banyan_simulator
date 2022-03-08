#include "spdlog/spdlog.h"
#include "simulator.h"

int main(int argc, const char* argv[])
{
    //spdlog::set_level(spdlog::level::debug);
    spdlog::set_pattern("[%C/%m/%d %H:%M:%S.%e] [%t] [%^%l%$] %v");

    if (argc < 2)
    {
        spdlog::error("Usage: banyan_simulator config_file");
        return EXIT_FAILURE;
    }

    Simulator simulator;
    simulator.load(argv[1]);
    return simulator.exec();
}
