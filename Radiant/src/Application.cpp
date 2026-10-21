
#include "Application.h"

#include <filesystem>
#include "hlsl++.h"

namespace Radiant {

	Application::Application()
	{
		s_Application = this;

		m_Window = CreateScope<Window>();
		m_Window->SetResizeCallback(RD_BIND_FN(Application::OnWindowResize));

		m_Renderer = CreateScope<VulkanRenderer>();
		m_Pipeline = CreateScope<VulkanPipeline>("assets/simple_shader.spv");

		std::println("Current Path: {}", std::filesystem::current_path().string());

		float QuadVertices[] = 
		{
			-0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
			 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
			 0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
			-0.5f,  0.5f, 1.0f, 1.0f, 1.0f
		};

		uint32_t QuadIndices[] = 
		{
			0, 1, 2, 2, 3, 0
		};

		m_VertexBuffer = CreateScope<VulkanVertexBuffer>(QuadVertices, 4 * 5 * sizeof(float));
		m_IndexBuffer = CreateScope<VulkanIndexBuffer>(QuadIndices, 6 * sizeof(uint32_t));
	}

	Application::~Application()
	{
		vkDeviceWaitIdle(VulkanDevice::Get().Device());
	}

	void Application::Run()
	{
		while (!m_Window->ShouldClose())
		{
			m_Window->PollEvents();

			auto cmd = m_Renderer->BeginFrame();
			m_Renderer->BeginSwapchainRendering();

			m_Pipeline->Bind(cmd);
			m_VertexBuffer->Bind(cmd);
			m_IndexBuffer->Bind(cmd);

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
	}
}
