#include "Pit/Pit.hpp"
#include "Mango/Mango.hpp"

namespace Mango::Pit {
    namespace {
        Application* CreatePitApp(const std::vector<std::string>& args)
        {
            Renderer::SetAutoPresent(false);
            return new PitApp{args};
        }
    } // namespace
} // namespace Mango::Pit

int main(int argc, char** argv) { Mango::Main::Run(argc, argv, Mango::Pit::CreatePitApp); }
