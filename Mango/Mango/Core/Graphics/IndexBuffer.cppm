export module Mango.Core:Graphics.IndexBuffer;
import :Common;
import :Memory.Smart;
import std;

export namespace Mango {
    class IndexBuffer
    {
    public:
        static Shared<IndexBuffer> Create(const std::vector<U32>& indices);
        virtual ~IndexBuffer() = default;

        IndexBuffer(const IndexBuffer&) = delete;
        IndexBuffer& operator=(const IndexBuffer&) = delete;

        IndexBuffer(IndexBuffer&&) = delete;
        IndexBuffer& operator=(IndexBuffer&&) = delete;

        virtual void SetData(const std::vector<U32>& data) = 0;

        U32 GetIndexCount() const { return m_IndexCount; }

    protected:
        IndexBuffer(const std::vector<U32>& indices);

    protected:
        USize m_Size = 0;
        U32 m_IndexCount = 0;
    };
} // namespace Mango
