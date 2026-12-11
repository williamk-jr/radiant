#pragma once

#include "radiant/core/engine/font/Font.h"
#include "radiant/core/engine/widgets/widget.h"

namespace Radiant {
	class LabelWidget : public Widget {
		public:
			LabelWidget(std::string value, std::shared_ptr<Widget> parent, uint32_t width, uint32_t height);

			LabelWidget(std::string             value,
			            std::shared_ptr<Widget> parent,
			            uint32_t                positionX,
			            uint32_t                positionY,
			            uint32_t                width,
			            uint32_t                height);

			void render(std::shared_ptr<RenderContext> context) override;

		private:
			std::string value;
	};
} // namespace Radiant
