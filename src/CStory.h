#pragma once

#include <string>
#include <vector>

#include <entt/entt.hpp>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Named paragraph style — data only. Speaks `rig.story.paragraph_style`.
 * @details Identity only. Font / size / colour live on `rig.layout.paragraph_style`.
 * `name` is editor-only; the document names the entity with `rig.meta.named`.
 */
struct CStoryParagraphStyle {
	std::string name;
	entt::entity basedOn{entt::null};
	int listKind = 0; ///< 0 = none, 1 = bullet, 2 = numbered

	std::vector<sProp> GetProperties() {
		static const char* const kList[] = {"None", "Bullet", "Numbered"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "List", EPT_ENUM, &listKind, kList, 3}};
	}
};

/**
 * @brief Named character style — data only. Speaks `rig.story.character_style`.
 */
struct CStoryCharacterStyle {
	std::string name;
	entt::entity basedOn{entt::null};

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name}};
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
 * @brief Paragraph — data only. Speaks `rig.story.paragraph`.
 */
struct CStoryParagraph {
	entt::entity style{entt::null};
	int breakType = 0; ///< 0 = none, 1 = column, 2 = page
	std::vector<StoryRun> runs;

	std::vector<sProp> GetProperties() {
		static const char* const kBreak[] = {"None", "Column", "Page"};
		return {{0, "Break", EPT_ENUM, &breakType, kBreak, 3}};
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
 * @brief Semantic table — data only. Speaks `rig.story.table`.
 */
struct CStoryTable {
	int columnCount = 1;
	int headerRowCount = 0;
	int footerRowCount = 0;
	std::vector<StoryCell> cells;

	std::vector<sProp> GetProperties() {
		return {{0, "Columns", EPT_INT, &columnCount},
				{1, "Header Rows", EPT_INT, &headerRowCount},
				{2, "Footer Rows", EPT_INT, &footerRowCount}};
	}
};

/**
 * @brief Editorial flow — data only. Speaks `rig.story.flow`.
 */
struct CStoryFlow {
	std::string name;
	std::vector<entt::entity> blocks;

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name}};
	}
};

} // namespace ecs
} // namespace rigkit
