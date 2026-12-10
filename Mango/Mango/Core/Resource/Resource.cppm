module;
#include <fastgltf/types.hpp>

export module Mango.Core:Resource.Resource;
import :IO.Filesystem;
import :Graphics.Image;
import :Math;
import :Common;
import :Memory.Smart;
import :Graphics.VertexBuffer;
import :Graphics.IndexBuffer;
import std;

export namespace Mango {

    struct Resource
    {
        Resource() = default;
        Resource(const Path& path) : File(path, FileMode::Read) {}
        virtual ~Resource() = default;

        Resource(const Resource& other) = delete;
        Resource& operator=(const Resource& other) = delete;

        Resource(Resource&& other) = delete;
        Resource& operator=(Resource&& other) = delete;

        virtual bool Load() = 0;
        virtual void Unload() = 0;

        bool IsLoaded() const { return Loaded; }

        Mango::File File;
        bool Loaded = false;
    };

    struct Picture : Resource
    {
        Picture() = default;
        Picture(const Path& path, ImageFormat format) : Resource(path), Format(format) {}
        Picture(U32 width, U32 height, U32 channels, std::byte* data, ImageFormat format) :
            Width(width), Height(height), Channels(channels), Data(data), Format(format)
        {
        }
        ~Picture() override = default;

        Picture(const Picture& other) = delete;
        Picture& operator=(const Picture& other) = delete;

        Picture(Picture&& other) = delete;
        Picture& operator=(Picture&& other) = delete;

        bool Load() override;
        void Unload() override;

        U32 Width = 0, Height = 0, Channels = 0;
        std::byte* Data = nullptr;
        ImageFormat Format = ImageFormat::RGBA8Srgb;
    };

    struct MeshVertex
    {
        glm::vec3 Position{};
        glm::vec3 Normal{};
        glm::vec2 TexCoord{};
    };

    struct SubMesh
    {
        Shared<Mango::VertexBuffer> VertexBuffer;
        Shared<Mango::IndexBuffer> IndexBuffer;

        glm::mat4 Model;

        MaterialHandle Material;
    };

    struct MeshMaterial
    {
        glm::vec4 BaseColor{1.0f};
        glm::vec3 EmissiveColor{0.0f};

        F32 Metallic = 1.0f;
        F32 Roughness = 1.0f;

        bool DoubleSided = false;
        F32 AlphaCutoff = 0.5f;

        fastgltf::AlphaMode AlphaMode = fastgltf::AlphaMode::Opaque;
    };

    struct Mesh : Resource
    {
        Mesh() = default;
        Mesh(const Path& path) : Resource(path) {}
        ~Mesh() override = default;

        Mesh(const Mesh& other) = delete;
        Mesh& operator=(const Mesh& other) = delete;

        Mesh(Mesh&& other) = delete;
        Mesh& operator=(Mesh&& other) = delete;

        bool Load() override;
        void Unload() override;

        std::vector<SubMesh> SubMeshes;
        std::vector<MaterialHandle> Materials;

    private:
        MaterialHandle ImportMaterial(const fastgltf::Material& src, const fastgltf::Asset& asset) const;
    };
} // namespace Mango
