#include "rigStoryComponent.h"

#include "core/pack/PackRegistry.h"
#include "core/RigKitEngine.h"
#include "ecs/MEcs.h"
#include "CStory.h"
#include "rigProject.h"
#include "StorySerializers.h"

#include <memory>
#include <spdlog/spdlog.h>

namespace rigkit {

rigStoryComponent::rigStoryComponent() : IPack("rigStoryComponent") {}

bool rigStoryComponent::init() {
	spdlog::info("[rigStoryComponent] init");
	return true;
}

void rigStoryComponent::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}
	ecs->registerComponent<ecs::CStoryParagraphStyle>("StoryParagraphStyle", true);
	ecs->registerComponent<ecs::CStoryCharacterStyle>("StoryCharacterStyle", true);
	ecs->registerComponent<ecs::CStoryParagraph>("StoryParagraph", true);
	ecs->registerComponent<ecs::CStoryImage>("StoryImage", true);
	ecs->registerComponent<ecs::CStoryTable>("StoryTable", true);
	ecs->registerComponent<ecs::CStoryFlow>("StoryFlow", true);
	ecs->registerComponent<ecs::CStoryBook>("StoryBook", true);

	if (auto* doc = getPack<rigProject>("rigProject")) {
		story::registerSerializers(doc->serializer().registry());
	}
	spdlog::info("[rigStoryComponent] registered story PODs + codecs");
}

} // namespace rigkit

namespace {
struct rigStoryComponentRegistrar {
	rigStoryComponentRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigStoryComponent", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigStoryComponent>());
		});
	}
};
static rigStoryComponentRegistrar rigStoryComponent_auto_reg;
} // namespace
