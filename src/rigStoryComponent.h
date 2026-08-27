#pragma once

#include "core/pack/IPack.h"
namespace rigkit {

/**
 * @brief Story data pack - @c rig\.story\.* PODs + codecs on rigProject.
 */
class rigStoryComponent : public IPack {
  public:
	rigStoryComponent();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
