#include "rigPotrace.h"

#include "core/RigKitEngine.h"
#include "core/pack/PackRegistry.h"
#include "PlotPipelineRegistry.h"
#include "Potrace.h"

#include <spdlog/spdlog.h>

namespace rigkit {

rigPotrace::rigPotrace() : IPack("rigPotrace") {}

bool rigPotrace::init() {
	spdlog::info("[rigPotrace] init");
	return true;
}

void rigPotrace::setup() {
	if (m_engine) {
		if (auto* ecs = m_engine->getECSManager()) {
			plot::pipelineRegistry(*ecs).registerFinder(
				ecs::PlotFinderType::Potrace,
				[](const ecs::CWorkingRaster& raster, const ecs::CFinderSettings& settings,
				   ecs::CPaths& out, const ecs::CStamp*) {
					return potrace::runPotrace(raster, settings.potrace, out);
				});
		}
	}
	spdlog::info("[rigPotrace] setup (registered Potrace on PlotPipelineRegistry)");
}

} // namespace rigkit

namespace {
struct rigPotraceRegistrar {
	rigPotraceRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigPotrace", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigPotrace>());
		});
	}
};
static rigPotraceRegistrar rigPotrace_auto_reg;
} // namespace
