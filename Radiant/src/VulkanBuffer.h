#pragma once

#include "VulkanDevice.h"

namespace Radiant {

	class VulkanBuffer {
	public:
		VulkanBuffer(uint32_t size, VkBufferUsageFlags usage, VmaAllocationCreateFlags allocationFlags);
		~VulkanBuffer();

		void WriteToBuffer(void* data, uint32_t size);
		void ReadFromBuffer(void* data, uint32_t size);
		VkBuffer GetBuffer() { return m_Buffer; }
		VkDeviceAddress Address() { return m_Address; }

		void GetAddress();
	private:
		uint32_t m_Size;
		VkBuffer m_Buffer;
		VmaAllocation m_Allocation;
		VmaAllocationCreateFlags m_AllocationFlags;
		VkDeviceAddress m_Address;
	};

}