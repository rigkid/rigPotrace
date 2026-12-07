#pragma once

#include "core/U_core.h"

class PotraceHeroApp : public rigkit::IApp {
  public:
	explicit PotraceHeroApp(bool smoke = false);
	void setup() override;
	void update(float) override {}
	void draw() override {}
	bool smokeOk() const { return m_smokeOk; }

  private:
	bool m_smoke = false;
	bool m_smokeOk = false;
};
