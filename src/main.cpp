#include <iostream>
#include <exception>
#include <string>
#include <windows.h>

#include "cli/options.h"
#include "cli/runner.h"
#include "daemon/daemon.h"

int main(int argc, char** argv)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    try
    {
        for (int i = 1; i < argc; ++i)
        {
            if (std::string(argv[i]) == "--daemon")
            {
                filescope::run_daemon();
                return 0;
            }
        }

        if (argc < 2)
        {
            filescope::cli::print_help();
            return 0;
        }

        filescope::cli::Runner runner;
        int result = runner.run(filescope::cli::parse_argv(argc, argv));
        return result;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}