/* ------------------------------------------------------------
name: "AmpSim Tonestack"
version: "0.1"
Code generated with Faust 2.70.3 (https://faust.grame.fr)
Compilation options: -lang cpp -ct 1 -cn tonestack -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __tonestack_H__
#define  __tonestack_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS tonestack
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static float tonestack_faustpower2_f(float value) {
	return value * value;
}

class tonestack : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst3;
	float fConst5;
	float fConst7;
	FAUSTFLOAT fHslider0;
	float fConst8;
	float fConst10;
	float fConst11;
	float fConst13;
	float fConst15;
	float fConst16;
	float fRec2[3];
	FAUSTFLOAT fHslider1;
	float fRec1[3];
	float fRec0[3];
	FAUSTFLOAT fHslider2;
	float fConst17;
	
 public:
	tonestack() {}

	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/tabulateNd", "Copyright (C) 2023 Bart Brouns <bart@magnetophon.nl>");
		m->declare("basics.lib/version", "1.12.0");
		m->declare("compile_options", "-lang cpp -ct 1 -cn tonestack -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "5150 tonestack — Bass/Mid/Treble based on EVH 5150 circuit constants");
		m->declare("filename", "tonestack.dsp");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "1.3.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.7.0");
		m->declare("name", "AmpSim Tonestack");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("version", "0.1");
	}

	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, float(fSampleRate)));
		float fConst1 = std::tan(9424.778f / fConst0);
		float fConst2 = tonestack_faustpower2_f(fConst1);
		fConst3 = 2.0f * (1.0f - 1.0f / fConst2);
		float fConst4 = 1.0f / fConst1;
		fConst5 = (fConst4 + -1.4142135f) / fConst1 + 1.0f;
		float fConst6 = (fConst4 + 1.4142135f) / fConst1 + 1.0f;
		fConst7 = 1.0f / fConst6;
		fConst8 = 2.5132742f / (fConst0 * std::sin(3141.5928f / fConst0));
		float fConst9 = std::tan(1570.7964f / fConst0);
		fConst10 = 1.0f / fConst9;
		fConst11 = 2.0f * (1.0f - 1.0f / tonestack_faustpower2_f(fConst9));
		float fConst12 = std::tan(314.15927f / fConst0);
		fConst13 = 2.0f * (1.0f - 1.0f / tonestack_faustpower2_f(fConst12));
		float fConst14 = 1.0f / fConst12;
		fConst15 = (fConst14 + -1.4142135f) / fConst12 + 1.0f;
		fConst16 = 1.0f / ((fConst14 + 1.4142135f) / fConst12 + 1.0f);
		fConst17 = 1.0f / (fConst2 * fConst6);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.5f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual tonestack* clone() {
		return new tonestack();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("AmpSim Tonestack");
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->declare(&fHslider1, "tooltip", "Low shelf at 100Hz, ±12dB");
		ui_interface->addHorizontalSlider("bass", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "style", "knob");
		ui_interface->declare(&fHslider0, "tooltip", "Peaking EQ at 500Hz (5150: scooped at noon)");
		ui_interface->addHorizontalSlider("mid", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "style", "knob");
		ui_interface->declare(&fHslider2, "tooltip", "High shelf at 3kHz, ±12dB");
		ui_interface->addHorizontalSlider("treble", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 2e+01f * (float(fHslider0) + -0.5f) + -3.0f;
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst8 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst8 : fSlow2);
		float fSlow4 = fConst10 * (fConst10 + fSlow3) + 1.0f;
		float fSlow5 = ((iSlow1) ? fSlow2 : fConst8);
		float fSlow6 = fConst10 * (fConst10 - fSlow5) + 1.0f;
		float fSlow7 = fConst10 * (fConst10 - fSlow3) + 1.0f;
		float fSlow8 = fConst16 * (std::pow(1e+01f, 1.2f * (float(fHslider1) + -0.5f)) + -1.0f);
		float fSlow9 = fConst10 * (fConst10 + fSlow5) + 1.0f;
		float fSlow10 = fConst17 * (std::pow(1e+01f, 1.2f * (float(fHslider2) + -0.5f)) + -1.0f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fConst11 * fRec1[1];
			float fTemp1 = float(input0[i0]);
			fRec2[0] = fTemp1 - fConst16 * (fConst15 * fRec2[2] + fConst13 * fRec2[1]);
			fRec1[0] = fTemp1 + fSlow8 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]) - (fRec1[2] * fSlow7 + fTemp0) / fSlow4;
			float fTemp2 = (fTemp0 + fRec1[0] * fSlow9 + fRec1[2] * fSlow6) / fSlow4;
			fRec0[0] = fTemp2 - fConst7 * (fConst5 * fRec0[2] + fConst3 * fRec0[1]);
			output0[i0] = FAUSTFLOAT(fTemp2 + fSlow10 * (fRec0[0] + fRec0[2] - 2.0f * fRec0[1]));
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
