#pragma once

#include "VulkanDevice.h"

namespace Radiant {

	class VulkanTexture
	{
	public:
		VulkanTexture(const std::string filepath);
		~VulkanTexture();

	private:
		uint32_t m_Width, m_Height;
		VkImage m_Image;
		VmaAllocation m_Allocation;
		VkImageView m_ImageView;
		VkSampler m_Sampler;
	};

}