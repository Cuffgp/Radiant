
#include "Application.h"

#include "GLTFLoader.h"

#include <filesystem>

namespace Radiant {

	struct PushData
	{
		glm::mat4x4 Transform;
		VkDeviceAddress Uniform;
		uint32_t TexIndex;
	};

	Application::Application()
	{
		s_Application = this;

		m_Window = CreateScope<Window>();
		m_Window->SetResizeCallback(RD_BIND_FN(Application::OnWindowResize));

		m_Renderer = CreateScope<VulkanRenderer>();
		m_Pipeline = CreateScope<VulkanPipeline>("assets/shaders/texture_shader.spv");

		std::println("Current Path: {}", std::filesystem::current_path().string());

		std::println("Mat 4 size: {}", sizeof(glm::mat4));

		float QuadVertices[] = 
		{
			-0.5f, -0.5f, 1.0f, 0.0f,
			 0.5f, -0.5f, 0.0f, 0.0f,
			 0.5f,  0.5f, 0.0f, 1.0f,
			-0.5f,  0.5f, 1.0f, 1.0f,
		};

		uint32_t QuadIndices[] = 
		{
			0, 1, 2, 2, 3, 0
		};

		//auto loader = GLTFLoader("assets/gltf/Lantern.glb");

		auto textures = std::vector<std::string> 
		{	  "assets/textures/Wood_01.png",
			  "assets/textures/Wood_02.png",
			  "assets/textures/Wood_03.png",
			  "assets/textures/Wood_04.png" };

		m_Textures = CreateScope<TextureArray>(textures);

		m_Camera = Camera(glm::vec3{ 0., 0., -4. }, glm::vec3{ 0., 0., 1. });

		m_ShaderData.View = m_Camera.GetView();
		m_ShaderData.Projection = m_Camera.GetProjection();

		m_VertexBuffer = CreateScope<VulkanVertexBuffer>(QuadVertices, 4 * 5 * sizeof(float));
		m_IndexBuffer = CreateScope<VulkanIndexBuffer>(QuadIndices, 6 * sizeof(uint32_t));

		m_UniformBuffers.resize(VulkanRenderer::MaxFramesInFlight);

		for (auto& buffer : m_UniformBuffers)
		{
			buffer = CreateScope<VulkanBuffer>(
				sizeof(ShaderData),
				VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
				VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
				VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT |
				VMA_ALLOCATION_CREATE_MAPPED_BIT);
			buffer->GetAddress();
		}

		

	}

	Application::~Application()
	{
		vkDeviceWaitIdle(VulkanDevice::Get().Device());
	}

	void Application::Run()
	{
		PushData pushData;

		glm::mat4 rotation;

		while (!m_Window->ShouldClose())
		{
			m_Window->PollEvents();
			float time = m_Window->Time();
			float timestep = time - m_LastTime;
			m_LastTime = time;
			m_FrameCount++;

			m_Camera.OnUpdate(timestep);
			m_ShaderData.View = m_Camera.GetView();
			m_ShaderData.Projection = m_Camera.GetProjection();

			uint32_t frame = m_Renderer->CurrentFrame();

			rotation = glm::mat4{ 1 };
			rotation = glm::rotate(rotation, glm::radians(time*60), glm::vec3{0., 0., 1});
			m_ShaderData.Transform = rotation;

			m_UniformBuffers[frame]->WriteToBuffer(&m_ShaderData, sizeof(ShaderData));

			auto cmd = m_Renderer->BeginFrame();
			m_Renderer->BeginSwapchainRendering();

			m_Pipeline->Bind(cmd);
			m_VertexBuffer->Bind(cmd);
			m_IndexBuffer->Bind(cmd);

			auto set = m_Textures->GetDescriptorSet();

			vkCmdBindDescriptorSets(cmd,
				VK_PIPELINE_BIND_POINT_GRAPHICS,
				m_Pipeline->GetLayout(),
				0, 1,
				&set,
				0, nullptr);

			pushData.Uniform = m_UniformBuffers[frame]->Address();
			pushData.Transform = rotation;
			pushData.TexIndex = 0;

			vkCmdPushConstants(
				cmd,
				m_Pipeline->GetLayout(),
				VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
				0,
				sizeof(pushData),
				&pushData);

			vkCmdDrawIndexed(cmd, 6, 1, 0, 0, 0);

			pushData.Transform = glm::translate(glm::mat4{1.}, {-2, 0, 0});
			pushData.TexIndex = 1;

			vkCmdPushConstants(
				cmd,
				m_Pipeline->GetLayout(),
				VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
				0,
				sizeof(pushData),
				&pushData);

			vkCmdDrawIndexed(cmd, 6, 1, 0, 0, 0);

			pushData.Transform = glm::translate(glm::mat4{ 1. }, { 2, 0, 0 });
			pushData.TexIndex = 3;

			vkCmdPushConstants(
				cmd,
				m_Pipeline->GetLayout(),
				VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
				0,
				sizeof(pushData),
				&pushData);

			vkCmdDrawIndexed(cmd, 6, 1, 0, 0, 0);

			m_Renderer->EndSwapchainRendering();
			m_Renderer->EndFrame();
			//std::println("Frame Finished");
		}
	}

	void Application::OnWindowResize(uint32_t width, uint32_t height)
	{
		//std::println("Window resized to {}x{}", width, height);
		m_Renderer->OnWindowResize(width, height);
		m_Camera.OnWindowResize();
	}
}
