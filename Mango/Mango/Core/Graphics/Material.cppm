export module Mango.Core:Graphics.Material;
import :Graphics.Texture;
import :Common;
import :Memory.Smart;
import :Graphics.UniformBuffer;
import :Graphics.Image;
import std;

export namespace Mango {

    class Material
    {
    public:
        static Shared<Material> Create(PipelineHandle pipeline);
        virtual ~Material() = default;

        Material(const Material&) = delete;
        Material& operator=(const Material&) = delete;

        Material(Material&&) = delete;
        Material& operator=(Material&&) = delete;

        virtual void Update() = 0;
        virtual void Bind() = 0;

        Shared<UniformBuffer>& GetUniformBuffer(U32 set, U32 binding);
        void SetUniformBuffer(U32 set, U32 binding, const Shared<UniformBuffer>& buffer);

        Texture& GetTexture(U32 set, U32 binding);
        void SetTexture(U32 set, U32 binding, const Texture& texture);

    protected:
        Material() = default;

    protected:
        struct BufferBinding
        {
            Shared<UniformBuffer> Buffer;
            U32 Set = 0, Binding = 0;
        };

        struct TextureBinding
        {
            Mango::Texture Texture;
            U32 Set = 0, Binding = 0;
        };

        std::vector<BufferBinding> m_Buffers;
        std::vector<TextureBinding> m_Textures;

        bool m_Dirty = false;
    };
} // namespace Mango
