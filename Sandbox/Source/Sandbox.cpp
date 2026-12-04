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
            m_WindowClosedConnection =
                    Mango::Engine::GetEventBus().Connect<Mango::WindowClosedEvent>([this](const Mango::WindowClosedEvent& e) {
                        m_Running = false;
                        return Mango::EventState::Continue;
                    });

            m_WindowResizedConnection =
                    Mango::Engine::GetEventBus().Connect<Mango::WindowResizedEvent>([this](const Mango::WindowResizedEvent& e) {
                        m_Camera.Resize(static_cast<Mango::F32>(e.Window->GetWidth()), static_cast<Mango::F32>(e.Window->GetHeight()));
                        return Mango::EventState::Continue;
                    });

            Mango::Window* window = Mango::Engine::GetWindow();
            m_Mesh = Mango::ResourceManager::CreateResource<Mango::Mesh>("Sandbox/Assets/Models/DamagedHelmet/DamagedHelmet.gltf");
            Mango::ResourceManager::LoadResource(m_Mesh);
            auto* rawMesh = reinterpret_cast<Mango::Mesh*>(Mango::ResourceManager::ToRaw(m_Mesh));
            m_Renderables.reserve(rawMesh->SubMeshes.size());

            m_ObjectUniformBuffers.resize(rawMesh->SubMeshes.size());

            m_LightData.LightCount.x = 1;
            m_LightData.Lights[0].Type.x = Mango::Light::Point;
            m_LightUniformBuffer = Mango::UniformBuffer::Create(sizeof(Mango::LightData));
            m_LightUniformBuffer->Write(&m_LightData, sizeof(m_LightData));

            m_Camera.Resize(static_cast<Mango::F32>(window->GetWidth()), static_cast<Mango::F32>(window->GetHeight()));
            m_Camera.Position.z -= 10.0f;
            m_Camera.Update();
            m_CameraData.View = m_Camera.GetViewMatrix();
            m_CameraData.Projection = m_Camera.GetProjectionMatrix();
            m_CameraUniformBuffer = Mango::UniformBuffer::Create(sizeof(CameraData));
            m_CameraUniformBuffer->Write(&m_CameraData, sizeof(m_CameraData));

            for (Mango::U32 i = 0; i < rawMesh->SubMeshes.size(); i++)
            {
                m_Renderables.push_back(
                        Mango::Renderable3D{.Resource = m_Mesh, .SubmeshIdx = i, .Material = rawMesh->SubMeshes[i].Material});

                Mango::MaterialHandle m = rawMesh->SubMeshes[i].Material;

                Mango::MaterialManager::SetUniformBuffer(m, 0, 0, m_CameraUniformBuffer);

                auto ub = Mango::UniformBuffer::Create(sizeof(ObjectData));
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

        void Update(Mango::F32 ts) override
        {
            constexpr float camSpeed = 2.0f;

            Mango::Window* window = Mango::Engine::GetWindow();
            if (window->IsKeyPressed(Mango::Key::W))
                m_Camera.Position += m_Camera.FrontDirection * camSpeed * ts;
            if (window->IsKeyPressed(Mango::Key::S))
                m_Camera.Position -= m_Camera.FrontDirection * camSpeed * ts;
            if (window->IsKeyPressed(Mango::Key::D))
                m_Camera.Position += m_Camera.GetRightDirection() * camSpeed * ts;
            if (window->IsKeyPressed(Mango::Key::A))
                m_Camera.Position -= m_Camera.GetRightDirection() * camSpeed * ts;
            
            m_Camera.FrontDirection = m_Position - m_Camera.Position;

            m_Camera.Update();
            m_CameraData.View = m_Camera.GetViewMatrix();
            m_CameraData.Projection = m_Camera.GetProjectionMatrix();
            m_CameraData.CameraPosition = glm::vec4{m_Camera.Position, 0.0f};
            m_CameraUniformBuffer->Write(&m_CameraData, sizeof(m_CameraData));
        }

        void Render(Mango::F32 ts) const override { Mango::Renderer3D::DrawList(m_Renderables); }

        void ImGuiRender(Mango::F32 ts) override
        {
            ImGui::Begin("Settings");
            if (ImGui::InputFloat3("Object pos", &m_Position[0]) || ImGui::SliderFloat("Object scale", &m_Scale[0], 0.01f, 5.0f))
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
        Mango::EventConnection<Mango::WindowResizedEvent> m_WindowResizedConnection;

        std::vector<Mango::Shared<Mango::UniformBuffer>> m_ObjectUniformBuffers;
        Mango::Shared<Mango::UniformBuffer> m_LightUniformBuffer;
        Mango::Shared<Mango::UniformBuffer> m_CameraUniformBuffer;
        CameraData m_CameraData;
        ObjectData m_ObjectData;
        Mango::Camera3D m_Camera{};
        Mango::LightData m_LightData{};

        glm::vec3 m_Position{0.0f};
        glm::vec3 m_Scale{1.0f};
        Mango::ResourceHandle m_Mesh;
        std::vector<Mango::Renderable3D> m_Renderables;
    };

    Mango::Application* CreateApp([[maybe_unused]] const std::vector<std::string>& args) { return new Sandbox; }
} // namespace

int main(int argc, char** argv) { return Mango::Main::Run(argc, argv, CreateApp); }
