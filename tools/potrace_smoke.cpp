#include "CWorkingRaster.h"
#include "Potrace.h"

#include <cstdio>

int main() {
	rigkit::ecs::CWorkingRaster r;
	r.w = 64;
	r.h = 64;
	r.drawX = 0.f;
	r.drawY = 0.f;
	r.drawW = 64.f;
	r.drawH = 64.f;
	r.grey.assign(64 * 64, 255);
	const float cx = 32.f, cy = 32.f, rad = 18.f;
	for (int y = 0; y < 64; ++y) {
		for (int x = 0; x < 64; ++x) {
			const float dx = x + 0.5f - cx;
			const float dy = y + 0.5f - cy;
			if (dx * dx + dy * dy <= rad * rad) {
				r.grey[static_cast<size_t>(y * 64 + x)] = 0;
			}
		}
	}
	rigkit::ecs::PotraceSettings s;
	rigkit::ecs::CPaths out;
	const int n = rigkit::potrace::runPotrace(r, s, out);
	std::printf("potrace_smoke paths=%d cmds0=%zu\n", n,
				out.paths.empty() ? size_t{0} : out.paths[0].commands.size());
	return n > 0 ? 0 : 1;
}
