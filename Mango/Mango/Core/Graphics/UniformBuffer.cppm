export module Mango.Core:Graphics.UniformBuffer;
import :Common;
import :Memory.Smart;
import std;

export namespace Mango {
    class UniformBuffer
    {
    public:
        static Shared<UniformBuffer> Create(USize size);
        virtual ~UniformBuffer() = default;

        UniformBuffer(const UniformBuffer&) = delete;
        UniformBuffer& operator=(const UniformBuffer&) = delete;

        UniformBuffer(UniformBuffer&&) = delete;
        UniformBuffer& operator=(UniformBuffer&&) = delete;

        virtual void Write(const void* data, USize size) = 0;
        virtual USize Size() = 0;

    protected:
        UniformBuffer() = default;
    };
} // namespace Mango
