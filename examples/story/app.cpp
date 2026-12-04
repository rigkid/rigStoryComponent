#include "app.h"

#include "rendering/U_gladGlfw.h"
#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "ecs/MEcs.h"
#include "packs/rigComponent/src/rigComponent.h"
#include "packs/rigImGui/src/ImGuiPanel.h"
#include "packs/rigImGui/src/MWindow.h"
#include "packs/rigImGui/src/Mui.h"
#include "packs/rigImGui/src/rigImGui.h"
#include "packs/rigProject/src/rigProject.h"
#include "packs/rigStoryComponent/src/CStory.h"
#include "packs/rigStoryComponent/src/rigStoryComponent.h"

#include <algorithm>
#include <cstdlib>
#include <imgui.h>
#include <spdlog/spdlog.h>
#include <string>

namespace {

class StoryWindow : public rigkit::ImGuiPanel {
  public:
	StoryWindow()
		: ImGuiPanel("Story", ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoDocking |
								  ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar) {
	}

	void render() override {
		if (!isVisible()) {
			return;
		}
		const ImGuiViewport* vp = ImGui::GetMainViewport();
		const ImVec2 pad = ImGui::GetStyle().DisplayWindowPadding;
		ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + pad.x, vp->WorkPos.y + pad.y),
								ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(std::max(360.f, vp->WorkSize.x - pad.x * 2.f),
										std::max(280.f, vp->WorkSize.y - pad.y * 2.f)),
								 ImGuiCond_FirstUseEver);
		ImGuiPanel::render();
	}

  protected:
	void renderContents() override {
		auto* engine = getEngine();
		auto* ecs = engine ? engine->getECSManager() : nullptr;
		if (!ecs) {
			return;
		}

		ImGui::TextDisabled("seeded rig.story.*  |  identity only, no face or colour");
		ImGui::Spacing();

		const auto heading = ecs->findEntity("heading");
		const auto body = ecs->findEntity("body");
		const auto em = ecs->findEntity("emphasis");
		if (heading != entt::null &&
			ecs->hasComponent<rigkit::ecs::CStoryParagraphStyle>(heading)) {
			const auto& st = ecs->getComponent<rigkit::ecs::CStoryParagraphStyle>(heading);
			ImGui::SeparatorText("CStoryParagraphStyle");
			ImGui::Text("heading  list=%d  keepWithNext=%s", st.listKind,
						st.keepWithNext ? "true" : "false");
		}
		if (body != entt::null && ecs->hasComponent<rigkit::ecs::CStoryParagraphStyle>(body)) {
			const auto& st = ecs->getComponent<rigkit::ecs::CStoryParagraphStyle>(body);
			ImGui::Text("body  list=%d", st.listKind);
		}
		if (em != entt::null && ecs->hasComponent<rigkit::ecs::CStoryCharacterStyle>(em)) {
			ImGui::Text("character  emphasis");
		}

		const auto flow = ecs->findEntity("article");
		if (flow == entt::null || !ecs->hasComponent<rigkit::ecs::CStoryFlow>(flow)) {
			return;
		}
		const auto& story = ecs->getComponent<rigkit::ecs::CStoryFlow>(flow);
		ImGui::Spacing();
		ImGui::SeparatorText("CStoryFlow  article");
		for (entt::entity block : story.blocks) {
			const std::string name = ecs->entityName(block);
			if (ecs->hasComponent<rigkit::ecs::CStoryParagraph>(block)) {
				const auto& para = ecs->getComponent<rigkit::ecs::CStoryParagraph>(block);
				std::string text;
				for (const auto& run : para.runs) {
					text += run.text;
				}
				ImGui::TextWrapped("%s  %s", name.c_str(), text.c_str());
			} else if (ecs->hasComponent<rigkit::ecs::CStoryTable>(block)) {
				const auto& table = ecs->getComponent<rigkit::ecs::CStoryTable>(block);
				ImGui::Text("table  columns=%d  cells=%d", table.columnCount,
							static_cast<int>(table.cells.size()));
			}
		}
	}
};

} // namespace

