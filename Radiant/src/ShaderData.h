#pragma once

#include <vector>
#include <string>

namespace Radiant {

	enum class ShaderDataType
	{
		float2, float3, float4
	};

	struct VertexInput
	{
		uint32_t Binding = 0;
		uint32_t Stride = 0;
		std::vector<VertexAttribute> Attributes;
	};

	struct VertexAttribute
	{
		std::string Name;
		uint32_t Location;
		uint32_t Offset;
		ShaderDataType Type;
	};

}