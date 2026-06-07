/* ------------------------------------------------------------
name: "AmpSim Cabinet"
version: "0.1"
Code generated with Faust 2.70.3 (https://faust.grame.fr)
Compilation options: -lang cpp -ct 1 -cn cabinet -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __cabinet_H__
#define  __cabinet_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS cabinet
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

static float cabinet_faustpower2_f(float value) {
	return value * value;
}
static float cabinet_faustpower3_f(float value) {
	return value * value * value;
}
static float cabinet_faustpower4_f(float value) {
	return value * value * value * value;
}

class cabinet : public dsp {
	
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
	float fRec3[5];
	float fConst42;
	float fRec2[5];
	float fConst43;
	float fConst54;
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst61;
	float fConst63;
	float fConst65;
	float fConst66;
	float fConst68;
	float fRec5[5];
	float fConst69;
	float fRec4[5];
	float fConst70;
	float fConst80;
	float fConst83;
	float fConst84;
	float fConst85;
	float fConst87;
	float fConst89;
	float fConst91;
	float fConst92;
	float fConst94;
	float fRec7[5];
	float fConst95;
	float fRec6[5];
	float fConst96;
	float fRec1[3];
	float fRec0[3];
	
 public:
	cabinet() {}

	void metadata(Meta* m) { 
		m->declare("compile_options", "-lang cpp -ct 1 -cn cabinet -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Synthetic 4x12 cabinet — Celestion Vintage 30 approximation via resonant filters");
		m->declare("filename", "cabinet.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/name", "Faust Filters Library");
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
		m->declare("name", "AmpSim Cabinet");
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
		fConst2 = 2.0f * (1.0f - 1.0f / cabinet_faustpower2_f(fConst1));
		float fConst3 = 1.0f / fConst1;
		fConst4 = (fConst3 + -0.76536685f) / fConst1 + 1.0f;
		fConst5 = 1.0f / ((fConst3 + 0.76536685f) / fConst1 + 1.0f);
		fConst6 = (fConst3 + -1.847759f) / fConst1 + 1.0f;
		fConst7 = 1.0f / ((fConst3 + 1.847759f) / fConst1 + 1.0f);
		float fConst8 = std::tan(9424.778f / fConst0);
		float fConst9 = cabinet_faustpower2_f(fConst0);
		float fConst10 = std::sqrt(4.0f * fConst9 * fConst1 * fConst8);
		float fConst11 = cabinet_faustpower2_f(fConst10);
		float fConst12 = 1.0f / fConst0;
		float fConst13 = cabinet_faustpower3_f(fConst12);
		float fConst14 = fConst13 * fConst11;
		float fConst15 = 6.122935f / fConst0;
		float fConst16 = fConst0 * fConst1;
		float fConst17 = 2.0f * fConst16 - 0.5f * (fConst11 / fConst16);
		float fConst18 = fConst17 * (fConst15 + 1.5307337f * fConst14);
		float fConst19 = cabinet_faustpower2_f(fConst17);
		fConst20 = cabinet_faustpower2_f(fConst12);
		float fConst21 = cabinet_faustpower4_f(fConst12);
		float fConst22 = fConst21 * cabinet_faustpower4_f(fConst10);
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
		fConst42 = fConst20 * fConst19 / fConst40;
		fConst43 = 0.3f * (fConst19 / fConst31);
		float fConst44 = std::tan(628.31854f / fConst0);
		float fConst45 = std::sqrt(4.0f * fConst9 * std::tan(188.49556f / fConst0) * fConst44);
		float fConst46 = cabinet_faustpower2_f(fConst45);
		float fConst47 = fConst13 * fConst46;
		float fConst48 = fConst0 * fConst44;
		float fConst49 = 2.0f * fConst48 - 0.5f * (fConst46 / fConst48);
		float fConst50 = fConst49 * (fConst15 + 1.5307337f * fConst47);
		float fConst51 = cabinet_faustpower2_f(fConst49);
		float fConst52 = fConst21 * cabinet_faustpower4_f(fConst45);
		float fConst53 = fConst52 + fConst20 * (4.0f * fConst51 + 8.0f * fConst46);
		fConst54 = fConst53 + (16.0f - fConst50);
		float fConst55 = 3.0614674f * fConst47;
		float fConst56 = 4.0f * fConst52;
		fConst57 = fConst56 + fConst49 * (fConst26 - fConst55) + -64.0f;
		fConst58 = 6.0f * fConst52 + (96.0f - fConst20 * (8.0f * fConst51 + 16.0f * fConst46));
		fConst59 = fConst56 + fConst49 * (fConst55 - fConst26) + -64.0f;
		float fConst60 = fConst53 + fConst50 + 16.0f;
		fConst61 = 1.0f / fConst60;
		float fConst62 = fConst49 * (fConst33 + 3.695518f * fConst47);
		fConst63 = fConst53 + (16.0f - fConst62);
		float fConst64 = 7.391036f * fConst47;
		fConst65 = fConst56 + fConst49 * (fConst37 - fConst64) + -64.0f;
		fConst66 = fConst56 + fConst49 * (fConst64 - fConst37) + -64.0f;
		float fConst67 = fConst62 + fConst53 + 16.0f;
		fConst68 = 1.0f / fConst67;
		fConst69 = fConst20 * fConst51 / fConst67;
		fConst70 = 1.2f * (fConst51 / fConst60);
		float fConst71 = std::sqrt(4.0f * fConst9 * std::tan(2513.2742f / fConst0) * fConst8);
		float fConst72 = cabinet_faustpower2_f(fConst71);
		float fConst73 = fConst13 * fConst72;
		float fConst74 = fConst0 * fConst8;
		float fConst75 = 2.0f * fConst74 - 0.5f * (fConst72 / fConst74);
		float fConst76 = fConst75 * (fConst15 + 1.5307337f * fConst73);
		float fConst77 = cabinet_faustpower2_f(fConst75);
		float fConst78 = fConst21 * cabinet_faustpower4_f(fConst71);
		float fConst79 = fConst78 + fConst20 * (4.0f * fConst77 + 8.0f * fConst72);
		fConst80 = fConst79 + (16.0f - fConst76);
		float fConst81 = 3.0614674f * fConst73;
		float fConst82 = 4.0f * fConst78;
		fConst83 = fConst82 + fConst75 * (fConst26 - fConst81) + -64.0f;
		fConst84 = 6.0f * fConst78 + (96.0f - fConst20 * (8.0f * fConst77 + 16.0f * fConst72));
		fConst85 = fConst82 + fConst75 * (fConst81 - fConst26) + -64.0f;
		float fConst86 = fConst79 + fConst76 + 16.0f;
		fConst87 = 1.0f / fConst86;
		float fConst88 = fConst75 * (fConst33 + 3.695518f * fConst73);
		fConst89 = fConst79 + (16.0f - fConst88);
		float fConst90 = 7.391036f * fConst73;
		fConst91 = fConst82 + fConst75 * (fConst37 - fConst90) + -64.0f;
		fConst92 = fConst82 + fConst75 * (fConst90 - fConst37) + -64.0f;
		float fConst93 = fConst88 + fConst79 + 16.0f;
		fConst94 = 1.0f / fConst93;
		fConst95 = fConst20 * fConst77 / fConst93;
		fConst96 = fConst77 / fConst86;
	}
	
	virtual void instanceResetUserInterface() {
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 5; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 5; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 5; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 5; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 5; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 5; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 3; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 3; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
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
	
	virtual cabinet* clone() {
		return new cabinet();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("AmpSim Cabinet");
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fRec3[0] = fTemp0 - fConst41 * (fConst39 * fRec3[1] + fConst29 * fRec3[2] + fConst38 * fRec3[3] + fConst35 * fRec3[4]);
			fRec2[0] = fConst42 * (4.0f * fRec3[0] - 8.0f * fRec3[2] + 4.0f * fRec3[4]) - fConst32 * (fConst30 * fRec2[1] + fConst29 * fRec2[2] + fConst28 * fRec2[3] + fConst24 * fRec2[4]);
			fRec5[0] = fTemp0 - fConst68 * (fConst66 * fRec5[1] + fConst58 * fRec5[2] + fConst65 * fRec5[3] + fConst63 * fRec5[4]);
			fRec4[0] = fConst69 * (4.0f * fRec5[0] - 8.0f * fRec5[2] + 4.0f * fRec5[4]) - fConst61 * (fConst59 * fRec4[1] + fConst58 * fRec4[2] + fConst57 * fRec4[3] + fConst54 * fRec4[4]);
			fRec7[0] = fTemp0 - fConst94 * (fConst92 * fRec7[1] + fConst84 * fRec7[2] + fConst91 * fRec7[3] + fConst89 * fRec7[4]);
			fRec6[0] = fConst95 * (4.0f * fRec7[0] - 8.0f * fRec7[2] + 4.0f * fRec7[4]) - fConst87 * (fConst85 * fRec6[1] + fConst84 * fRec6[2] + fConst83 * fRec6[3] + fConst80 * fRec6[4]);
			fRec1[0] = fConst20 * (fConst96 * (4.0f * fRec6[0] - 8.0f * fRec6[2] + 4.0f * fRec6[4]) + fConst70 * (4.0f * fRec4[0] - 8.0f * fRec4[2] + 4.0f * fRec4[4]) + fConst43 * (4.0f * fRec2[0] - 8.0f * fRec2[2] + 4.0f * fRec2[4])) - fConst7 * (fConst6 * fRec1[2] + fConst2 * fRec1[1]);
			fRec0[0] = fConst7 * (fRec1[2] + fRec1[0] + 2.0f * fRec1[1]) - fConst5 * (fConst4 * fRec0[2] + fConst2 * fRec0[1]);
			output0[i0] = FAUSTFLOAT(fConst5 * (fRec0[2] + fRec0[0] + 2.0f * fRec0[1]));
			for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
				fRec3[j0] = fRec3[j0 - 1];
			}
			for (int j1 = 4; j1 > 0; j1 = j1 - 1) {
				fRec2[j1] = fRec2[j1 - 1];
			}
			for (int j2 = 4; j2 > 0; j2 = j2 - 1) {
				fRec5[j2] = fRec5[j2 - 1];
			}
			for (int j3 = 4; j3 > 0; j3 = j3 - 1) {
				fRec4[j3] = fRec4[j3 - 1];
			}
			for (int j4 = 4; j4 > 0; j4 = j4 - 1) {
				fRec7[j4] = fRec7[j4 - 1];
			}
			for (int j5 = 4; j5 > 0; j5 = j5 - 1) {
				fRec6[j5] = fRec6[j5 - 1];
			}
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
