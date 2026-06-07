/* ------------------------------------------------------------
name: "AmpSim Preamp"
version: "0.1"
Code generated with Faust 2.70.3 (https://faust.grame.fr)
Compilation options: -lang cpp -ct 1 -cn preamp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __preamp_H__
#define  __preamp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS preamp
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

static float preamp_faustpower2_f(float value) {
	return value * value;
}

class preamp : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst3;
	float fConst5;
	float fConst7;
	float fConst10;
	float fConst12;
	float fConst14;
	float fConst17;
	float fConst19;
	float fConst21;
	float fRec2[3];
	FAUSTFLOAT fHslider0;
	float fConst23;
	float fConst24;
	float fConst25;
	float fRec1[3];
	float fConst26;
	float fRec0[3];
	FAUSTFLOAT fHslider1;
	float fConst27;
	
 public:
	preamp() {}

	void metadata(Meta* m) { 
		m->declare("compile_options", "-lang cpp -ct 1 -cn preamp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "5150-inspired preamp — two 12AX7 gain stages with asymmetric waveshaping");
		m->declare("filename", "preamp.dsp");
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
		m->declare("filters.lib/name", "Faust Filters Library");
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
		m->declare("name", "AmpSim Preamp");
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
		float fConst1 = std::tan(12566.371f / fConst0);
		float fConst2 = preamp_faustpower2_f(fConst1);
		fConst3 = 2.0f * (1.0f - 1.0f / fConst2);
		float fConst4 = 1.0f / fConst1;
		fConst5 = (fConst4 + -1.4142135f) / fConst1 + 1.0f;
		float fConst6 = (fConst4 + 1.4142135f) / fConst1 + 1.0f;
		fConst7 = 1.0f / fConst6;
		float fConst8 = std::tan(376.99112f / fConst0);
		float fConst9 = preamp_faustpower2_f(fConst8);
		fConst10 = 2.0f * (1.0f - 1.0f / fConst9);
		float fConst11 = 1.0f / fConst8;
		fConst12 = (fConst11 + -1.4142135f) / fConst8 + 1.0f;
		float fConst13 = (fConst11 + 1.4142135f) / fConst8 + 1.0f;
		fConst14 = 1.0f / fConst13;
		float fConst15 = std::tan(251.32741f / fConst0);
		float fConst16 = preamp_faustpower2_f(fConst15);
		fConst17 = 2.0f * (1.0f - 1.0f / fConst16);
		float fConst18 = 1.0f / fConst15;
		fConst19 = (fConst18 + -1.4142135f) / fConst15 + 1.0f;
		float fConst20 = (fConst18 + 1.4142135f) / fConst15 + 1.0f;
		fConst21 = 1.0f / fConst20;
		float fConst22 = fConst16 * fConst20;
		fConst23 = 1.25f / fConst22;
		fConst24 = 1.0f / fConst22;
		fConst25 = 1.6666666f / fConst22;
		fConst26 = 0.7f / (fConst9 * fConst13);
		fConst27 = 1.0f / (fConst2 * fConst6);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.5f);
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
	
	virtual preamp* clone() {
		return new preamp();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("AmpSim Preamp");
		ui_interface->declare(&fHslider0, "style", "knob");
		ui_interface->declare(&fHslider0, "tooltip", "Preamp gain");
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->declare(&fHslider1, "tooltip", "High shelf at 4kHz post-preamp");
		ui_interface->addHorizontalSlider("presence", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 4e+01f * fSlow0 + 1.0f;
		float fSlow2 = fConst23 * fSlow1;
		float fSlow3 = fConst24 * fSlow1;
		float fSlow4 = fConst25 * fSlow1;
		float fSlow5 = fConst26 * (2e+01f * fSlow0 + 1.0f);
		float fSlow6 = fConst27 * (std::pow(1e+01f, 0.3f * float(fHslider1)) + -1.0f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec2[0] = float(input0[i0]) - fConst21 * (fConst19 * fRec2[2] + fConst17 * fRec2[1]);
			float fTemp0 = fRec2[2] + (fRec2[0] - 2.0f * fRec2[1]);
			int iTemp1 = (fSlow3 * fTemp0) > 0.0f;
			fRec1[0] = 0.6f * float(iTemp1) * tanhf(fSlow4 * fTemp0) - (0.8f * float(1 - iTemp1) * tanhf(-(fSlow2 * fTemp0)) + fConst14 * (fConst12 * fRec1[2] + fConst10 * fRec1[1]));
			float fTemp2 = 2.0f * fRec1[1];
			fRec0[0] = tanhf(fSlow5 * (fRec1[2] + (fRec1[0] - fTemp2))) - fConst7 * (fConst5 * fRec0[2] + fConst3 * fRec0[1]);
			output0[i0] = FAUSTFLOAT(tanhf(tanhf(fSlow5 * (fRec1[0] + fRec1[2] - fTemp2)) + fSlow6 * (fRec0[0] + fRec0[2] - 2.0f * fRec0[1])));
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
