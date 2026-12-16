
#include "GLTFLoader.h"

#define TINYGLTF3_ENABLE_FS
#include "tiny_gltf_v3.h"
#include "tiny_gltf_v3.c"

namespace Radiant {

	GLTFLoader::GLTFLoader(const std::string filepath)
	{
		tg3_parse_options opts;
		tg3_error_stack errors;
		tg3_model model;

		tg3_parse_options_init(&opts);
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

		std::println("Loaded glTF successfully!");
		std::println("Meshes: {}", data->meshes_count);
		std::println("Nodes: {}", data->nodes_count);
		std::println("Materials: {}", data->materials_count);
		std::println("Buffers: {}", data->buffers_count);
	}

	GLTFLoader::~GLTFLoader()
	{

	}

}