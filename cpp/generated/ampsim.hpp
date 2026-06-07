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
	float fConst6;
	float fConst7;
	float fConst20;
	float fConst24;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst32;
	float fConst35;
	float fConst38;
	float fConst39;
	float fConst41;
	float fConst43;
	float fConst45;
	float fConst47;
	FAUSTFLOAT fHslider0;
	float fConst48;
	float fConst50;
	float fConst51;
	float fConst53;
	float fConst55;
	float fConst56;
	float fConst59;
	float fConst61;
	float fConst63;
	float fConst66;
	float fConst68;
	float fConst70;
	float fConst73;
	float fConst75;
	float fConst77;
	float fRec9[3];
	FAUSTFLOAT fHslider1;
	float fConst79;
	float fConst80;
	float fConst81;
	float fRec8[3];
	float fConst82;
	float fRec7[3];
	FAUSTFLOAT fHslider2;
	float fConst83;
	float fRec6[3];
	FAUSTFLOAT fHslider3;
	float fRec5[3];
	float fRec4[3];
	FAUSTFLOAT fHslider4;
	float fConst84;
	float fRec3[5];
	float fConst85;
	float fRec2[5];
	float fConst86;
	float fConst97;
	float fConst100;
	float fConst101;
	float fConst102;
	float fConst104;
	float fConst106;
	float fConst108;
	float fConst109;
	float fConst111;
	float fRec11[5];
	float fConst112;
	float fRec10[5];
	float fConst113;
	float fConst123;
	float fConst126;
	float fConst127;
	float fConst128;
	float fConst130;
	float fConst132;
	float fConst134;
	float fConst135;
	float fConst137;
	float fRec13[5];
	float fConst138;
	float fRec12[5];
	float fConst139;
	float fRec1[3];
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
		fConst4 = (fConst3 + -0.76536685f) / fConst1 + 1.0f;
		fConst5 = 1.0f / ((fConst3 + 0.76536685f) / fConst1 + 1.0f);
		fConst6 = (fConst3 + -1.847759f) / fConst1 + 1.0f;
		fConst7 = 1.0f / ((fConst3 + 1.847759f) / fConst1 + 1.0f);
		float fConst8 = std::tan(9424.778f / fConst0);
		float fConst9 = ampsim_faustpower2_f(fConst0);
		float fConst10 = std::sqrt(4.0f * fConst9 * fConst1 * fConst8);
		float fConst11 = ampsim_faustpower2_f(fConst10);
		float fConst12 = 1.0f / fConst0;
		float fConst13 = ampsim_faustpower3_f(fConst12);
		float fConst14 = fConst13 * fConst11;
		float fConst15 = 6.122935f / fConst0;
		float fConst16 = fConst0 * fConst1;
		float fConst17 = 2.0f * fConst16 - 0.5f * (fConst11 / fConst16);
		float fConst18 = fConst17 * (fConst15 + 1.5307337f * fConst14);
		float fConst19 = ampsim_faustpower2_f(fConst17);
		fConst20 = ampsim_faustpower2_f(fConst12);
		float fConst21 = ampsim_faustpower4_f(fConst12);
		float fConst22 = fConst21 * ampsim_faustpower4_f(fConst10);
		float fConst23 = fConst22 + fConst20 * (4.0f * fConst19 + 8.0f * fConst11);
		fConst24 = fConst23 + (16.0f - fConst18);
		float fConst25 = 3.0614674f * fConst14;
		float fConst26 = 12.24587f / fConst0;
		float fConst27 = 4.0f * fConst22;
		fConst28 = fConst27 + fConst17 * (fConst26 - fConst25) + -64.0f;
		fConst29 = 6.0f * fConst22 + (96.0f - fConst20 * (8.0f * fConst19 + 16.0f * fConst11));
		fConst30 = fConst27 + fConst17 * (fConst25 - fConst26) + -64.0f;
		float fConst31 = fConst23 + fConst18 + 16.0f;
		fConst32 = 1.0f / fConst31;
		float fConst33 = 14.782072f / fConst0;
		float fConst34 = fConst17 * (fConst33 + 3.695518f * fConst14);
		fConst35 = fConst23 + (16.0f - fConst34);
		float fConst36 = 7.391036f * fConst14;
		float fConst37 = 29.564144f / fConst0;
		fConst38 = fConst27 + fConst17 * (fConst37 - fConst36) + -64.0f;
		fConst39 = fConst27 + fConst17 * (fConst36 - fConst37) + -64.0f;
		float fConst40 = fConst34 + fConst23 + 16.0f;
		fConst41 = 1.0f / fConst40;
		float fConst42 = ampsim_faustpower2_f(fConst8);
		fConst43 = 2.0f * (1.0f - 1.0f / fConst42);
		float fConst44 = 1.0f / fConst8;
		fConst45 = (fConst44 + -1.4142135f) / fConst8 + 1.0f;
		float fConst46 = (fConst44 + 1.4142135f) / fConst8 + 1.0f;
		fConst47 = 1.0f / fConst46;
		fConst48 = 2.5132742f / (fConst0 * std::sin(3141.5928f / fConst0));
		float fConst49 = std::tan(1570.7964f / fConst0);
		fConst50 = 1.0f / fConst49;
		fConst51 = 2.0f * (1.0f - 1.0f / ampsim_faustpower2_f(fConst49));
		float fConst52 = std::tan(314.15927f / fConst0);
		fConst53 = 2.0f * (1.0f - 1.0f / ampsim_faustpower2_f(fConst52));
		float fConst54 = 1.0f / fConst52;
		fConst55 = (fConst54 + -1.4142135f) / fConst52 + 1.0f;
		fConst56 = 1.0f / ((fConst54 + 1.4142135f) / fConst52 + 1.0f);
		float fConst57 = std::tan(12566.371f / fConst0);
		float fConst58 = ampsim_faustpower2_f(fConst57);
		fConst59 = 2.0f * (1.0f - 1.0f / fConst58);
		float fConst60 = 1.0f / fConst57;
		fConst61 = (fConst60 + -1.4142135f) / fConst57 + 1.0f;
		float fConst62 = (fConst60 + 1.4142135f) / fConst57 + 1.0f;
		fConst63 = 1.0f / fConst62;
		float fConst64 = std::tan(376.99112f / fConst0);
		float fConst65 = ampsim_faustpower2_f(fConst64);
		fConst66 = 2.0f * (1.0f - 1.0f / fConst65);
		float fConst67 = 1.0f / fConst64;
		fConst68 = (fConst67 + -1.4142135f) / fConst64 + 1.0f;
		float fConst69 = (fConst67 + 1.4142135f) / fConst64 + 1.0f;
		fConst70 = 1.0f / fConst69;
		float fConst71 = std::tan(251.32741f / fConst0);
		float fConst72 = ampsim_faustpower2_f(fConst71);
		fConst73 = 2.0f * (1.0f - 1.0f / fConst72);
		float fConst74 = 1.0f / fConst71;
		fConst75 = (fConst74 + -1.4142135f) / fConst71 + 1.0f;
		float fConst76 = (fConst74 + 1.4142135f) / fConst71 + 1.0f;
		fConst77 = 1.0f / fConst76;
		float fConst78 = fConst72 * fConst76;
		fConst79 = 1.25f / fConst78;
		fConst80 = 1.0f / fConst78;
		fConst81 = 1.6666666f / fConst78;
		fConst82 = 0.7f / (fConst65 * fConst69);
		fConst83 = 1.0f / (fConst58 * fConst62);
		fConst84 = 1.0f / (fConst42 * fConst46);
		fConst85 = fConst20 * fConst19 / fConst40;
		fConst86 = 0.3f * (fConst19 / fConst31);
		float fConst87 = std::tan(628.31854f / fConst0);
		float fConst88 = std::sqrt(4.0f * fConst9 * std::tan(188.49556f / fConst0) * fConst87);
		float fConst89 = ampsim_faustpower2_f(fConst88);
		float fConst90 = fConst13 * fConst89;
		float fConst91 = fConst0 * fConst87;
		float fConst92 = 2.0f * fConst91 - 0.5f * (fConst89 / fConst91);
		float fConst93 = fConst92 * (fConst15 + 1.5307337f * fConst90);
		float fConst94 = ampsim_faustpower2_f(fConst92);
		float fConst95 = fConst21 * ampsim_faustpower4_f(fConst88);
		float fConst96 = fConst95 + fConst20 * (4.0f * fConst94 + 8.0f * fConst89);
		fConst97 = fConst96 + (16.0f - fConst93);
		float fConst98 = 3.0614674f * fConst90;
		float fConst99 = 4.0f * fConst95;
		fConst100 = fConst99 + fConst92 * (fConst26 - fConst98) + -64.0f;
		fConst101 = 6.0f * fConst95 + (96.0f - fConst20 * (8.0f * fConst94 + 16.0f * fConst89));
		fConst102 = fConst99 + fConst92 * (fConst98 - fConst26) + -64.0f;
		float fConst103 = fConst96 + fConst93 + 16.0f;
		fConst104 = 1.0f / fConst103;
		float fConst105 = fConst92 * (fConst33 + 3.695518f * fConst90);
		fConst106 = fConst96 + (16.0f - fConst105);
		float fConst107 = 7.391036f * fConst90;
		fConst108 = fConst99 + fConst92 * (fConst37 - fConst107) + -64.0f;
		fConst109 = fConst99 + fConst92 * (fConst107 - fConst37) + -64.0f;
		float fConst110 = fConst105 + fConst96 + 16.0f;
		fConst111 = 1.0f / fConst110;
		fConst112 = fConst20 * fConst94 / fConst110;
		fConst113 = 1.2f * (fConst94 / fConst103);
		float fConst114 = std::sqrt(4.0f * fConst9 * fConst8 * std::tan(2513.2742f / fConst0));
		float fConst115 = ampsim_faustpower2_f(fConst114);
		float fConst116 = fConst13 * fConst115;
		float fConst117 = fConst0 * fConst8;
		float fConst118 = 2.0f * fConst117 - 0.5f * (fConst115 / fConst117);
		float fConst119 = fConst118 * (fConst15 + 1.5307337f * fConst116);
		float fConst120 = ampsim_faustpower2_f(fConst118);
		float fConst121 = fConst21 * ampsim_faustpower4_f(fConst114);
		float fConst122 = fConst121 + fConst20 * (4.0f * fConst120 + 8.0f * fConst115);
		fConst123 = fConst122 + (16.0f - fConst119);
		float fConst124 = 3.0614674f * fConst116;
		float fConst125 = 4.0f * fConst121;
		fConst126 = fConst125 + fConst118 * (fConst26 - fConst124) + -64.0f;
		fConst127 = 6.0f * fConst121 + (96.0f - fConst20 * (8.0f * fConst120 + 16.0f * fConst115));
		fConst128 = fConst125 + fConst118 * (fConst124 - fConst26) + -64.0f;
		float fConst129 = fConst122 + fConst119 + 16.0f;
		fConst130 = 1.0f / fConst129;
		float fConst131 = fConst118 * (fConst33 + 3.695518f * fConst116);
		fConst132 = fConst122 + (16.0f - fConst131);
		float fConst133 = 7.391036f * fConst116;
		fConst134 = fConst125 + fConst118 * (fConst37 - fConst133) + -64.0f;
		fConst135 = fConst125 + fConst118 * (fConst133 - fConst37) + -64.0f;
		float fConst136 = fConst131 + fConst122 + 16.0f;
		fConst137 = 1.0f / fConst136;
		fConst138 = fConst20 * fConst120 / fConst136;
		fConst139 = fConst120 / fConst129;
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
			fRec9[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec7[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 3; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 5; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 5; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 5; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 5; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 5; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 5; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = l12 + 1) {
			fRec1[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fRec0[l13] = 0.0f;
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
		float fSlow2 = fConst48 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst48 : fSlow2);
		float fSlow4 = fConst50 * (fConst50 + fSlow3) + 1.0f;
		float fSlow5 = ((iSlow1) ? fSlow2 : fConst48);
		float fSlow6 = fConst50 * (fConst50 - fSlow5) + 1.0f;
		float fSlow7 = fConst50 * (fConst50 - fSlow3) + 1.0f;
		float fSlow8 = float(fHslider1);
		float fSlow9 = 4e+01f * fSlow8 + 1.0f;
		float fSlow10 = fConst79 * fSlow9;
		float fSlow11 = fConst80 * fSlow9;
		float fSlow12 = fConst81 * fSlow9;
		float fSlow13 = fConst82 * (2e+01f * fSlow8 + 1.0f);
		float fSlow14 = fConst83 * (std::pow(1e+01f, 0.3f * float(fHslider2)) + -1.0f);
		float fSlow15 = fConst56 * (std::pow(1e+01f, 1.2f * (float(fHslider3) + -0.5f)) + -1.0f);
		float fSlow16 = fConst50 * (fConst50 + fSlow5) + 1.0f;
		float fSlow17 = fConst84 * (std::pow(1e+01f, 1.2f * (float(fHslider4) + -0.5f)) + -1.0f);
		float fSlow18 = fConst5 * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fConst51 * fRec5[1];
			fRec9[0] = float(input0[i0]) - fConst77 * (fConst75 * fRec9[2] + fConst73 * fRec9[1]);
			float fTemp1 = fRec9[2] + (fRec9[0] - 2.0f * fRec9[1]);
			int iTemp2 = (fSlow11 * fTemp1) > 0.0f;
			fRec8[0] = 0.6f * float(iTemp2) * tanhf(fSlow12 * fTemp1) - (0.8f * float(1 - iTemp2) * tanhf(-(fSlow10 * fTemp1)) + fConst70 * (fConst68 * fRec8[2] + fConst66 * fRec8[1]));
			float fTemp3 = tanhf(fSlow13 * (fRec8[2] + (fRec8[0] - 2.0f * fRec8[1])));
			fRec7[0] = fTemp3 - fConst63 * (fConst61 * fRec7[2] + fConst59 * fRec7[1]);
			float fTemp4 = tanhf(fTemp3 + fSlow14 * (fRec7[2] + (fRec7[0] - 2.0f * fRec7[1])));
			fRec6[0] = fTemp4 - fConst56 * (fConst55 * fRec6[2] + fConst53 * fRec6[1]);
			fRec5[0] = fTemp4 + fSlow15 * (fRec6[2] + fRec6[0] + 2.0f * fRec6[1]) - (fRec5[2] * fSlow7 + fTemp0) / fSlow4;
			float fTemp5 = (fTemp0 + fRec5[0] * fSlow16 + fRec5[2] * fSlow6) / fSlow4;
			fRec4[0] = fTemp5 - fConst47 * (fConst45 * fRec4[2] + fConst43 * fRec4[1]);
			float fTemp6 = fTemp5 + fSlow17 * (fRec4[2] + (fRec4[0] - 2.0f * fRec4[1]));
			fRec3[0] = fTemp6 - fConst41 * (fConst39 * fRec3[1] + fConst29 * fRec3[2] + fConst38 * fRec3[3] + fConst35 * fRec3[4]);
			fRec2[0] = fConst85 * (4.0f * fRec3[0] - 8.0f * fRec3[2] + 4.0f * fRec3[4]) - fConst32 * (fConst30 * fRec2[1] + fConst29 * fRec2[2] + fConst28 * fRec2[3] + fConst24 * fRec2[4]);
			fRec11[0] = fTemp6 - fConst111 * (fConst109 * fRec11[1] + fConst101 * fRec11[2] + fConst108 * fRec11[3] + fConst106 * fRec11[4]);
			fRec10[0] = fConst112 * (4.0f * fRec11[0] - 8.0f * fRec11[2] + 4.0f * fRec11[4]) - fConst104 * (fConst102 * fRec10[1] + fConst101 * fRec10[2] + fConst100 * fRec10[3] + fConst97 * fRec10[4]);
			fRec13[0] = fTemp6 - fConst137 * (fConst135 * fRec13[1] + fConst127 * fRec13[2] + fConst134 * fRec13[3] + fConst132 * fRec13[4]);
			fRec12[0] = fConst138 * (4.0f * fRec13[0] - 8.0f * fRec13[2] + 4.0f * fRec13[4]) - fConst130 * (fConst128 * fRec12[1] + fConst127 * fRec12[2] + fConst126 * fRec12[3] + fConst123 * fRec12[4]);
			fRec1[0] = fConst20 * (fConst139 * (4.0f * fRec12[0] - 8.0f * fRec12[2] + 4.0f * fRec12[4]) + fConst113 * (4.0f * fRec10[0] - 8.0f * fRec10[2] + 4.0f * fRec10[4]) + fConst86 * (4.0f * fRec2[0] - 8.0f * fRec2[2] + 4.0f * fRec2[4])) - fConst7 * (fConst6 * fRec1[2] + fConst2 * fRec1[1]);
			fRec0[0] = fConst7 * (fRec1[2] + fRec1[0] + 2.0f * fRec1[1]) - fConst5 * (fConst4 * fRec0[2] + fConst2 * fRec0[1]);
			output0[i0] = FAUSTFLOAT(fSlow18 * (fRec0[2] + fRec0[0] + 2.0f * fRec0[1]));
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
				fRec3[j0] = fRec3[j0 - 1];
			}
			for (int j1 = 4; j1 > 0; j1 = j1 - 1) {
				fRec2[j1] = fRec2[j1 - 1];
			}
			for (int j2 = 4; j2 > 0; j2 = j2 - 1) {
				fRec11[j2] = fRec11[j2 - 1];
			}
			for (int j3 = 4; j3 > 0; j3 = j3 - 1) {
				fRec10[j3] = fRec10[j3 - 1];
			}
			for (int j4 = 4; j4 > 0; j4 = j4 - 1) {
				fRec13[j4] = fRec13[j4 - 1];
			}
			for (int j5 = 4; j5 > 0; j5 = j5 - 1) {
				fRec12[j5] = fRec12[j5 - 1];
			}
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
