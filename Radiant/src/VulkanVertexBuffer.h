#pragma once

#include "VulkanDevice.h"
#include "VulkanBuffer.h"

namespace Radiant {

	class VulkanVertexBuffer 
	{
	public:
		VulkanVertexBuffer(void* data, uint32_t size);
		~VulkanVertexBuffer();

		void Bind(VkCommandBuffer cmd);
	private:
		uint32_t m_Size;
		Scope<VulkanBuffer> m_Buffer;
	};

}