export module Mango.Main;
export import :Application;
export import :Engine;
import std;

export namespace Mango {
    class Main
    {
    public:
        Main() = delete;
        ~Main() = delete;

        static int Run(int argc, char** argv, Engine::AppCreateFunc appCreateFn);
    };
} // namespace Mango
