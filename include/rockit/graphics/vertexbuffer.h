//#pragma once
//
//#include <rockit/core/resource.h>
//
//namespace Rockit
//{
//    class VertexBuffer : public Resource, public Bindable
//    {
//    public:
//
//
//        VertexType type;
//
//        VertexBuffer() = delete;
//        VertexBuffer(const VertexBuffer&) = delete;
//        VertexBuffer& operator=(const VertexBuffer&) = delete;
//        VertexBuffer& operator=(VertexBuffer&&) = delete;
//        explicit VertexBuffer(VertexBuffer::Description description) : Resource(false) {
//            type = description.type;
//        }
//        virtual ~VertexBuffer() = default;
//
//        virtual void Update(uint32_t size, void* data) = 0;
//    };
//}