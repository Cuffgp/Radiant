#include "VulkanBuffer.h"

#include "vulkan/vk_enum_string_helper.h"

namespace Radiant {

	VulkanBuffer::VulkanBuffer(uint32_t size, VkBufferUsageFlags usage, VmaAllocationCreateFlags allocationFlags)
		: m_AllocationFlags(allocationFlags), m_Size(size)
	{

		VkBufferCreateInfo bufferInfo
		{
		.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
		.size = size,
		.usage = usage
		};

		VmaAllocationCreateInfo allocInfo
		{
		.flags = allocationFlags,
		.usage = VMA_MEMORY_USAGE_AUTO
		};

		vmaCreateBuffer(VulkanDevice::Get().Allocator(), &bufferInfo, &allocInfo, &m_Buffer, &m_Allocation, nullptr);
	}

	VulkanBuffer::~VulkanBuffer()
	{
		vmaDestroyBuffer(VulkanDevice::Get().Allocator(), m_Buffer, m_Allocation);
	}

	void VulkanBuffer::WriteToBuffer(void* data, uint32_t size)
	{
		vmaCopyMemoryToAllocation(VulkanDevice::Get().Allocator(), data, m_Allocation, 0, size);
	}

	void VulkanBuffer::ReadFromBuffer(void* data, uint32_t size)
	{
		vmaCopyAllocationToMemory(VulkanDevice::Get().Allocator(), m_Allocation, 0, data, size);
	}

	void VulkanBuffer::GetAddress()
	{
		auto device = VulkanDevice::Get().Device();

		VkBufferDeviceAddressInfo uBufferBdaInfo
		{
			.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
			.buffer = m_Buffer
		};
		m_Address = vkGetBufferDeviceAddress(device, &uBufferBdaInfo);
	}
}