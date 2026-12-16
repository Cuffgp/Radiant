
#include "VulkanDescriptorSet.h"

namespace Radiant {

	VulkanDescriptorSet::VulkanDescriptorSet(std::vector<VulkanTexture> textures)
	{
		auto device = VulkanDevice::Get().Device();

		VkDescriptorBindingFlags descVariableFlag{ VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT };

		VkDescriptorSetLayoutBindingFlagsCreateInfo descBindingFlags
		{
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO,
			.bindingCount = 1,
			.pBindingFlags = &descVariableFlag
		};
		VkDescriptorSetLayoutBinding descLayoutBindingTex
		{
			.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
			.descriptorCount = uint32_t(textures.size()),
			.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT
		};
		VkDescriptorSetLayoutCreateInfo descLayoutTexCI{
			.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
			.pNext = &descBindingFlags,
			.bindingCount = 1,
			.pBindings = &descLayoutBindingTex
		};

		vkCreateDescriptorSetLayout(device, &descLayoutTexCI, nullptr, &m_Layout);
	}

	VulkanDescriptorSet::~VulkanDescriptorSet()
	{

	}

}