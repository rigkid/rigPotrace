#include "Potrace.h"

#include <glm/glm.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

#include "PathFlatten.h"
#include "bitmap.h"
#include "potracelib.h"

namespace rigkit {
namespace potrace {
namespace {

bool fgPixel(const ecs::CWorkingRaster& raster, const ecs::PotraceSettings& s, int i) {
	const float b = static_cast<float>(raster.grey[static_cast<size_t>(i)]) / 255.f;
	const float t0 = std::min(s.thresholdMin, s.thresholdMax);
	const float t1 = std::max(s.thresholdMin, s.thresholdMax);
	bool fg = (b >= t0 && b <= t1);
	if (s.invert) {
		fg = !fg;
	}
	return fg;
}

potrace_bitmap_t* makeBitmap(const ecs::CWorkingRaster& raster, const ecs::PotraceSettings& s) {
	potrace_bitmap_t* bm = bm_new(raster.w, raster.h);
	if (!bm) {
		return nullptr;
	}
	// Potrace y increases upward; our grey rows are top-down - flip on write.
	for (int y = 0; y < raster.h; ++y) {
		for (int x = 0; x < raster.w; ++x) {
			const int i = y * raster.w + x;
			const int by = raster.h - 1 - y;
			BM_UPUT(bm, x, by, fgPixel(raster, s, i) ? 1 : 0);
		}
	}
	return bm;
}

glm::vec2 toMm(const ecs::CWorkingRaster& raster, float scale, double px, double py) {
	// Potrace Y grows up and already matches document +Y (image top is high).
	const float fx = static_cast<float>(px);
	const float fy = static_cast<float>(py);
	const float sx = (raster.drawW / static_cast<float>(std::max(1, raster.w))) * scale;
	const float sy = (raster.drawH / static_cast<float>(std::max(1, raster.h))) * scale;
	return {raster.drawX + fx * sx, raster.drawY + fy * sy};
}

void appendPotracePath(const potrace_path_t* p, const ecs::CWorkingRaster& raster,
					   const ecs::PotraceSettings& settings, ecs::CPaths& out) {
	if (!p || p->curve.n <= 0) {
		return;
	}

	const float scale = std::max(0.1f, settings.traceScale);
	const int n = p->curve.n;
	const potrace_dpoint_t(*c)[3] = p->curve.c;
	const int* tag = p->curve.tag;

	ecs::CPath path;
	using Cmd = ecs::CPath::Cmd;

	// Start at the end of the last segment (closed contour).
	const potrace_dpoint_t& start = c[n - 1][2];
	path.commands.push_back({Cmd::MoveTo, toMm(raster, scale, start.x, start.y), {}, {}});

	for (int i = 0; i < n; ++i) {
		if (tag[i] == POTRACE_CURVETO) {
			path.commands.push_back({Cmd::CubicTo, toMm(raster, scale, c[i][2].x, c[i][2].y),
									 toMm(raster, scale, c[i][0].x, c[i][0].y),
									 toMm(raster, scale, c[i][1].x, c[i][1].y)});
		} else {
			// Corner: two line segments through the vertex.
			path.commands.push_back(
				{Cmd::LineTo, toMm(raster, scale, c[i][1].x, c[i][1].y), {}, {}});
			path.commands.push_back(
				{Cmd::LineTo, toMm(raster, scale, c[i][2].x, c[i][2].y), {}, {}});
		}
	}
	path.commands.push_back({Cmd::Close, {}, {}, {}});

	if (!settings.outputPolylines) {
		out.paths.push_back(std::move(path));
		return;
	}

	// Densify for plot stroke bags (same polyline shape as hatch finders).
	const float tol = std::max(0.05f, settings.curveResolution);
	const auto pts = path::flattenPath(path, tol);
	if (pts.size() < 2) {
		return;
	}
	ecs::CPath poly;
	poly.commands.push_back({Cmd::MoveTo, pts.front(), {}, {}});
	for (size_t i = 1; i < pts.size(); ++i) {
		poly.commands.push_back({Cmd::LineTo, pts[i], {}, {}});
	}
	poly.commands.push_back({Cmd::Close, {}, {}, {}});
	out.paths.push_back(std::move(poly));
}

void walkPaths(const potrace_path_t* plist, const ecs::CWorkingRaster& raster,
			   const ecs::PotraceSettings& settings, ecs::CPaths& out) {
	// `next` already lists every path once; childlist/sibling is nesting only.
	for (const potrace_path_t* p = plist; p; p = p->next) {
		if (!settings.traceHoles && p->sign == '-') {
			continue;
		}
		appendPotracePath(p, raster, settings, out);
	}
}

} // namespace

int runPotrace(const ecs::CWorkingRaster& raster, const ecs::PotraceSettings& settings,
			   ecs::CPaths& out) {
	if (raster.empty() || raster.drawW <= 0.f || raster.drawH <= 0.f) {
		return 0;
	}

	potrace_bitmap_t* bm = makeBitmap(raster, settings);
	if (!bm) {
		return 0;
	}

	potrace_param_t* param = potrace_param_default();
	if (!param) {
		bm_free(bm);
		return 0;
	}
	param->turdsize = std::max(0, settings.turdsize);
	param->turnpolicy = POTRACE_TURNPOLICY_MINORITY;
	param->alphamax = static_cast<double>(std::clamp(settings.alphamax, 0.f, 1.34f));
	param->opticurve = settings.opticurve ? 1 : 0;
	param->opttolerance = static_cast<double>(std::max(0.f, settings.opttolerance));

	potrace_state_t* st = potrace_trace(param, bm);
	potrace_param_free(param);
	bm_free(bm);
	if (!st || st->status != POTRACE_STATUS_OK) {
		if (st) {
			potrace_state_free(st);
		}
		return 0;
	}

	const int before = static_cast<int>(out.paths.size());
	walkPaths(st->plist, raster, settings, out);
	potrace_state_free(st);
	return static_cast<int>(out.paths.size()) - before;
}

} // namespace potrace
} // namespace rigkit
