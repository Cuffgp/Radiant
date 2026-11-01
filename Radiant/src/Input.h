#pragma once

#include "Base.h"

#include "KeyCodes.h"

namespace Radiant {

	class Input
	{
	public:

		static bool IsKeyDown(KeyCode keycode);
		static bool IsMouseButtonDown(MouseButton button);

		static glm::vec2 GetMousePosition();

		static void SetCursorMode(CursorMode mode);
	};
}