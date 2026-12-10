#include "Resource.hpp"

#include "Mango/Graphics/IndexBuffer.hpp"
#include "Mango/Graphics/MaterialManager.hpp"
#include "Mango/Graphics/UniformBuffer.hpp"
#include "Mango/Graphics/VertexBuffer.hpp"
#include "Mango/Main/Engine.hpp"
#include "Mango/Renderer/Renderer3D.hpp"

#include <fastgltf/core.hpp>
#include <fastgltf/tools.hpp>
#include <fastgltf/types.hpp>
#include <stb/stb_image.h>

namespace Mango {
    bool Picture::Load()
    {
        Loaded = false;

        Width = 0;
        Height = 0;
        Channels = 0;

        if (!File.IsOpen())
            return false;

        int w = 0, h = 0, c = 0;

        Data = reinterpret_cast<std::byte*>(stbi_load(File.String().c_str(), &w, &h, &c, STBI_rgb_alpha));

        if (!Data)
        {
            Logger::Error("Failed to load picture {}: {}", File.String(), stbi_failure_reason());

            return false;
        }

        Width = w;
        Height = h;
        Channels = 4;
        Loaded = true;

        return true;
    }

    void Picture::Unload()
    {
        Width = 0;
        Height = 0;
        Channels = 0;

        stbi_image_free(Data);

        Loaded = false;
    }

    bool Mesh::Load()
    {
        Loaded = false;

        SubMeshes.clear();
        Materials.clear();

        fastgltf::Parser parser;

        auto data = fastgltf::GltfDataBuffer::FromPath(File.GetPath());

        if (data.error() != fastgltf::Error::None)
        {
            Logger::Error("Failed to open glTF file {}", File.String());
            return false;
        }

        constexpr auto options = fastgltf::Options::LoadExternalBuffers | fastgltf::Options::LoadExternalImages;

        auto result = parser.loadGltf(data.get(), File.GetPath().parent_path(), options);

        if (result.error() != fastgltf::Error::None)
        {
            Logger::Error("Failed to parse glTF file: {}", fastgltf::getErrorMessage(result.error()));
            return false;
        }

        const auto& asset = result.get();

        Materials.reserve(asset.materials.size());

        for (const auto& gltfMaterial : asset.materials)
        {
            MaterialHandle handle = ImportMaterial(gltfMaterial, asset);

            Materials.push_back(handle);
        }

        for (const auto& node : asset.nodes)
        {
            if (!node.meshIndex.has_value())
                continue;

            const fastgltf::Mesh& mesh = asset.meshes[*node.meshIndex];
            auto matrix = fastgltf::getTransformMatrix(node);

            glm::mat4 model{1.0f};

            for (int col = 0; col < 4; col++)
                for (int row = 0; row < 4; row++)
                    model[col][row] = matrix[col][row];

            for (const auto& primitive : mesh.primitives)
            {
                if (primitive.type != fastgltf::PrimitiveType::Triangles)
                    continue;

                const auto* positionAttribute = primitive.findAttribute("POSITION");

                if (!positionAttribute)
                    continue;

                const auto& positionAccessor = asset.accessors[positionAttribute->accessorIndex];

                std::vector<MeshVertex> vertices(positionAccessor.count);
                std::vector<U32> indices;

                // Positions
                fastgltf::iterateAccessorWithIndex<fastgltf::math::fvec3>(
                        asset, positionAccessor, [&](fastgltf::math::fvec3 value, USize index) {
                            vertices[index].Position = {value.x(), value.y(), value.z()};
                        });

                // Normals
                if (const auto* attribute = primitive.findAttribute("NORMAL"))
                {
                    const auto& accessor = asset.accessors[attribute->accessorIndex];

                    fastgltf::iterateAccessorWithIndex<fastgltf::math::fvec3>(
                            asset, accessor, [&](fastgltf::math::fvec3 value, USize index) {
                                vertices[index].Normal = {value.x(), value.y(), value.z()};
                            });
                }

                // TexCoords
                if (const auto* attribute = primitive.findAttribute("TEXCOORD_0"))
                {
                    const auto& accessor = asset.accessors[attribute->accessorIndex];

                    fastgltf::iterateAccessorWithIndex<fastgltf::math::fvec2>(
                            asset, accessor,
                            [&](fastgltf::math::fvec2 value, USize index) { vertices[index].TexCoord = {value.x(), value.y()}; });
                }

                // Indices
                if (primitive.indicesAccessor.has_value())
                {
                    const auto& accessor = asset.accessors[*primitive.indicesAccessor];

                    indices.resize(accessor.count);

                    fastgltf::iterateAccessorWithIndex<U32>(asset, accessor, [&](U32 value, USize index) { indices[index] = value; });
                } else
                {
                    indices.reserve(vertices.size());

                    for (USize i = 0; i < vertices.size(); ++i)
                    {
                        indices.push_back(static_cast<U32>(i));
                    }
                }

                SubMesh submesh;

                VertexBufferLayout VBOLayout{ShaderDataType::Float3, ShaderDataType::Float3, ShaderDataType::Float2};

                submesh.VertexBuffer = VertexBuffer::Create(VBOLayout, static_cast<U32>(vertices.size()), vertices.data());
                submesh.IndexBuffer = IndexBuffer::Create(indices);
                submesh.Model = model;
                submesh.Material = Materials[primitive.materialIndex.value()];

                SubMeshes.push_back(std::move(submesh));
            }
        }

        Loaded = true;
        return true;
    }

