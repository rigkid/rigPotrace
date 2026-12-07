#pragma once

#include "CFinderSettings.h"
#include "CPaths.h"
#include "CWorkingRaster.h"

namespace rigkit {
namespace potrace {

/**
 * @brief Trace a greyscale working raster with the Potrace library to `CPaths`.
 * @details Thresholds pixels, calls GPL Potrace (`third_party/potrace`), and
 * maps Bezier / corner segments into `CPath` commands (optionally densified
 * via `curveResolution`). Honors turdsize, alphamax, opticurve, opttolerance,
 * invert, holes, and scale.
 * @return Number of stroke paths added.
 */
int runPotrace(const ecs::CWorkingRaster& raster, const ecs::PotraceSettings& settings,
			   ecs::CPaths& out);

} // namespace potrace
} // namespace rigkit
