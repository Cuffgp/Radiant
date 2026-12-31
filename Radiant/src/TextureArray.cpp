
#include "TextureArray.h"
#include "VulkanBuffer.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace Radiant {

	TextureArray::TextureArray(std::vector<std::string> filepaths) :
		m_Filepaths(filepaths)
	{
		auto device = VulkanDevice::Get().Device();

		m_TextureCount = m_Filepaths.size();
		m_Images.resize(m_TextureCount);

		int texWidth, texHeight, texChannels;

		for (int i = 0; i < m_TextureCount; i++)
		{
			stbi_uc* pixels = stbi_load(m_Filepaths[i].c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);

			if (!pixels)
			{
				std::println("Failed to load texture image!");
			}

			m_Images[i] = CreateImage(texWidth, texHeight, pixels);

			stbi_image_free(pixels);
		}

		CreateDescriptors();
	}

	TextureArray::~TextureArray()
	{
		auto device = VulkanDevice::Get().Device();

		for (auto& image : m_Images)
		{
			vkDestroyImageView(device, image.ImageView, nullptr);
			vmaDestroyImage(VulkanDevice::Get().Allocator(), image.Image, image.Allocation);
			vkDestroySampler(device, image.Sampler, nullptr);
		}

		vkDestroyDescriptorSetLayout(device, m_DescriptorSetLayout, nullptr);

	}

	Image TextureArray::CreateImage(uint32_t width, uint32_t height, void* data)
	{
		auto device = VulkanDevice::Get().Device();

		uint32_t imageSize = width * height * 4;
		Image image;

		VulkanBuffer transferBuffer(
			imageSize,
			VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
			VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
			VMA_ALLOCATION_CREATE_MAPPED_BIT);

		transferBuffer.WriteToBuffer(data, imageSize);

		VkImageCreateInfo imageInfo
		{
			.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
			.flags = 0, // Optional
			.imageType = VK_IMAGE_TYPE_2D,
			.format = VK_FORMAT_R8G8B8A8_SRGB,
			.extent{ .width = width,
					.height = height,
					.depth = 1 },
			.mipLevels = 1,
			.arrayLayers = 1,
			.samples = VK_SAMPLE_COUNT_1_BIT,
			.tiling = VK_IMAGE_TILING_OPTIMAL,
			.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
			.sharingMode = VK_SHARING_MODE_EXCLUSIVE,
			.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
		};

		VmaAllocationCreateInfo texImageAllocCI{ .usage = VMA_MEMORY_USAGE_AUTO };
		vmaCreateImage(VulkanDevice::Get().Allocator(),
			&imageInfo,
			&texImageAllocCI,
			&image.Image,
			&image.Allocation,
			nullptr);

		auto cmd = VulkanDevice::Get().BeginSingleTimeCommands();

		// Transition the image to transfer optimal
		VkImageMemoryBarrier2 barrierTexImage
		{
			.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
			.srcStageMask = VK_PIPELINE_STAGE_2_NONE,
			.srcAccessMask = VK_ACCESS_2_NONE,
			.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
			.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
			.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
			.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			.image = image.Image,
			.subresourceRange = { .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = 1, .layerCount = 1 }
		};

		VkDependencyInfo barrierTexInfo
		{
			.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
			.imageMemoryBarrierCount = 1,
			.pImageMemoryBarriers = &barrierTexImage
		};
		vkCmdPipelineBarrier2(cmd, &barrierTexInfo);

		VkBufferImageCopy copyRegions
		{
			.bufferOffset = 0,
			.imageSubresource{ .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .mipLevel = 0, .layerCount = 1 },
			.imageExtent{ .width = width,
						  .height = height,
						  .depth = 1 },
		};

		// Copy the buffer to the image
		vkCmdCopyBufferToImage(
			cmd,
			transferBuffer.GetBuffer(),
			image.Image,
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			1,
			&copyRegions
		);

		// Transition image for shader reading
		VkImageMemoryBarrier2 barrierTexImage2
		{
			.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
			.srcStageMask = VK_PIPELINE_STAGE_2_NONE,
			.srcAccessMask = VK_ACCESS_2_NONE,
			.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
			.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
			.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
			.image = image.Image,
			.subresourceRange = { .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = 1, .layerCount = 1 }
		};

		VkDependencyInfo barrierTexInfo2
		{
			.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
			.imageMemoryBarrierCount = 1,
			.pImageMemoryBarriers = &barrierTexImage2
		};
		vkCmdPipelineBarrier2(cmd, &barrierTexInfo2);

		VulkanDevice::Get().EndSingleTimeCommands(cmd);

		// Create the image view
		VkImageViewCreateInfo texViewCI
		{
			.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
			.image = image.Image,
			.viewType = VK_IMAGE_VIEW_TYPE_2D,
			.format = VK_FORMAT_R8G8B8A8_SRGB,
			.subresourceRange = { .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = 1, .layerCount = 1 }
		};
		vkCreateImageView(device, &texViewCI, nullptr, &image.ImageView);

		VkSamplerCreateInfo samplerInfo{};
		samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
		samplerInfo.magFilter = VK_FILTER_LINEAR;
		samplerInfo.minFilter = VK_FILTER_LINEAR;
		samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
		samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
		samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
		samplerInfo.anisotropyEnable = VK_TRUE;
		samplerInfo.maxAnisotropy = VulkanDevice::Get().PhysicalDeviceProperties().limits.maxSamplerAnisotropy;
		samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
		samplerInfo.unnormalizedCoordinates = VK_FALSE;
		samplerInfo.compareEnable = VK_FALSE;
		samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;
		samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
		samplerInfo.mipLodBias = 0.0f;
		samplerInfo.minLod = 0.0f;
		samplerInfo.maxLod = 0.0f;

		vkCreateSampler(device, &samplerInfo, nullptr, &image.Sampler);

		return image;
	}

	void TextureArray::CreateDescriptors()
	{
		auto device = VulkanDevice::Get().Device();

		std::vector<VkDescriptorImageInfo> textureDescriptors(m_TextureCount);
		for (int i = 0; i < m_TextureCount; i++)
		{
			textureDescriptors[i].imageLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL;
			textureDescriptors[i].imageView = m_Images[i].ImageView;
			textureDescriptors[i].sampler = m_Images[i].Sampler;
		}

		const VkDescriptorBindingFlags flags =
			VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT;

		VkDescriptorSetLayoutBindingFlagsCreateInfo bindingFlags{
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO,
			.bindingCount = 1,
			.pBindingFlags = &flags
		};

		VkDescriptorSetLayoutBinding descLayoutBindingTex{
			.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
			.descriptorCount = m_TextureCount,
			.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT
		};

		VkDescriptorSetLayoutCreateInfo setLayoutCI{
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
			.pNext = &bindingFlags,
			.bindingCount = 1,
			.pBindings = &descLayoutBindingTex
		};

		vkCreateDescriptorSetLayout(device, &setLayoutCI, nullptr, &m_DescriptorSetLayout);

		VkDescriptorSetVariableDescriptorCountAllocateInfo variableDescCountAI{
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO_EXT,
			.descriptorSetCount = 1,
			.pDescriptorCounts = &m_TextureCount
		};

		VkDescriptorSetAllocateInfo texDescSetAlloc{
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
			.pNext = &variableDescCountAI,
			.descriptorPool = VulkanDevice::Get().DescriptorPool(),
			.descriptorSetCount = 1,
			.pSetLayouts = &m_DescriptorSetLayout
		};

		vkAllocateDescriptorSets(device, &texDescSetAlloc, &m_DescriptorSet);

		VkWriteDescriptorSet writeDescSet{
			.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
			.dstSet = m_DescriptorSet,
			.dstBinding = 0,
			.descriptorCount = static_cast<uint32_t>(textureDescriptors.size()),
			.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
			.pImageInfo = textureDescriptors.data()
		};

		vkUpdateDescriptorSets(device, 1, &writeDescSet, 0, nullptr);
	}
}