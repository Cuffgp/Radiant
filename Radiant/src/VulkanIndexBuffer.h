#pragma once

#include "VulkanDevice.h"
#include "VulkanBuffer.h"

namespace Radiant {

	class VulkanIndexBuffer 
	{
	public:
		VulkanIndexBuffer(void* data, uint32_t size);
		~VulkanIndexBuffer();

		void Bind(VkCommandBuffer cmd);
	private:
		uint32_t m_Size;
		Scope<VulkanBuffer> m_Buffer;
	};
}