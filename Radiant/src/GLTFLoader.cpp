
#include "GLTFLoader.h"

#define TINYGLTF3_ENABLE_FS
#include "tiny_gltf_v3.h"
#include "tiny_gltf_v3.c"

#include "stb_image.h"

namespace Radiant {

	GLTFLoader::GLTFLoader(const std::string filepath)
	{
		tg3_parse_options opts = {};
		tg3_error_stack errors;
		tg3_model model;

		tg3_parse_options_init(&opts);
		//opts.images_as_is = 1;

		tg3_error_stack_init(&errors);

		tg3_error_code err = tg3_parse_file(&model, &errors, filepath.c_str(), filepath.length(), &opts);
		if (err != TG3_OK) 
		{
			for (uint32_t i = 0; i < errors.count; i++) 
			{
				std::println("[{}] {}\n", (int)errors.entries[i].severity,
					errors.entries[i].message ? errors.entries[i].message : "(null)");
			}
		}

		const tg3_model* data = &model;

		/*
		stbi_uc* pixels = stbi_load_from_memory(
			c.image.data,
			static_cast<int>(img.image.count),
			&w, &h, &comp,
			STBI_rgb_alpha // Force 4-channel RGBA
		);
		*/

		std::println("Loaded glTF successfully!");
		std::println("Meshes: {}", data->meshes_count);
		std::println("Nodes: {}", data->nodes_count);
		std::println("Materials: {}", data->materials_count);
		std::println("Buffers: {}", data->buffers_count);
		std::println("Buffer Views: {}", data->buffer_views_count);

		std::println("Buffer Length {}", data->buffers[0].byte_length);
		for (int i = 0; i < data->buffer_views_count; i++)
		{
			const auto& view = data->buffer_views[i];
			std::println("View {}, offset {}, length {}", i, view.byte_offset, view.byte_length);
		}

		std::println("Finished GLTF");
	}

	GLTFLoader::~GLTFLoader()
	{

	}

}