void StoryApp::setup() {
	spdlog::info("story - seeded rig.story.* PODs");
	m_engine->setClearColor(0.09f, 0.10f, 0.12f, 1.0f);

	auto* packs = m_engine->getPackManager();
	if (!packs) {
		return;
	}
	packs->registerPack<rigkit::rigComponent>();
	packs->registerPack<rigkit::rigProject>();
	packs->registerPack<rigkit::rigStoryComponent>();
	packs->registerPack<rigkit::rigImGui>();
	packs->initAll();
	packs->setupAll();

	auto* ecs = m_engine->getECSManager();
	if (!ecs) {
		return;
	}

	auto heading = ecs->createEntity("heading");
	rigkit::ecs::CStoryParagraphStyle headingStyle;
	headingStyle.name = "Heading";
	headingStyle.keepWithNext = true;
	ecs->addComponent(heading, headingStyle);

	auto body = ecs->createEntity("body");
	rigkit::ecs::CStoryParagraphStyle bodyStyle;
	bodyStyle.name = "Body";
	ecs->addComponent(body, bodyStyle);

	auto emphasis = ecs->createEntity("emphasis");
	rigkit::ecs::CStoryCharacterStyle emStyle;
	emStyle.name = "Emphasis";
	ecs->addComponent(emphasis, emStyle);

	auto lead = ecs->createEntity("lead");
	rigkit::ecs::CStoryParagraph leadPara;
	leadPara.style = heading;
	leadPara.runs.push_back({"A short article", entt::null});
	ecs->addComponent(lead, leadPara);

	auto para = ecs->createEntity("para");
	rigkit::ecs::CStoryParagraph bodyPara;
	bodyPara.style = body;
	bodyPara.runs.push_back({"Story packs hold ", entt::null});
	bodyPara.runs.push_back({"identity", emphasis});
	bodyPara.runs.push_back({", not type size or colour.", entt::null});
	ecs->addComponent(para, bodyPara);

	auto cellA = ecs->createEntity("cell-a");
	rigkit::ecs::CStoryParagraph cellParaA;
	cellParaA.style = body;
	cellParaA.runs.push_back({"Ink", entt::null});
	ecs->addComponent(cellA, cellParaA);

	auto cellB = ecs->createEntity("cell-b");
	rigkit::ecs::CStoryParagraph cellParaB;
	cellParaB.style = body;
	cellParaB.runs.push_back({"Plate", entt::null});
	ecs->addComponent(cellB, cellParaB);

	auto table = ecs->createEntity("table");
	rigkit::ecs::CStoryTable grid;
	grid.columnCount = 2;
	grid.headerRowCount = 1;
	grid.cells.push_back({0, 0, 1, 1, {cellA}});
	grid.cells.push_back({1, 0, 1, 1, {cellB}});
	ecs->addComponent(table, grid);

	auto flow = ecs->createEntity("article");
	rigkit::ecs::CStoryFlow story;
	story.name = "Article";
	story.blocks = {lead, para, table};
	ecs->addComponent(flow, story);

	if (auto* mui = dynamic_cast<rigkit::Mui*>(m_engine->getUiManager())) {
		if (auto* wm = mui->getWindowManager()) {
			wm->createWindow<StoryWindow>();
			wm->showWindow("Story");
		}
	}

	if (const char* cap = std::getenv("RIGKIT_CAPTURE_PREVIEW")) {
		m_capture = (cap[0] != '\0' && cap[0] != '0');
	}
}

void StoryApp::update(float) {
	++m_frames;
	if (!m_capture || !m_engine) {
		return;
	}
	if (m_frames == 40) {
		if (auto* mui = dynamic_cast<rigkit::Mui*>(m_engine->getUiManager())) {
			mui->requestExportPng();
		}
	} else if (m_frames == 45) {
		if (GLFWwindow* win = m_engine->getWindow()) {
			glfwSetWindowShouldClose(win, GLFW_TRUE);
		}
	}
}
