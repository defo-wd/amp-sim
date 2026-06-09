/* ------------------------------------------------------------
author: "defo-wd"
name: "AmpSim"
version: "0.1"
Code generated with Faust 2.70.3 (https://faust.grame.fr)
Compilation options: -lang cpp -ct 1 -cn ampsim -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __ampsim_H__
#define  __ampsim_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS ampsim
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

static float ampsim_faustpower2_f(float value) {
	return value * value;
}
static float ampsim_faustpower3_f(float value) {
	return value * value * value;
}
static float ampsim_faustpower4_f(float value) {
	return value * value * value * value;
}

class ampsim : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst2;
	float fConst4;
	float fConst5;
	float fConst18;
	float fConst22;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst30;
	float fConst32;
	float fConst34;
	float fConst36;
	FAUSTFLOAT fHslider0;
	float fConst37;
	float fConst39;
	float fConst40;
	float fConst42;
	float fConst44;
	float fConst45;
	float fConst48;
	float fConst50;
	float fConst52;
	float fConst55;
	float fConst57;
	float fConst59;
	float fConst62;
	float fConst64;
	float fConst66;
	float fRec7[3];
	FAUSTFLOAT fHslider1;
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[3];
	float fConst71;
	float fRec5[3];
	FAUSTFLOAT fHslider2;
	float fConst72;
	float fRec4[3];
	FAUSTFLOAT fHslider3;
	float fRec3[3];
	float fRec2[3];
	FAUSTFLOAT fHslider4;
	float fConst73;
	float fRec1[5];
	float fConst74;
	float fConst85;
	float fConst88;
	float fConst89;
	float fConst90;
	float fConst92;
	float fRec8[5];
	float fConst93;
	float fConst103;
	float fConst106;
	float fConst107;
	float fConst108;
	float fConst110;
	float fRec9[5];
	float fConst111;
	float fRec0[3];
	FAUSTFLOAT fHslider5;
	
 public:
	ampsim() {}

	void metadata(Meta* m) { 
		m->declare("author", "defo-wd");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/tabulateNd", "Copyright (C) 2023 Bart Brouns <bart@magnetophon.nl>");
		m->declare("basics.lib/version", "1.12.0");
		m->declare("compile_options", "-lang cpp -ct 1 -cn ampsim -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "5150-inspired amp sim — full signal chain (preamp → tonestack → cabinet)");
		m->declare("filename", "ampsim.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "MIT-style STK-4.3 license");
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
		m->declare("filters.lib/tf2sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2sb:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "1.3.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.7.0");
		m->declare("name", "AmpSim");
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
		float fConst1 = std::tan(18849.557f / fConst0);
		fConst2 = 2.0f * (1.0f - 1.0f / ampsim_faustpower2_f(fConst1));
		float fConst3 = 1.0f / fConst1;
		fConst4 = (fConst3 + -1.4142135f) / fConst1 + 1.0f;
		fConst5 = 1.0f / ((fConst3 + 1.4142135f) / fConst1 + 1.0f);
		float fConst6 = std::tan(9424.778f / fConst0);
		float fConst7 = ampsim_faustpower2_f(fConst0);
		float fConst8 = std::sqrt(4.0f * fConst7 * fConst1 * fConst6);
		float fConst9 = ampsim_faustpower2_f(fConst8);
		float fConst10 = 1.0f / fConst0;
		float fConst11 = ampsim_faustpower3_f(fConst10);
		float fConst12 = fConst11 * fConst9;
		float fConst13 = 11.313708f / fConst0;
		float fConst14 = fConst0 * fConst1;
		float fConst15 = 2.0f * fConst14 - 0.5f * (fConst9 / fConst14);
		float fConst16 = fConst15 * (fConst13 + 2.828427f * fConst12);
		float fConst17 = ampsim_faustpower2_f(fConst15);
		fConst18 = ampsim_faustpower2_f(fConst10);
		float fConst19 = ampsim_faustpower4_f(fConst10);
		float fConst20 = fConst19 * ampsim_faustpower4_f(fConst8);
		float fConst21 = fConst20 + fConst18 * (4.0f * fConst17 + 8.0f * fConst9);
		fConst22 = fConst21 + (16.0f - fConst16);
		float fConst23 = 5.656854f * fConst12;
		float fConst24 = 22.627417f / fConst0;
		float fConst25 = 4.0f * fConst20;
		fConst26 = fConst25 + fConst15 * (fConst24 - fConst23) + -64.0f;
		fConst27 = 6.0f * fConst20 + (96.0f - fConst18 * (8.0f * fConst17 + 16.0f * fConst9));
		fConst28 = fConst25 + fConst15 * (fConst23 - fConst24) + -64.0f;
		float fConst29 = fConst16 + fConst21 + 16.0f;
		fConst30 = 1.0f / fConst29;
		float fConst31 = ampsim_faustpower2_f(fConst6);
		fConst32 = 2.0f * (1.0f - 1.0f / fConst31);
		float fConst33 = 1.0f / fConst6;
		fConst34 = (fConst33 + -1.4142135f) / fConst6 + 1.0f;
		float fConst35 = (fConst33 + 1.4142135f) / fConst6 + 1.0f;
		fConst36 = 1.0f / fConst35;
		fConst37 = 2.5132742f / (fConst0 * std::sin(3141.5928f / fConst0));
		float fConst38 = std::tan(1570.7964f / fConst0);
		fConst39 = 1.0f / fConst38;
		fConst40 = 2.0f * (1.0f - 1.0f / ampsim_faustpower2_f(fConst38));
		float fConst41 = std::tan(314.15927f / fConst0);
		fConst42 = 2.0f * (1.0f - 1.0f / ampsim_faustpower2_f(fConst41));
		float fConst43 = 1.0f / fConst41;
		fConst44 = (fConst43 + -1.4142135f) / fConst41 + 1.0f;
		fConst45 = 1.0f / ((fConst43 + 1.4142135f) / fConst41 + 1.0f);
		float fConst46 = std::tan(12566.371f / fConst0);
		float fConst47 = ampsim_faustpower2_f(fConst46);
		fConst48 = 2.0f * (1.0f - 1.0f / fConst47);
		float fConst49 = 1.0f / fConst46;
		fConst50 = (fConst49 + -1.4142135f) / fConst46 + 1.0f;
		float fConst51 = (fConst49 + 1.4142135f) / fConst46 + 1.0f;
		fConst52 = 1.0f / fConst51;
		float fConst53 = std::tan(376.99112f / fConst0);
		float fConst54 = ampsim_faustpower2_f(fConst53);
		fConst55 = 2.0f * (1.0f - 1.0f / fConst54);
		float fConst56 = 1.0f / fConst53;
		fConst57 = (fConst56 + -1.4142135f) / fConst53 + 1.0f;
		float fConst58 = (fConst56 + 1.4142135f) / fConst53 + 1.0f;
		fConst59 = 1.0f / fConst58;
		float fConst60 = std::tan(251.32741f / fConst0);
		float fConst61 = ampsim_faustpower2_f(fConst60);
		fConst62 = 2.0f * (1.0f - 1.0f / fConst61);
		float fConst63 = 1.0f / fConst60;
		fConst64 = (fConst63 + -1.4142135f) / fConst60 + 1.0f;
		float fConst65 = (fConst63 + 1.4142135f) / fConst60 + 1.0f;
		fConst66 = 1.0f / fConst65;
		float fConst67 = fConst61 * fConst65;
		fConst68 = 1.25f / fConst67;
		fConst69 = 1.0f / fConst67;
		fConst70 = 1.6666666f / fConst67;
		fConst71 = 0.7f / (fConst54 * fConst58);
		fConst72 = 1.0f / (fConst47 * fConst51);
		fConst73 = 1.0f / (fConst31 * fConst35);
		fConst74 = 0.3f * (fConst17 / fConst29);
		float fConst75 = std::tan(628.31854f / fConst0);
		float fConst76 = std::sqrt(4.0f * fConst7 * std::tan(188.49556f / fConst0) * fConst75);
		float fConst77 = ampsim_faustpower2_f(fConst76);
		float fConst78 = fConst11 * fConst77;
		float fConst79 = fConst0 * fConst75;
		float fConst80 = 2.0f * fConst79 - 0.5f * (fConst77 / fConst79);
		float fConst81 = fConst80 * (fConst13 + 2.828427f * fConst78);
		float fConst82 = ampsim_faustpower2_f(fConst80);
		float fConst83 = fConst19 * ampsim_faustpower4_f(fConst76);
		float fConst84 = fConst83 + fConst18 * (4.0f * fConst82 + 8.0f * fConst77);
		fConst85 = fConst84 + (16.0f - fConst81);
		float fConst86 = 5.656854f * fConst78;
		float fConst87 = 4.0f * fConst83;
		fConst88 = fConst87 + fConst80 * (fConst24 - fConst86) + -64.0f;
		fConst89 = 6.0f * fConst83 + (96.0f - fConst18 * (8.0f * fConst82 + 16.0f * fConst77));
		fConst90 = fConst87 + fConst80 * (fConst86 - fConst24) + -64.0f;
		float fConst91 = fConst81 + fConst84 + 16.0f;
		fConst92 = 1.0f / fConst91;
		fConst93 = 1.2f * (fConst82 / fConst91);
		float fConst94 = std::sqrt(4.0f * fConst7 * fConst6 * std::tan(2513.2742f / fConst0));
		float fConst95 = ampsim_faustpower2_f(fConst94);
		float fConst96 = fConst11 * fConst95;
		float fConst97 = fConst0 * fConst6;
		float fConst98 = 2.0f * fConst97 - 0.5f * (fConst95 / fConst97);
		float fConst99 = fConst98 * (fConst13 + 2.828427f * fConst96);
		float fConst100 = ampsim_faustpower2_f(fConst98);
		float fConst101 = fConst19 * ampsim_faustpower4_f(fConst94);
		float fConst102 = fConst101 + fConst18 * (4.0f * fConst100 + 8.0f * fConst95);
		fConst103 = fConst102 + (16.0f - fConst99);
		float fConst104 = 5.656854f * fConst96;
		float fConst105 = 4.0f * fConst101;
		fConst106 = fConst105 + fConst98 * (fConst24 - fConst104) + -64.0f;
		fConst107 = 6.0f * fConst101 + (96.0f - fConst18 * (8.0f * fConst100 + 16.0f * fConst95));
		fConst108 = fConst105 + fConst98 * (fConst104 - fConst24) + -64.0f;
		float fConst109 = fConst99 + fConst102 + 16.0f;
		fConst110 = 1.0f / fConst109;
		fConst111 = fConst100 / fConst109;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.85f);
		fHslider2 = FAUSTFLOAT(0.75f);
		fHslider3 = FAUSTFLOAT(0.55f);
		fHslider4 = FAUSTFLOAT(0.65f);
		fHslider5 = FAUSTFLOAT(0.8f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 3; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 5; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 5; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 5; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 3; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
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
	
	virtual ampsim* clone() {
		return new ampsim();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("AmpSim");
		ui_interface->declare(&fHslider3, "style", "knob");
		ui_interface->declare(&fHslider3, "tooltip", "Low shelf 100Hz");
		ui_interface->addHorizontalSlider("bass", &fHslider3, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->declare(&fHslider1, "tooltip", "Preamp gain");
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "style", "knob");
		ui_interface->declare(&fHslider0, "tooltip", "Peaking EQ 500Hz");
		ui_interface->addHorizontalSlider("mid", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "style", "knob");
		ui_interface->declare(&fHslider2, "tooltip", "High shelf 4kHz");
		ui_interface->addHorizontalSlider("presence", &fHslider2, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "style", "knob");
		ui_interface->declare(&fHslider4, "tooltip", "High shelf 3kHz");
		ui_interface->addHorizontalSlider("treble", &fHslider4, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "style", "knob");
		ui_interface->declare(&fHslider5, "tooltip", "Output level");
		ui_interface->addHorizontalSlider("volume", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 2e+01f * (float(fHslider0) + -0.5f) + -3.0f;
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst37 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst37 : fSlow2);
		float fSlow4 = fConst39 * (fConst39 + fSlow3) + 1.0f;
		float fSlow5 = ((iSlow1) ? fSlow2 : fConst37);
		float fSlow6 = fConst39 * (fConst39 - fSlow5) + 1.0f;
		float fSlow7 = fConst39 * (fConst39 - fSlow3) + 1.0f;
		float fSlow8 = float(fHslider1);
		float fSlow9 = 4e+01f * fSlow8 + 1.0f;
		float fSlow10 = fConst68 * fSlow9;
		float fSlow11 = fConst69 * fSlow9;
		float fSlow12 = fConst70 * fSlow9;
		float fSlow13 = fConst71 * (2e+01f * fSlow8 + 1.0f);
		float fSlow14 = fConst72 * (std::pow(1e+01f, 0.3f * float(fHslider2)) + -1.0f);
		float fSlow15 = fConst45 * (std::pow(1e+01f, 1.2f * (float(fHslider3) + -0.5f)) + -1.0f);
		float fSlow16 = fConst39 * (fConst39 + fSlow5) + 1.0f;
		float fSlow17 = fConst73 * (std::pow(1e+01f, 1.2f * (float(fHslider4) + -0.5f)) + -1.0f);
		float fSlow18 = fConst5 * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fConst40 * fRec3[1];
			fRec7[0] = float(input0[i0]) - fConst66 * (fConst64 * fRec7[2] + fConst62 * fRec7[1]);
			float fTemp1 = fRec7[2] + (fRec7[0] - 2.0f * fRec7[1]);
			int iTemp2 = (fSlow11 * fTemp1) > 0.0f;
			fRec6[0] = 0.6f * float(iTemp2) * tanhf(fSlow12 * fTemp1) - (0.8f * float(1 - iTemp2) * tanhf(-(fSlow10 * fTemp1)) + fConst59 * (fConst57 * fRec6[2] + fConst55 * fRec6[1]));
			float fTemp3 = tanhf(fSlow13 * (fRec6[2] + (fRec6[0] - 2.0f * fRec6[1])));
			fRec5[0] = fTemp3 - fConst52 * (fConst50 * fRec5[2] + fConst48 * fRec5[1]);
			float fTemp4 = tanhf(fTemp3 + fSlow14 * (fRec5[2] + (fRec5[0] - 2.0f * fRec5[1])));
			fRec4[0] = fTemp4 - fConst45 * (fConst44 * fRec4[2] + fConst42 * fRec4[1]);
			fRec3[0] = fTemp4 + fSlow15 * (fRec4[2] + fRec4[0] + 2.0f * fRec4[1]) - (fRec3[2] * fSlow7 + fTemp0) / fSlow4;
			float fTemp5 = (fTemp0 + fRec3[0] * fSlow16 + fRec3[2] * fSlow6) / fSlow4;
			fRec2[0] = fTemp5 - fConst36 * (fConst34 * fRec2[2] + fConst32 * fRec2[1]);
			float fTemp6 = fTemp5 + fSlow17 * (fRec2[2] + (fRec2[0] - 2.0f * fRec2[1]));
			fRec1[0] = fTemp6 - fConst30 * (fConst28 * fRec1[1] + fConst27 * fRec1[2] + fConst26 * fRec1[3] + fConst22 * fRec1[4]);
			fRec8[0] = fTemp6 - fConst92 * (fConst90 * fRec8[1] + fConst89 * fRec8[2] + fConst88 * fRec8[3] + fConst85 * fRec8[4]);
			fRec9[0] = fTemp6 - fConst110 * (fConst108 * fRec9[1] + fConst107 * fRec9[2] + fConst106 * fRec9[3] + fConst103 * fRec9[4]);
			fRec0[0] = fConst18 * (fConst111 * (4.0f * fRec9[0] - 8.0f * fRec9[2] + 4.0f * fRec9[4]) + fConst93 * (4.0f * fRec8[0] - 8.0f * fRec8[2] + 4.0f * fRec8[4]) + fConst74 * (4.0f * fRec1[0] - 8.0f * fRec1[2] + 4.0f * fRec1[4])) - fConst5 * (fConst4 * fRec0[2] + fConst2 * fRec0[1]);
			output0[i0] = FAUSTFLOAT(tanhf(fSlow18 * (fRec0[2] + fRec0[0] + 2.0f * fRec0[1])));
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
				fRec1[j0] = fRec1[j0 - 1];
			}
			for (int j1 = 4; j1 > 0; j1 = j1 - 1) {
				fRec8[j1] = fRec8[j1 - 1];
			}
			for (int j2 = 4; j2 > 0; j2 = j2 - 1) {
				fRec9[j2] = fRec9[j2 - 1];
			}
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
