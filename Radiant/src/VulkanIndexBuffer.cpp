#include "VulkanIndexBuffer.h"

namespace Radiant {

	VulkanIndexBuffer::VulkanIndexBuffer(void* data, uint32_t size):
		m_Size(size)
	{
		// To do: Use a transfer buffer to a dedicated gpu resource

		VulkanBuffer transferBuffer(
			size,
			VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
			VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
			VMA_ALLOCATION_CREATE_MAPPED_BIT
			);
		transferBuffer.WriteToBuffer(data, size);

		m_Buffer = CreateScope<VulkanBuffer>(
			size,
			VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
			VMA_ALLOCATION_CREATE_STRATEGY_MIN_MEMORY_BIT);

		auto cmd = VulkanDevice::Get().BeginSingleTimeCommands();
		VulkanDevice::Get().CopyBuffer(transferBuffer.GetBuffer(), m_Buffer->GetBuffer(), size);
		VulkanDevice::Get().EndSingleTimeCommands(cmd);
	}

	VulkanIndexBuffer::~VulkanIndexBuffer()
	{

	}

	void VulkanIndexBuffer::Bind(VkCommandBuffer cmd)
	{
		vkCmdBindIndexBuffer(cmd, m_Buffer->GetBuffer(), 0, VK_INDEX_TYPE_UINT32);
	}

}