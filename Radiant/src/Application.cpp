
#include "Application.h"

#include "GLTFLoader.h"
#include "ObjLoader.h"

#include <filesystem>

namespace Radiant {

	struct UniformData 
	{
		glm::mat4 View;
		glm::mat4 Projection;
		glm::vec4 AmbientLight;
		glm::vec4 LightPosition;
		glm::vec4 LightColour;
	};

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
		m_Pipeline = CreateScope<VulkanPipeline>("assets/shaders/lighting_shader.spv");

		std::println("Current Path: {}", std::filesystem::current_path().string());

		std::println("Mat 4 size: {}", sizeof(glm::mat4));

		float quadVertices[] = 
		{	// Position          Normal            UV
			 -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
			  0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, // bottom-right
			  0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, // top-right
			 -0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f // top-left
		};

		uint32_t quadIndices[] = {
			0, 1, 2,
			2, 3, 0,
		};

		uint32_t QuadIndices[] = 
		{
			0, 1, 2, 2, 3, 0
		};

		auto loader = ObjLoader("assets/obj/cube.obj");

		auto textures = std::vector<std::string> 
		{	  "assets/textures/Wood_01.png",
			  "assets/textures/Wood_02.png",
			  "assets/textures/Wood_03.png",
			  "assets/textures/Wood_04.png" };

		m_Textures = CreateScope<TextureArray>(textures);

		m_Camera = Camera(glm::vec3{ 0., 0., -8. }, glm::vec3{ 0., 0., 1. });

		m_VertexBuffer = loader.GetVertexBuffer();
		m_IndexBuffer = loader.GetIndexBuffer();

		m_UniformBuffers.resize(VulkanRenderer::MaxFramesInFlight);

		for (auto& buffer : m_UniformBuffers)
		{
			buffer = CreateScope<VulkanBuffer>(
				sizeof(UniformData),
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
		UniformData shaderData;

		glm::mat4 rotation;

		while (!m_Window->ShouldClose())
		{
			m_Window->PollEvents();
			float time = m_Window->Time();
			float timestep = time - m_LastTime;
			m_LastTime = time;
			m_FrameCount++;

			m_Camera.OnUpdate(timestep);
			shaderData.View = m_Camera.GetView();
			shaderData.Projection = m_Camera.GetProjection();

			float intensity = 0.75f;
			shaderData.AmbientLight = glm::vec4(intensity, intensity, intensity, 1.0);
			shaderData.LightPosition = glm::vec4(0.0, 3 * std::sin(time), 3 * std::cos(time), 0.);
			shaderData.LightColour = glm::vec4(1.0, 0., 0., 0.);

			uint32_t frame = m_Renderer->CurrentFrame();

			rotation = glm::mat4{ 1 };
			rotation = glm::rotate(rotation, glm::radians(time*60), glm::vec3{1., 1., 0});

			m_UniformBuffers[frame]->WriteToBuffer(&shaderData, sizeof(UniformData));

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

			vkCmdDrawIndexed(cmd, m_IndexBuffer->GetIndexCount(), 1, 0, 0, 0);

			
			pushData.Transform = glm::translate(glm::mat4{1.}, {-4, 0, 0});
			pushData.TexIndex = 1;

			vkCmdPushConstants(
				cmd,
				m_Pipeline->GetLayout(),
				VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
				0,
				sizeof(pushData),
				&pushData);

			vkCmdDrawIndexed(cmd, m_IndexBuffer->GetIndexCount(), 1, 0, 0, 0);

			pushData.Transform = glm::translate(glm::mat4{ 1. }, glm::vec3(shaderData.LightPosition));
			pushData.TexIndex = 3;

			vkCmdPushConstants(
				cmd,
				m_Pipeline->GetLayout(),
				VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
				0,
				sizeof(pushData),
				&pushData);

			vkCmdDrawIndexed(cmd, m_IndexBuffer->GetIndexCount(), 1, 0, 0, 0);
			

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
