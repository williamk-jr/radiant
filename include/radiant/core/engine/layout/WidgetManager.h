#pragma once
#include "radiant/core/engine/widgets/widget.h"
#include "radiant/core/render/Window.h"
#include "radiant/core/render/batch/RenderBatch.h"
#include "radiant/css/Parser.h"

#include <memory>

namespace Radiant {
	class WidgetManager {
		public:
			WidgetManager(Window& window, StyleSheetParser::Parser& styleSheetParser);

			std::shared_ptr<Widget>   getRootWidget();
			StyleSheetParser::Parser& getStyleSheetParser();
			RenderBatch               createRenderBatch(std::shared_ptr<RenderContext> context);

		private:
			StyleSheetParser::Parser& styleSheetParser;
			std::shared_ptr<Widget>   rootWidget;
			// std::unordered_map<typename Key, typename Tp>
	};
} // namespace Radiant
