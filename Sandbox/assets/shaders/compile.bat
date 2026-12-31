C:/dev/slang-2026.19/bin/slangc.exe simple_shader.slang -target spirv -reflection-json simple_reflection.json -profile spirv_1_6 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o simple_shader.spv

C:/dev/slang-2026.19/bin/slangc.exe texture_shader.slang -target spirv -reflection-json texture_reflection.json -profile spirv_1_6 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o texture_shader.spv

C:/dev/slang-2026.19/bin/slangc.exe lighting_shader.slang -target spirv -reflection-json lighting_reflection.json -profile spirv_1_6 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o lighting_shader.spv