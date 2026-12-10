module;
#include "Mango/Core/Debug/Profile.hpp"

module Mango.Core;
import std;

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
