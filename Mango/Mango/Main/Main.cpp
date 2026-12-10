module;
#include <cstdlib>

module Mango.Main;
import std;
import Mango.Core;
import Mango.External;
import Mango.Renderer;

namespace Mango {
    int Main::Run(int argc, char** argv, Engine::AppCreateFunc appCreateFn)
    {
        std::vector<std::string> args(argc);
        for (S32 i = 0; i < argc; i++)
        {
            args[i] = argv[i];
        }

        Arena arena(1'000'000);

        Engine::Init(std::move(args), arena, appCreateFn);

        Engine::Run();

        Engine::Shutdown(arena);

        return EXIT_SUCCESS;
    }
} // namespace Mango
