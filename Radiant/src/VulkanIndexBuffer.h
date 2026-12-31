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
		uint32_t GetIndexCount()  { return m_Size/sizeof(uint32_t); }
	private:
		uint32_t m_Size;
		Scope<VulkanBuffer> m_Buffer;
	};
}