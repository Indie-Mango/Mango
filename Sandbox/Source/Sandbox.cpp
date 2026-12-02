#include "Mango/Mango.hpp"

namespace {
    struct alignas(16) CameraData
    {
        glm::mat4 View{1.0f};
        glm::mat4 Projection{1.0f};
        glm::vec4 CameraPosition{};
    };

    struct alignas(16) ObjectData
    {
        glm::mat4 Model{1.0f};
    };

    class Sandbox : public Mango::Application
    {
    public:
        Sandbox()
        {
            Mango::Scene s;
            Mango::Entity e = s.CreateEntity("Hello");
            Mango::Logger::Warn("{}", e.GetComponent<Mango::IDComponent>().UUID);
            Mango::Entity e2 = s.CreateEntity("ahl");
            Mango::Logger::Warn("{}", e2.GetComponent<Mango::IDComponent>().UUID);
            e = s.CreateEntity("hello2");
            Mango::Logger::Warn("{}", e.GetComponent<Mango::IDComponent>().UUID);

            m_WindowClosedConnection =
                    Mango::Engine::GetEventBus().Connect<Mango::WindowClosedEvent>([this](const Mango::WindowClosedEvent& e) {
                        m_Running = false;
                        return Mango::EventState::Continue;
                    });

            Mango::Window* window = Mango::Engine::GetWindow();
            m_CameraData.Projection = glm::perspectiveZO(
                    glm::radians(45.0f), static_cast<Mango::F32>(window->GetWidth()) / static_cast<Mango::F32>(window->GetHeight()),
                    0.01f, 1000.0f);
            m_CameraData.Projection[1][1] *= -1.0f;
            m_CameraData.CameraPosition = glm::vec4{0.0f, 0.0f, -10.0f, 0.0f};
            m_CameraData.View = glm::lookAt(glm::vec3(m_CameraData.CameraPosition), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            m_Mesh = Mango::ResourceManager::CreateResource<Mango::Mesh>("Sandbox/Assets/Models/DamagedHelmet/DamagedHelmet.gltf");
            Mango::ResourceManager::LoadResource(m_Mesh);
            auto* rawMesh = reinterpret_cast<Mango::Mesh*>(Mango::ResourceManager::ToRaw(m_Mesh));
            m_Renderables.reserve(rawMesh->SubMeshes.size());

            m_ObjectUniformBuffers.resize(rawMesh->SubMeshes.size());

            m_LightData.LightCount.x = 1;
            m_LightData.Lights[0].Type.x = Mango::Light::Point;
            m_LightUniformBuffer = Mango::UniformBuffer::Create(sizeof(Mango::LightData));
            m_LightUniformBuffer->Write(&m_LightData, sizeof(m_LightData));

            for (Mango::U32 i = 0; i < rawMesh->SubMeshes.size(); i++)
            {
                m_Renderables.push_back(
                        Mango::Renderable3D{.Resource = m_Mesh, .SubmeshIdx = i, .Material = rawMesh->SubMeshes[i].Material});

                Mango::MaterialHandle m = rawMesh->SubMeshes[i].Material;

                auto ub = Mango::UniformBuffer::Create(sizeof(CameraData));
                ub->Write(&m_CameraData, sizeof(m_CameraData));
                Mango::MaterialManager::SetUniformBuffer(m, 0, 0, ub);

                ub = Mango::UniformBuffer::Create(sizeof(ObjectData));
                ub->Write(&m_ObjectData, sizeof(m_ObjectData));
                Mango::MaterialManager::SetUniformBuffer(m, 0, 1, ub);

                m_ObjectUniformBuffers[i] = ub;

                Mango::MaterialManager::SetUniformBuffer(m, 0, 2, m_LightUniformBuffer);
            }
        }

        ~Sandbox() override
        {
            Mango::ResourceManager::Release(m_Mesh);

            Mango::PipelineManager::Release(Mango::Renderer3D::GetPbrPipeline());
        }

        void Update(Mango::F32 ts) override {}

        void Render(Mango::F32 ts) const override { Mango::Renderer3D::DrawList(m_Renderables); }

        void ImGuiRender(Mango::F32 ts) override
        {
            ImGui::Begin("Settings");
            if (ImGui::InputFloat3("Object pos", &m_Position[0]) || ImGui::SliderFloat("Object scale", &m_Scale[0], 0.01f, 2.0f))
            {
                m_Scale = glm::vec3{m_Scale.x};

                m_ObjectData.Model = glm::scale(glm::mat4{1.0f}, m_Scale) * glm::translate(glm::mat4{1.0f}, m_Position);
                for (auto& ub : m_ObjectUniformBuffers)
                    ub->Write(&m_ObjectData, sizeof(ObjectData));
            }

            ImGui::NewLine();

            if (ImGui::InputFloat("light intensity", &m_LightData.Lights[0].Params.x))
            {
                m_LightUniformBuffer->Write(&m_LightData, sizeof(m_LightData));
            }

            if (ImGui::InputFloat3("light color", glm::value_ptr(m_LightData.Lights[0].Color)))
            {
                m_LightUniformBuffer->Write(&m_LightData, sizeof(m_LightData));
            }

            if (ImGui::InputFloat3("light pos", glm::value_ptr(m_LightData.Lights[0].Position)))
            {
                m_LightUniformBuffer->Write(&m_LightData, sizeof(m_LightData));
            }

            ImGui::End();
        }

    private:
        Mango::EventConnection<Mango::WindowClosedEvent> m_WindowClosedConnection;

        std::vector<Mango::Shared<Mango::UniformBuffer>> m_ObjectUniformBuffers;
        Mango::Shared<Mango::UniformBuffer> m_LightUniformBuffer;
        CameraData m_CameraData;
        ObjectData m_ObjectData;
        Mango::LightData m_LightData{};

        glm::vec3 m_Position{0.0f};
        glm::vec3 m_Scale{1.0f};
        Mango::ResourceHandle m_Mesh;
        std::vector<Mango::Renderable3D> m_Renderables;
    };

    Mango::Application* CreateApp([[maybe_unused]] const std::vector<std::string>& args) { return new Sandbox; }
} // namespace

int main(int argc, char** argv) { return Mango::Main::Run(argc, argv, CreateApp); }
