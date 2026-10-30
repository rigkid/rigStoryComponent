#pragma once

#include <entt/entt.hpp>
#include <string>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Named paragraph style - data only. Speaks `rig.story.paragraph_style`.
 * @details Identity only. Font / size / colour live on `rig.layout.paragraph_style`.
 * `name` is editor-only; the document names the entity with `rig.meta.named`.
 */
struct CStoryParagraphStyle {
	std::string name;
	entt::entity basedOn{entt::null};
	int listKind = 0; ///< 0 = none, 1 = bullet, 2 = numbered
	bool keepWithNext = false;	   ///< Headings: never last on a page — break before instead
	bool keepWithPrevious = false; ///< Captions: never first on a page — travel with prior block

	std::vector<sProp> GetProperties() {
		static const char* const kList[] = {"None", "Bullet", "Numbered"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "List", EPT_ENUM, &listKind, kList, 3},
				{2, "Keep With Next", EPT_BOOL, &keepWithNext},
				{3, "Keep With Previous", EPT_BOOL, &keepWithPrevious}};
	}
};

/**
 * @brief Named character style - data only. Speaks `rig.story.character_style`.
 */
struct CStoryCharacterStyle {
	std::string name;
	entt::entity basedOn{entt::null};

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name}};
	}
};

/**
 * @brief Placed figure - data only. Speaks `rig.story.image`.
 * @details `path` is packet-relative or absolute. `width` / `height` are page
 * units; 0 means compose fits the column and keeps aspect.
 */
struct CStoryImage {
	std::string path;
	std::string altText;
	float width = 0.f;
	float height = 0.f;

	std::vector<sProp> GetProperties() {
		return {{0, "Path", EPT_STRING, &path},
				{1, "Alt", EPT_STRING, &altText},
				{2, "Width", EPT_FLOAT, &width},
				{3, "Height", EPT_FLOAT, &height}};
	}
};

/**
 * @brief One character run inside a paragraph.
 */
struct StoryRun {
	std::string text;
	entt::entity style{entt::null};
};

/**
 * @brief Paragraph - data only. Speaks `rig.story.paragraph`.
 */
struct CStoryParagraph {
	entt::entity style{entt::null};
	int breakType = 0; ///< 0 = none, 1 = column, 2 = page, 3 = section (new page only if it won't fit)
	std::vector<StoryRun> runs;

	std::vector<sProp> GetProperties() {
		static const char* const kBreak[] = {"None", "Column", "Page", "Section"};
		return {{0, "Break", EPT_ENUM, &breakType, kBreak, 4}};
	}
};

/**
 * @brief One occupied table cell.
 */
struct StoryCell {
	int column = 0;
	int row = 0;
	int columnSpan = 1;
	int rowSpan = 1;
	std::vector<entt::entity> blocks;
};

/**
 * @brief Semantic table - data only. Speaks `rig.story.table`.
 */
struct CStoryTable {
	int columnCount = 1;
	int headerRowCount = 0;
	int footerRowCount = 0;
	std::vector<float> columnWidths; ///< fractional; empty = equal columns
	std::vector<float> rowHeights;	 ///< authored row heights (pt); empty = auto from leading
	entt::entity style{entt::null};
	std::vector<StoryCell> cells;

	std::vector<sProp> GetProperties() {
		return {{0, "Columns", EPT_INT, &columnCount},
				{1, "Header Rows", EPT_INT, &headerRowCount},
				{2, "Footer Rows", EPT_INT, &footerRowCount}};
	}
};

/**
 * @brief Editorial flow - data only. Speaks `rig.story.flow`.
 */
struct CStoryFlow {
	std::string name;
	std::vector<entt::entity> blocks;

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name}};
	}
};

/**
 * @brief Ordered flows of a document (chapters of a book) - data only.
 * Speaks `rig.story.book`.
 * @details Each entry is a `CStoryFlow` entity. Compose places flows in book
 * order; without a book the order falls back to each flow's start page index.
 */
struct CStoryBook {
	std::string name;
	std::vector<entt::entity> flows;

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name}};
	}
};

} // namespace ecs
} // namespace rigkit
