#pragma once

#include "core/pack/IPack.h"

namespace rigkit {

/**
 * @brief Potrace bitmap-to-vector leaf pack (GPL-2.0-or-later).
 * @details Registers `ecs::PlotFinderType::Potrace` on `plot::PlotPipelineRegistry`
 * in `setup()` so `rigPlotter` and `rigPlotterUi` expose Potrace only when this
 * leaf is linked and registered.
 */
class rigPotrace : public IPack {
  public:
	rigPotrace();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
