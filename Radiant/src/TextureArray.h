
#include "VulkanDevice.h"

namespace Radiant {

	struct Image
	{
		VkImage Image;
		VmaAllocation Allocation;
		VkImageView ImageView;
		VkSampler Sampler;
	};

	class TextureArray
	{
	public:
		TextureArray(std::vector<std::string> filepaths);
		~TextureArray();

		VkDescriptorSet GetDescriptorSet() { return m_DescriptorSet; }
	private:
		std::vector<std::string> m_Filepaths;
		std::vector<Image> m_Images;

		VkDescriptorSetLayout m_DescriptorSetLayout;
		VkDescriptorSet m_DescriptorSet;
	};

}