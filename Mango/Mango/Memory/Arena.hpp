#pragma once
#include "Mango/Common/CommonTypes.hpp"

namespace Mango {
    class Arena
    {
    public:
        Arena(USize size) : m_Size(size), m_Ptr(static_cast<std::byte*>(operator new(size))) {}

        ~Arena() { operator delete(m_Ptr); }

        Arena(const Arena&) = delete;
        Arena& operator=(const Arena&) = delete;
        Arena(Arena&&) = delete;
        Arena& operator=(Arena&&) = delete;

        void Reset() { m_Offset = 0; }

        template<typename T, typename... Args>
        T* Create(Args&&... args)
        {
            USize space = Space();
            void* aligned = m_Ptr + m_Offset;
            if (std::align(alignof(T), sizeof(T), aligned, space) == nullptr)
            {
                throw std::bad_alloc{};
            }

            m_Offset = static_cast<std::byte*>(aligned) - m_Ptr + sizeof(T);

            return ::new (aligned) T{std::forward<Args>(args)...};
        }

        template<typename T>
        void Destroy(T* ptr)
        {
            ptr->~T();

            m_Offset -= sizeof(T);
        }

        USize Space() const { return m_Size - m_Offset; }

    private:
        USize m_Size = 0;

        USize m_Offset = 0;
        std::byte* m_Ptr = nullptr;
    };
} // namespace Mango
