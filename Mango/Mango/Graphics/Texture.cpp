#include "Texture.hpp"

#include "Mango/Debug/Profile.hpp"
#include "Mango/Main/Engine.hpp"
#include "Mango/Resource/Resource.hpp"
#include "Mango/Resource/ResourceManager.hpp"

namespace Mango {
    Texture::Texture(ResourceHandle picture)
    {
        MANGO_PROFILE_SCOPE()

        auto* rawPicture = reinterpret_cast<Picture*>(ResourceManager::ToRaw(picture));
        FromPicture(rawPicture);
    }

    Texture::Texture(const Picture* picture)
    {
        MANGO_PROFILE_SCOPE()
        
        FromPicture(picture);
    }

    void Texture::FromPicture(const Picture* picture)
    {
        m_Image =
                Image::Create(picture->Width, picture->Height, picture->Format, ImageType::Color, ImageUsage::Texture, picture->Data);
    }
} // namespace Mango
