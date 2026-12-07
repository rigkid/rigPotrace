#include "app.h"

#include "rendering/U_gladGlfw.h"
#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "packs/rigComponent/src/PathFlatten.h"
#include "packs/rigComponent/src/rig.h"
#include "packs/rigComponent/src/rigComponent.h"
#include "packs/rigPlotComponent/src/CFinderSettings.h"
#include "packs/rigPlotComponent/src/CPaths.h"
#include "packs/rigPlotComponent/src/CWorkingRaster.h"
#include "packs/rigPlotComponent/src/PlotPipelineRegistry.h"
#include "packs/rigPlotComponent/src/rigPlotComponent.h"
#include "packs/rigPotrace/src/rigPotrace.h"
#include "packs/rigSystems/src/rigSystems.h"

#include <spdlog/spdlog.h>

namespace {
void presentBag(rigkit::MEcs& ecs, const rigkit::ecs::CPaths& bag, const char* name,
				float scale = 2.5f, float ox = 40.f, float oy = 40.f, float r = 0.25f,
				float g = 0.75f, float b = 0.95f) {
	std::vector<glm::vec3> positions;
	std::vector<uint32_t> indices;
	for (const auto& path : bag.paths) {
		const auto poly = rigkit::path::flattenPath(path, 0.5f);
		if (poly.size() < 2) {
			continue;
		}
		const uint32_t base = static_cast<uint32_t>(positions.size());
		for (size_t i = 0; i < poly.size(); ++i) {
			positions.emplace_back(poly[i].x * scale + ox, poly[i].y * scale + oy, 0.f);
			if (i + 1 < poly.size()) {
				indices.push_back(base + static_cast<uint32_t>(i));
				indices.push_back(base + static_cast<uint32_t>(i + 1));
			}
		}
	}
	if (positions.size() < 2) {
		return;
	}
	if (auto e = ecs.findEntity(name); e != entt::null) {
		ecs.destroyEntity(e);
	}
	rig::makeMesh(ecs, std::move(positions), std::move(indices), rigkit::ecs::CMesh::Mode::Lines,
				  rig::fill(r, g, b), name);
}
} // namespace

PotraceHeroApp::PotraceHeroApp(bool smoke) : m_smoke(smoke) {
	window().width = 800;
	window().height = 600;
	window().title = "rigPotrace - example-potrace";
}

void PotraceHeroApp::setup() {
	spdlog::info("example-potrace - Potrace circle (GPL-2.0-or-later)");
	m_engine->setClearColor(0.10f, 0.12f, 0.12f, 1.f);
	auto* packs = m_engine->getPackManager();
	if (!packs) {
		return;
	}
	packs->registerPack(std::make_shared<rigkit::rigComponent>());
	packs->registerPack(std::make_shared<rigkit::rigSystems>());
	packs->registerPack(std::make_shared<rigkit::rigPlotComponent>());
	packs->registerPack(std::make_shared<rigkit::rigPotrace>());
	packs->initAll();
	packs->setupAll();
	auto* ecs = m_engine->getECSManager();
	if (!ecs) {
		return;
	}
	rigkit::ecs::CWorkingRaster raster;
	raster.w = 64;
	raster.h = 64;
	raster.drawX = 0.f;
	raster.drawY = 0.f;
	raster.drawW = 64.f;
	raster.drawH = 64.f;
	raster.grey.assign(64 * 64, 255);
	const float cx = 32.f, cy = 32.f, rad = 18.f;
	for (int y = 0; y < 64; ++y) {
		for (int x = 0; x < 64; ++x) {
			const float dx = x + 0.5f - cx;
			const float dy = y + 0.5f - cy;
			if (dx * dx + dy * dy <= rad * rad) {
				raster.grey[static_cast<size_t>(y * 64 + x)] = 0;
			}
		}
	}
	rigkit::ecs::CFinderSettings settings;
	settings.plotFinderType = rigkit::ecs::PlotFinderType::Potrace;
	rigkit::ecs::CPaths out;
	const auto& pipeReg = rigkit::plot::pipelineRegistry(*ecs);
	const int n = pipeReg.runFinder(raster, settings, out);
	spdlog::info("example-potrace - paths={} registered={}", n,
				 pipeReg.hasFinder(rigkit::ecs::PlotFinderType::Potrace));
	m_smokeOk = (n > 0);
	if (m_smoke) {
		if (GLFWwindow* win = m_engine->getWindow()) {
			glfwSetWindowShouldClose(win, GLFW_TRUE);
		}
		return;
	}
	presentBag(*ecs, out, "potrace-preview", 8.f, 120.f, 80.f, 0.9f, 0.85f, 0.3f);
}
