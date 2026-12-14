#include "core/RigKitEngine.h"
#include "app.h"

#include <cstring>
#include <memory>

int main(int argc, char* argv[]) {
	bool smoke = false;
	for (int i = 1; i < argc; ++i) {
		if (std::strcmp(argv[i], "--smoke") == 0) {
			smoke = true;
		}
	}
	auto app = std::make_unique<PotraceHeroApp>(smoke);
	PotraceHeroApp* raw = app.get();
	rigkit::RigKitEngine engine(std::move(app), {}, argc, argv, smoke);
	engine.run();
	return (smoke && !raw->smokeOk()) ? 1 : 0;
}