    void Mesh::Unload()
    {
        SubMeshes.clear();
        Materials.clear();

        Loaded = false;
    }

    MaterialHandle Mesh::ImportMaterial(const fastgltf::Material& src, const fastgltf::Asset& asset) const
    {
        struct alignas(16) PBRMaterialData
        {
            glm::vec4 BaseColorFactor{1.0f, 1.0f, 1.0f, 1.0f};
            glm::vec4 EmissiveFactor{0.0f, 0.0f, 0.0f, 0.0f};

            F32 MetallicFactor = 1.0f;
            F32 RoughnessFactor = 1.0f;
            F32 AlphaCutoff = 0.5f;
            U32 Flags = 0;
        };

        enum PBRMaterialFlags : U8
        {
            HasBaseColorTexture = 1u << 0,
            HasMetallicRoughnessTexture = 1u << 1,
            AlphaMask = 1u << 2,
            HasNormalTexture = 1u << 3,
            HasOcclusionTexture = 1u << 4,
            HasEmissiveTexture = 1u << 5
        };

        MaterialHandle material = MaterialManager::CreateMaterial(Renderer3D::GetPbrPipeline());
        Renderer3D::InitMaterialUniformBuffers(material);
        Renderer3D::SetDefaultMaterialTextures(material);

        const auto& pbr = src.pbrData;

        PBRMaterialData data;

        data.BaseColorFactor = {static_cast<F32>(pbr.baseColorFactor[0]), static_cast<F32>(pbr.baseColorFactor[1]),
                                static_cast<F32>(pbr.baseColorFactor[2]), static_cast<F32>(pbr.baseColorFactor[3])};

        data.EmissiveFactor = {static_cast<F32>(src.emissiveFactor[0]), static_cast<F32>(src.emissiveFactor[1]),
                               static_cast<F32>(src.emissiveFactor[2]), 0.0f};

        data.MetallicFactor = static_cast<F32>(pbr.metallicFactor);

        data.RoughnessFactor = static_cast<F32>(pbr.roughnessFactor);

        data.AlphaCutoff = static_cast<F32>(src.alphaCutoff);

        if (src.alphaMode == fastgltf::AlphaMode::Mask)
            data.Flags |= AlphaMask;

        auto getImageBytes = [&](std::size_t imageIndex) -> std::optional<std::vector<std::byte>> {
            if (imageIndex >= asset.images.size())
                return std::nullopt;

            const auto& image = asset.images[imageIndex];

            std::vector<std::byte> result;

            const bool success = std::visit(
                    [&]<typename T1>(const T1& source) -> bool {
                        using T = std::decay_t<T1>;

                        if constexpr (std::is_same_v<T, fastgltf::sources::Array> || std::is_same_v<T, fastgltf::sources::Vector> ||
                                      std::is_same_v<T, fastgltf::sources::ByteView>)
                        {
                            result.assign(source.bytes.begin(), source.bytes.end());

                            return !result.empty();
                        } else if constexpr (std::is_same_v<T, fastgltf::sources::BufferView>)
                        {
                            if (source.bufferViewIndex >= asset.bufferViews.size())
                                return false;

                            const auto& view = asset.bufferViews[source.bufferViewIndex];

                            if (view.bufferIndex >= asset.buffers.size())
                                return false;

                            const auto& buffer = asset.buffers[view.bufferIndex];

                            return std::visit(
                                    [&]<typename T2>(const T2& bufferSource) -> bool {
                                        using B = std::decay_t<T2>;

                                        if constexpr (std::is_same_v<B, fastgltf::sources::Array> ||
                                                      std::is_same_v<B, fastgltf::sources::Vector> ||
                                                      std::is_same_v<B, fastgltf::sources::ByteView>)
                                        {
                                            const auto& bytes = bufferSource.bytes;

                                            if (view.byteOffset > bytes.size() || view.byteLength > bytes.size() - view.byteOffset)
                                            {
                                                return false;
                                            }

                                            const auto* begin = bytes.data() + view.byteOffset;

                                            result.assign(begin, begin + view.byteLength);

                                            return true;
                                        } else
                                        {
                                            return false;
                                        }
                                    },
                                    buffer.data);
                        } else
                        {
                            return false;
                        }
                    },
                    image.data);

            if (!success || result.empty())
                return std::nullopt;

            return result;
        };

        auto importTexture = [&](std::size_t textureIndex, U32 binding, U32 flag, bool srgb) {
            if (textureIndex >= asset.textures.size())
                return;

            const auto& gltfTexture = asset.textures[textureIndex];

            if (!gltfTexture.imageIndex.has_value())
                return;

            auto encodedBytes = getImageBytes(*gltfTexture.imageIndex);

            if (!encodedBytes)
            {
                Logger::Error("Failed to load image for binding {}", binding);
                return;
            }

            if (encodedBytes->size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
                return;

            int width = 0;
            int height = 0;
            int channels = 0;

            stbi_uc* decoded =
                    stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(encodedBytes->data()),
                                          static_cast<int>(encodedBytes->size()), &width, &height, &channels, STBI_rgb_alpha);

            if (!decoded)
            {
                Logger::Error("Failed to decode image: {}", stbi_failure_reason());
                return;
            }

            Picture picture{static_cast<U32>(width), static_cast<U32>(height), 4u, reinterpret_cast<std::byte*>(decoded),
                            srgb ? ImageFormat::RGBA8Srgb : ImageFormat::RGBA8Unorm};

            Texture texture(&picture);

            MaterialManager::SetTexture(material, 1, binding, texture);

            picture.Unload();

            data.Flags |= flag;
        };

        if (pbr.baseColorTexture)
        {
            importTexture(pbr.baseColorTexture->textureIndex, 1, HasBaseColorTexture, true);
        }

        if (pbr.metallicRoughnessTexture)
        {
            importTexture(pbr.metallicRoughnessTexture->textureIndex, 2, HasMetallicRoughnessTexture, false);
        }

        if (src.normalTexture)
        {
            importTexture(src.normalTexture->textureIndex, 3, HasNormalTexture, false);
        }

        if (src.occlusionTexture)
        {
            importTexture(src.occlusionTexture->textureIndex, 4, HasOcclusionTexture, false);
        }

        if (src.emissiveTexture)
        {
            importTexture(src.emissiveTexture->textureIndex, 5, HasEmissiveTexture, true);
        }

        Shared<UniformBuffer> buffer = UniformBuffer::Create(sizeof(PBRMaterialData));

        buffer->Write(&data, sizeof(PBRMaterialData));

        MaterialManager::SetUniformBuffer(material, 1, 0, buffer);

        return material;
    }
} // namespace Mango

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
