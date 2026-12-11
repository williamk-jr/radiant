#pragma once

#include "radiant/core/engine/font/FontManager.h"
#include "radiant/core/render/batch/RenderBatch.h"

#include <vector>

namespace Radiant {
	class RenderContext {
		public:
			RenderContext(FontManager& fontManager);

			FontManager& getFontManager();

			void         appendSimple(Instance instance);
			bool         hasSimpleGeometry();
			RenderBatch& getSimpleGeometry();

			void         appendTypographic(Instance instance);
			bool         hasTypographicGeometry();
			RenderBatch& getTypographicGeometry();

		private:
			FontManager& fontManager;
			RenderBatch  simpleGeometry;
			RenderBatch  typographicGeometry;
	};
} // namespace Radiant
