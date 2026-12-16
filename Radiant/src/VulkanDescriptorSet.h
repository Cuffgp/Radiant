
#include "VulkanDevice.h"
#include "VulkanTexture.h"

namespace Radiant {

	class VulkanDescriptorSet
	{
	public:
		VulkanDescriptorSet(std::vector<VulkanTexture> textures);
		~VulkanDescriptorSet();
	private:
		VkDescriptorSetLayout m_Layout;
		VkDescriptorSet m_DescriptorSet;
	};

}