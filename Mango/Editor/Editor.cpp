module Mango.Editor;
import Mango;

namespace Mango::Editor {
    namespace {
        Application* CreatePitApp(const std::vector<std::string>& args)
        {
            Renderer::SetAutoPresent(false);
            return new EditorApp{args};
        }
    } // namespace
} // namespace Mango::Editor

int main(int argc, char** argv) { Mango::Main::Run(argc, argv, Mango::Editor::CreatePitApp); }
