
#include "TextureArray.h"
#include "VulkanBuffer.h"

#include "stb_image.h"

namespace Radiant {

	TextureArray::TextureArray(std::vector<std::string> filepaths) :
		m_Filepaths(filepaths)
	{
		auto device = VulkanDevice::Get().Device();

		VkDeviceSize imageSize;
		uint32_t imageCount = m_Filepaths.size();
		m_Images.resize(imageCount);

		int texWidth, texHeight, texChannels;

		for (int i = 0; i < imageCount; i++)
		{
			stbi_uc* pixels = stbi_load(m_Filepaths[i].c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);
			imageSize = texWidth * texHeight * 4;

			//m_Width = texWidth;
			//m_Height = texHeight;

			if (!pixels)
			{
				std::println("Failed to load texture image!");
			}

			VulkanBuffer transferBuffer(
				imageSize,
				VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
				VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
				VMA_ALLOCATION_CREATE_MAPPED_BIT);

			transferBuffer.WriteToBuffer(pixels, imageSize);
			stbi_image_free(pixels);

			VkImageCreateInfo imageInfo
			{
				.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
				.flags = 0, // Optional
				.imageType = VK_IMAGE_TYPE_2D,
				.format = VK_FORMAT_R8G8B8A8_SRGB,
				.extent{ .width = static_cast<uint32_t>(texWidth),
						.height = static_cast<uint32_t>(texHeight),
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
				&m_Images[i].Image,
				&m_Images[i].Allocation,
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
				.image = m_Images[i].Image,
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
				.imageExtent{ .width = static_cast<uint32_t>(texWidth),
							  .height = static_cast<uint32_t>(texHeight),
							  .depth = 1 },
			};

			// Copy the buffer to the image
			vkCmdCopyBufferToImage(
				cmd,
				transferBuffer.GetBuffer(),
				m_Images[i].Image,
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
				.image = m_Images[i].Image,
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
				.image = m_Images[i].Image,
				.viewType = VK_IMAGE_VIEW_TYPE_2D,
				.format = VK_FORMAT_R8G8B8A8_SRGB,
				.subresourceRange = { .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = 1, .layerCount = 1 }
			};
			vkCreateImageView(device, &texViewCI, nullptr, &m_Images[i].ImageView);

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

			vkCreateSampler(device, &samplerInfo, nullptr, &m_Images[i].Sampler);

		}

		std::vector<VkDescriptorImageInfo> textureDescriptors(imageCount);
		for (int i = 0; i < imageCount; i++)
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
			.descriptorCount = imageCount,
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
			.pDescriptorCounts = &imageCount 
		};

		VkDescriptorSetAllocateInfo texDescSetAlloc{ 
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
			.pNext = &variableDescCountAI,
			.descriptorPool = VulkanDevice::Get().DescriptorPool(),
			.descriptorSetCount = 1,
			.pSetLayouts = &m_DescriptorSetLayout 
			//.descriptorSetCount = 0,
			//.pSetLayouts = nullptr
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
}