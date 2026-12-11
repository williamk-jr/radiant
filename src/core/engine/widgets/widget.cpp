#include "radiant/core/engine/widgets/widget.h"

#include "radiant/core/engine/LayoutBox.h"
#include "radiant/core/engine/RenderContext.h"
#include "radiant/core/engine/layout/LayoutManager.h"
#include "radiant/core/engine/layout/WidgetManager.h"
#include "radiant/css/StyleSheet.h"
#include "radiant/css/StyleSheetEntry.h"
#include "radiant/css/StyleSheetProperty.h"
#include "radiant/css/types/Unit.h"
#include "radiant/util/logger/Logger.h"

#include <memory>
#include <string>

namespace Radiant {
	Widget::Widget(std::shared_ptr<Widget> parent, uint32_t width, uint32_t height)
	    : parent(parent), manager(parent->manager), layoutBox(0, 0, width, height) {
		if (parent != nullptr) {
			parent->addChild(this);
		}
		this->updateLayout();
	}

	Widget::Widget(
	    std::shared_ptr<Widget> parent, uint32_t positionX, uint32_t positionY, uint32_t width, uint32_t height)
	    : parent(parent), manager(parent->manager), layoutBox(positionX, positionY, width, height) {
		if (parent != nullptr) {
			parent->addChild(this);
		}
		this->updateLayout();
	}

	Widget::Widget(WidgetManager& manager, uint32_t width, uint32_t height)
	    : parent(nullptr), manager(manager), layoutBox(0, 0, width, height) {
		this->updateLayout();
	}

	void Widget::addStyle(StyleSheetParser::StyleSheetProperty property, StyleSheetParser::StyleSheetEntry entry) {
		this->styleSheet.add(property, entry);
		this->updateLayout();
	}

	StyleSheetParser::StyleSheetEntry Widget::getStyle(StyleSheetParser::StyleSheetProperty property,
	                                                   StyleSheetParser::StyleSheetEntry    defaultEntry) {
		return this->styleSheet.getOrDefault(property, defaultEntry);
	}

	uint32_t Widget::getPositionX() {
		return this->layoutBox.getPaddingBoxX();
	}

	uint32_t Widget::getPositionY() {
		return this->layoutBox.getPaddingBoxY();
	}

	uint32_t Widget::getWidth() {
		return this->layoutBox.getPaddingBoxWidth();
	}

	uint32_t Widget::getHeight() {
		return this->layoutBox.getPaddingBoxHeight();
	}

	LayoutManager& Widget::getLayoutManager() {
		return this->layoutManager;
	}

	const LayoutBox& Widget::getLayoutBox() {
		return this->layoutBox;
	}

	void Widget::setPositionX(uint32_t x) {
		this->layoutBox.setPositionX(x);
	}

	void Widget::setPositionY(uint32_t y) {
		this->layoutBox.setPositionY(y);
	}

	void Widget::setWidth(uint32_t width) {
		this->layoutBox.setWidth(width);
	}

	void Widget::setHeight(uint32_t height) {
		this->layoutBox.setHeight(height);
	}

	void Widget::setTopOffset(uint32_t offset) {
		this->layoutBox.setTopOffset(offset);
	}

	void Widget::setBottomOffset(uint32_t offset) {
		this->layoutBox.setBottomOffset(offset);
	}

	void Widget::setLeftOffset(uint32_t offset) {
		this->layoutBox.setLeftOffset(offset);
	}

	void Widget::setRightOffset(uint32_t offset) {
		this->layoutBox.setRightOffset(offset);
	}

	std::vector<Widget*> Widget::getChildren() {
		return this->children;
	}

	std::shared_ptr<Widget> Widget::getParent() {
		return this->parent;
	}

	void Widget::addChild(Widget* child) {
		this->children.push_back(child);
		this->updateLayout();
	}

	void Widget::render(std::shared_ptr<RenderContext> context) {

		StyleSheetParser::StyleSheetEntry backgroundColorEntry = this->getStyle(
		    StyleSheetParser::StyleSheetProperty::BACKGROUND_COLOR, {{StyleSheetParser::Types::Color(255, 0, 0, 255)}});

		StyleSheetParser::Types::Color backgroundColor =
		    backgroundColorEntry.get<StyleSheetParser::Types::Color>().value();

		context->appendSimple({
		    {backgroundColor.getRed(), backgroundColor.getGreen(), backgroundColor.getBlue(),
		     backgroundColor.getAlpha()},
		    {this->getPositionX(), this->getPositionY()},
		    {this->getWidth(), this->getHeight()},
		});
	}

	void Widget::updateLayout() {
		this->layoutManager.updateLayout(this);
	}
} // namespace Radiant
