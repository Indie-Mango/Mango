module;
#include "Mango/Core/Macro/Macro.hpp"

export module Mango.Core:Graphics.Pipeline;
import :Graphics.VertexBuffer;
import :Common;
import :IO.Filesystem;
import :Memory.Smart;
import std;

export namespace Mango {
    enum class PipelineInputType : U8
    {
        TriangleList,
        TriangleStrip,
        Point,
        Line,
    };

    enum class PipelinePolygonMode : U8
    {
        Fill,
        Line,
        Point
    };

    enum class PipelineCullMode : U8
    {
        None,
        Back,
        Front
    };

    enum class PipelineFace : U8
    {
        CounterClockWise,
        ClockWise
    };

    enum class PipelineDescriptorType : U8
    {
        UniformBuffer,
        Texture,
    };

    enum class PipelineStage : U8
    {
        None = 0,
        Vertex = BIT(0),
        Fragment = BIT(1),
        All = Vertex | Fragment
    };

    enum class PipelineDepthCompare : U8
    {
        Disabled = 0,
        Less,
        Greater
    };

    struct PipelineDescriptor
    {
        U32 Binding;
        PipelineDescriptorType Type;
    };

    struct PipelineDescriptorSet
    {
        std::vector<PipelineDescriptor> Descriptors;
        U32 Set;
        PipelineStage Stage = PipelineStage::None;
    };

    struct PipelineLayout
    {
        std::vector<PipelineDescriptorSet> DescriptorSets;
    };

    struct PipelineInfo
    {
        VertexBufferLayout VBOLayout = {};
        VertexBufferLayout InstanceVBOLayout = {};

        Mango::PipelineLayout PipelineLayout;

        PipelineInputType InputType = PipelineInputType::TriangleList;
        PipelinePolygonMode PolygonMode = PipelinePolygonMode::Fill;
        PipelineCullMode CullMode = PipelineCullMode::None;
        PipelineFace FrontFace = PipelineFace::CounterClockWise;
        PipelineDepthCompare DepthCompare = PipelineDepthCompare::Less;
        bool DepthWrite = true;
    };

    class Pipeline
    {
    public:
        static Shared<Pipeline> Create(const PipelineInfo& pipelineInfo, const File& vertShader, const File& fragShader);
        virtual ~Pipeline() = default;

        Pipeline(const Pipeline&) = delete;
        Pipeline& operator=(const Pipeline&) = delete;

        Pipeline(Pipeline&&) = delete;
        Pipeline& operator=(Pipeline&&) = delete;

    protected:
        Pipeline() = default;
    };
} // namespace Mango
