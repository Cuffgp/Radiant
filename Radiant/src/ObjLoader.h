#pragma once

#include "VulkanVertexBuffer.h"
#include "VulkanIndexBuffer.h"

namespace Radiant {

	class ObjLoader
	{
	public:
		struct Vertex
		{
			glm::vec3 Position = { 0., 0., 0. };
			glm::vec3 Normal = { 0., 0., 0. };
			glm::vec2 Uv = { 0., 0.};
		};

		struct Material
		{

		};
	public:
		ObjLoader(const std::string filepath);
		~ObjLoader();

		Ref<VulkanVertexBuffer> GetVertexBuffer() { return m_VertexBuffer; }
		Ref<VulkanIndexBuffer> GetIndexBuffer() { return m_IndexBuffer; }
	private:
		Ref<VulkanVertexBuffer> m_VertexBuffer;
		Ref<VulkanIndexBuffer> m_IndexBuffer;
	};


}