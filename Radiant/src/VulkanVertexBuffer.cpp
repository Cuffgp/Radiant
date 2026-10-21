#include "VulkanVertexBuffer.h"

namespace Radiant {

	VulkanVertexBuffer::VulkanVertexBuffer(void* data, uint32_t size):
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
			VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
			VMA_ALLOCATION_CREATE_STRATEGY_MIN_MEMORY_BIT);

		auto cmd = VulkanDevice::Get().BeginSingleTimeCommands();
		VulkanDevice::Get().CopyBuffer(transferBuffer.GetBuffer(), m_Buffer->GetBuffer(), size);
		VulkanDevice::Get().EndSingleTimeCommands(cmd);
	}

	VulkanVertexBuffer::~VulkanVertexBuffer()
	{

	}

	void VulkanVertexBuffer::Bind(VkCommandBuffer cmd)
	{
		const VkDeviceSize offset = 0;
		auto buffer = m_Buffer->GetBuffer();

		vkCmdBindVertexBuffers(cmd, 0, 1, &buffer, &offset);
	}
}