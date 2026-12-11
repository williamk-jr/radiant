#include "radiant/core/engine/font/FontManager.h"

#include "radiant/core/engine/font/Font.h"
#include "radiant/core/engine/font/cache/FontCacheNode.h"
#include "radiant/core/engine/font/cache/FontGPUCache.h"
#include "radiant/core/render/TextureAtlas.h"
#include "radiant/core/render/batch/RenderBatch.h"
#include "radiant/core/render/models/Quad2D.h"
#include "radiant/util/debug/ExecutionProfiler.h"
#include "radiant/util/logger/Logger.h"

#include <cstdlib>
#include <freetype/freetype.h>
#include <freetype/ftglyph.h>
#include <freetype/fttypes.h>
#include <memory>
#include <string>

namespace Radiant {
	FontManager::FontManager() {
		this->fontCache    = std::make_unique<FontCache>(1024 * 4, FONT_CACHE_GLYPH | FONT_CACHE_SMALL_BITMAP);
		this->fontGpuCache = std::make_unique<FontGPUCache>();
		this->defaultFont =
		    std::make_unique<Font>(this->loadFont("/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf"));

		this->defaultFont->setPointSize(16);
	}

	Font FontManager::loadFont(std::filesystem::path path) {
		return {*this->fontCache, {path, 0}};
	}

	Font& FontManager::getDefaultFont() {
		return *this->defaultFont;
	}

	std::unique_ptr<RenderBatch> FontManager::compileStringGeometry(Font& font, Box boundingBox, std::string str) {
		FT_Size  size = this->fontCache->lookupPixelFontSize(font.fontFaceIdentifier, 0, font.size);
		uint32_t x    = (uint32_t)boundingBox.getMinX();
		uint32_t y    = (uint32_t)boundingBox.getMinY();

		uint32_t cursorX = 0;
		uint32_t cursorY = 0;

		std::unique_ptr<RenderBatch> renderBatch = std::make_unique<RenderBatch>();
		renderBatch->instances.reserve(str.size());

		// TODO: Wrap text based on words instead of characters.
		for (char charCode : str) {
			// Go to new line when encountering new line character.
			if (charCode == '\n') {
				int32_t ascender = size->metrics.ascender >> 6;
				cursorY += ascender;
				cursorX = 0;
				continue;
			}

			GlyphEntry glyphEntry      = this->getGlyphEntry(font, charCode);
			int32_t    absoluteCursorX = x + cursorX;
			int32_t    absoluteCursorY = y + cursorY;

			Box glyphBoundingBox = {(float)absoluteCursorX, (float)absoluteCursorY,
			                        (float)absoluteCursorX + glyphEntry.width,
			                        (float)absoluteCursorY + glyphEntry.height};

			bool shouldAdvance = true;
			if (!boundingBox.containsX(glyphBoundingBox)) {
				int32_t ascender = size->metrics.ascender >> 6;
				cursorY += ascender;
				cursorX       = 0;
				shouldAdvance = false;
			}

			/*
			 * BearingX and bearingY have the origin (0,0) in the bottom left corner by default.
			 * However, because most objects in this engine are positioned with the top left corner
			 * as the origin, we must transform the bearings to do so as well to keep consistency.
			 *
			 * BearingX stays unmodified.
			 * BearingY adds the difference between the character height and the ascender
			 * to the difference between the character height and bearingY.
			 *
			 * This effectively pads the top of the character a certain distance from the origin
			 * such that characters are positioned as if the bottom left origin+ascender were its bearing
			 * while still being able to position the text from the top left origin.
			 *
			 */
			int32_t ascender = size->metrics.ascender >> 6;
			int32_t bearingX = glyphEntry.left;
			int32_t bearingY = (static_cast<int32_t>(glyphEntry.height) - glyphEntry.top)
			                 + (ascender - static_cast<int32_t>(glyphEntry.height));

			int32_t placementX = absoluteCursorX + bearingX;
			int32_t placementY = absoluteCursorY + bearingY;

			renderBatch->instances.emplace_back(Instance{{0, 0, 255, 255},
			                                             {placementX, placementY},
			                                             {glyphEntry.width, glyphEntry.height},
			                                             {glyphEntry.uv.getMinX(), glyphEntry.uv.getMinY()},
			                                             {glyphEntry.uv.getMaxX(), glyphEntry.uv.getMaxY()}});

			if (shouldAdvance) {
				cursorX += glyphEntry.advance.x >> 16;
			}
			cursorY += glyphEntry.advance.y >> 16;
		}

		return std::move(renderBatch);
	}

	TextureAtlas& FontManager::getTextureAtlas() {
		return this->fontGpuCache->getTextureAtlas();
	}

	bool FontManager::isTextureAtlasDirty() {
		return this->fontGpuCache->isDirty();
	}

	void FontManager::markTextureAtlasClean() {
		this->fontGpuCache->markClean();
	}

	FT_BitmapGlyph FontManager::toBitmapGlyph(FT_Glyph glyph, FT_Render_Mode renderMode) {
		if (glyph->format != FT_GLYPH_FORMAT_BITMAP) {
			FT_Glyph_To_Bitmap(&glyph, renderMode, nullptr, false);
		}
		return (FT_BitmapGlyph)glyph;
	}

	GlyphEntry FontManager::getGlyphEntry(Font& font, unsigned long charCode) {
		GlyphIdentifier glyphId = {font.fontFaceIdentifier, (unsigned long)charCode, font.size};
		if (!fontGpuCache->hasEntry(glyphId)) {

			FontCacheNode<FT_Glyph> glyphNode =
			    this->fontCache->lookupGlyph(font.fontFaceIdentifier, charCode, font.size, font.size);

			if (glyphNode.isEmpty()) {
				Logger::info("Could not load char: " + std::to_string(charCode));
			}

			FT_BitmapGlyph bitmapGlyph = this->toBitmapGlyph(glyphNode.getValue(), FT_RENDER_MODE_NORMAL);
			fontGpuCache->addEntry(bitmapGlyph, glyphNode.getValue()->advance, glyphId);
		}

		return this->fontGpuCache->getEntry(glyphId);
	}
} // namespace Radiant
