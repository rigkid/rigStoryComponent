#pragma once
#include "core/U_core.h"

class StoryApp : public rigkit::IApp {
  public:
	void setup() override;
	void update(float dt) override;
	void draw() override {}

  private:
	int m_frames = 0;
	bool m_capture = false;
};
