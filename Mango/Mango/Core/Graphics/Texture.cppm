export module Mango.Core:Graphics.Texture;
import :Graphics.Image;
import :Common;
import :Memory.Smart;
import :Resource.Resource;
import std;

export namespace Mango {
    class Texture
    {
    public:
        Texture() = default;
        Texture(ResourceHandle picture);
        Texture(const Picture* picture);
        ~Texture() = default;

        Texture(const Texture& other) = default;
        Texture& operator=(const Texture& other) = default;

        Texture(Texture&& other) = default;
        Texture& operator=(Texture&& other) = default;

        bool HasImage() const { return m_Image.Raw(); }
        Shared<Image>& GetImage() { return m_Image; }

        U32 GetWidth() const { return m_Image->GetWidth(); }
        U32 GetHeight() const { return m_Image->GetHeight(); }

    private:
        void FromPicture(const Picture* picture);

    private:
        Shared<Image> m_Image;
    };
} // namespace Mango
