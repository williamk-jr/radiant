#pragma once

#include "radiant/core/engine/RenderContext.h"

#include <memory>

namespace Radiant {
	class Renderable {
		public:
			virtual void render(std::shared_ptr<RenderContext> context) = 0;
	};
} // namespace Radiant
