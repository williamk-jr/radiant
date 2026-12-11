#include "radiant/core/engine/RenderContext.h"

#include "radiant/core/engine/font/FontManager.h"
#include "radiant/core/render/Instance.h"

namespace Radiant {

	RenderContext::RenderContext(FontManager& fontManager) : fontManager(fontManager) {}

	FontManager& RenderContext::getFontManager() {
		return this->fontManager;
	}

	void RenderContext::appendSimple(Instance instance) {
		this->simpleGeometry.instances.push_back(instance);
	}

	bool RenderContext::hasSimpleGeometry() {
		return !this->simpleGeometry.instances.empty();
	}

	RenderBatch& RenderContext::getSimpleGeometry() {
		return this->simpleGeometry;
	}

	void RenderContext::appendTypographic(Instance instance) {
		this->typographicGeometry.instances.push_back(instance);
	}

	bool RenderContext::hasTypographicGeometry() {

		return !this->typographicGeometry.instances.empty();
	}

	RenderBatch& RenderContext::getTypographicGeometry() {

		return this->typographicGeometry;
	}
} // namespace Radiant
