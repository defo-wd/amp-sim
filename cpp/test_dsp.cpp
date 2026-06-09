#include <cmath>
#include <cstdio>
#include <string>
#include <algorithm>
#include "faust/export.h"
#include "faust/gui/meta.h"
#include "faust/gui/UI.h"
#include "faust/dsp/dsp.h"
#include "generated/ampsim.hpp"

// Minimal UI to wire parameter zones
struct TestUI : public UI {
    FAUSTFLOAT* volume = nullptr;
    FAUSTFLOAT* gain   = nullptr;
    void openTabBox(const char*) override {}
    void openHorizontalBox(const char*) override {}
    void openVerticalBox(const char*) override {}
    void closeBox() override {}
    void addButton(const char*, FAUSTFLOAT*) override {}
    void addCheckButton(const char*, FAUSTFLOAT*) override {}
    void addNumEntry(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addHorizontalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addVerticalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addSoundfile(const char*, const char*, Soundfile**) override {}
    void declare(FAUSTFLOAT*, const char*, const char*) override {}
    void addHorizontalSlider(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override {
        if (std::string(l) == "volume") volume = z;
        if (std::string(l) == "gain")   gain   = z;
    }
    void addVerticalSlider(const char* l, FAUSTFLOAT* z, FAUSTFLOAT def, FAUSTFLOAT mn, FAUSTFLOAT mx, FAUSTFLOAT step) override {
        addHorizontalSlider(l, z, def, mn, mx, step);
    }
};

int main() {
    ampsim dsp;
    TestUI ui;
    dsp.init(44100);
    dsp.buildUserInterface(&ui);

    if (ui.volume) *ui.volume = 0.8f;
    if (ui.gain)   *ui.gain   = 0.85f;

    const int N = 512;
    float input[N], output[N] = {};
    float* in[1]  = {input};
    float* out[1] = {output};

    // 440Hz sine wave
    for (int i = 0; i < N; i++)
        input[i] = 0.5f * std::sin(2.0f * 3.14159f * 440.0f * i / 44100.0f);

    printf("volume ptr: %p\n", (void*)ui.volume);
    printf("gain   ptr: %p\n", (void*)ui.gain);

    for (int block = 0; block < 20; block++) {
        dsp.compute(N, in, out);
        float maxOut = 0.0f;
        for (int i = 0; i < N; i++)
            maxOut = std::max(maxOut, std::fabs(output[i]));
        printf("block %2d  max=%.4f\n", block, maxOut);
        if (maxOut > 1e6f) break;
    }
    return 0;
}
