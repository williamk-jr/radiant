#include "radiant/core/engine/widgets/LabelWidget.h"

#include "radiant/core/render/Instance.h"
#include "radiant/core/render/batch/RenderBatch.h"
#include "radiant/util/Box.h"

#include <memory>

namespace Radiant {
	LabelWidget::LabelWidget(std::string value, std::shared_ptr<Widget> parent, uint32_t width, uint32_t height)
	    : Widget(parent, width, height), value(value) {}

	LabelWidget::LabelWidget(std::string             value,
	                         std::shared_ptr<Widget> parent,
	                         uint32_t                positionX,
	                         uint32_t                positionY,
	                         uint32_t                width,
	                         uint32_t                height)
	    : Widget(parent, positionX, positionY, width, height), value(value) {}

	void LabelWidget::render(std::shared_ptr<RenderContext> context) {
		Widget::render(context);

		std::unique_ptr<RenderBatch> typographicGeometry = context->getFontManager().compileStringGeometry(
		    context->getFontManager().getDefaultFont(), this->getLayoutBox().getContentBox(), this->value);

		for (Instance i : typographicGeometry->instances) {
			context->appendTypographic(i);
		}
	};
} // namespace Radiant
