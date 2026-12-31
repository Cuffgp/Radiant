#pragma once

#include "Base.h"
#include "Window.h"
#include "VulkanRenderer.h"
#include "VulkanPipeline.h"
#include "VulkanIndexBuffer.h"
#include "VulkanVertexBuffer.h"
#include "TextureArray.h"
#include "Camera.h"

namespace Radiant {

	class Application
	{
	public:
		Application();
		~Application();

		void Run();

		Window& GetWindow() { return *m_Window; }
		static Application& Get() { return *s_Application; }

		void OnWindowResize(uint32_t width, uint32_t height);
	private:
		inline static Application* s_Application;

		float m_LastTime = 0.0f;
		uint32_t m_FrameCount = 0;

		Scope<Window> m_Window;
		Scope<VulkanRenderer> m_Renderer;
		Scope<VulkanPipeline> m_Pipeline;
		Ref<VulkanVertexBuffer> m_VertexBuffer;
		Ref<VulkanIndexBuffer> m_IndexBuffer;

		Scope<TextureArray> m_Textures;

		std::vector<Scope<VulkanBuffer>> m_UniformBuffers;

		Camera m_Camera;

	};

	Application* CreateApplication();

}