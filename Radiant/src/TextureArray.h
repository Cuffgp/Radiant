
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
		Image CreateImage(uint32_t width, uint32_t height, void* data);
		void CreateDescriptors();
	private:
		uint32_t m_TextureCount;
		std::vector<std::string> m_Filepaths;
		std::vector<Image> m_Images;

		VkDescriptorSetLayout m_DescriptorSetLayout;
		VkDescriptorSet m_DescriptorSet;
	};

}