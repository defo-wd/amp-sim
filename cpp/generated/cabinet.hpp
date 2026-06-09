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
	float fConst18;
	float fConst22;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst30;
	float fRec1[5];
	float fConst31;
	float fConst42;
	float fConst45;
	float fConst46;
	float fConst47;
	float fConst49;
	float fRec2[5];
	float fConst50;
	float fConst60;
	float fConst63;
	float fConst64;
	float fConst65;
	float fConst67;
	float fRec3[5];
	float fConst68;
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
		fConst4 = (fConst3 + -1.4142135f) / fConst1 + 1.0f;
		fConst5 = 1.0f / ((fConst3 + 1.4142135f) / fConst1 + 1.0f);
		float fConst6 = std::tan(9424.778f / fConst0);
		float fConst7 = cabinet_faustpower2_f(fConst0);
		float fConst8 = std::sqrt(4.0f * fConst7 * fConst1 * fConst6);
		float fConst9 = cabinet_faustpower2_f(fConst8);
		float fConst10 = 1.0f / fConst0;
		float fConst11 = cabinet_faustpower3_f(fConst10);
		float fConst12 = fConst11 * fConst9;
		float fConst13 = 11.313708f / fConst0;
		float fConst14 = fConst0 * fConst1;
		float fConst15 = 2.0f * fConst14 - 0.5f * (fConst9 / fConst14);
		float fConst16 = fConst15 * (fConst13 + 2.828427f * fConst12);
		float fConst17 = cabinet_faustpower2_f(fConst15);
		fConst18 = cabinet_faustpower2_f(fConst10);
		float fConst19 = cabinet_faustpower4_f(fConst10);
		float fConst20 = fConst19 * cabinet_faustpower4_f(fConst8);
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
		fConst31 = 0.3f * (fConst17 / fConst29);
		float fConst32 = std::tan(628.31854f / fConst0);
		float fConst33 = std::sqrt(4.0f * fConst7 * std::tan(188.49556f / fConst0) * fConst32);
		float fConst34 = cabinet_faustpower2_f(fConst33);
		float fConst35 = fConst11 * fConst34;
		float fConst36 = fConst0 * fConst32;
		float fConst37 = 2.0f * fConst36 - 0.5f * (fConst34 / fConst36);
		float fConst38 = fConst37 * (fConst13 + 2.828427f * fConst35);
		float fConst39 = cabinet_faustpower2_f(fConst37);
		float fConst40 = fConst19 * cabinet_faustpower4_f(fConst33);
		float fConst41 = fConst40 + fConst18 * (4.0f * fConst39 + 8.0f * fConst34);
		fConst42 = fConst41 + (16.0f - fConst38);
		float fConst43 = 5.656854f * fConst35;
		float fConst44 = 4.0f * fConst40;
		fConst45 = fConst44 + fConst37 * (fConst24 - fConst43) + -64.0f;
		fConst46 = 6.0f * fConst40 + (96.0f - fConst18 * (8.0f * fConst39 + 16.0f * fConst34));
		fConst47 = fConst44 + fConst37 * (fConst43 - fConst24) + -64.0f;
		float fConst48 = fConst38 + fConst41 + 16.0f;
		fConst49 = 1.0f / fConst48;
		fConst50 = 1.2f * (fConst39 / fConst48);
		float fConst51 = std::sqrt(4.0f * fConst7 * std::tan(2513.2742f / fConst0) * fConst6);
		float fConst52 = cabinet_faustpower2_f(fConst51);
		float fConst53 = fConst11 * fConst52;
		float fConst54 = fConst0 * fConst6;
		float fConst55 = 2.0f * fConst54 - 0.5f * (fConst52 / fConst54);
		float fConst56 = fConst55 * (fConst13 + 2.828427f * fConst53);
		float fConst57 = cabinet_faustpower2_f(fConst55);
		float fConst58 = fConst19 * cabinet_faustpower4_f(fConst51);
		float fConst59 = fConst58 + fConst18 * (4.0f * fConst57 + 8.0f * fConst52);
		fConst60 = fConst59 + (16.0f - fConst56);
		float fConst61 = 5.656854f * fConst53;
		float fConst62 = 4.0f * fConst58;
		fConst63 = fConst62 + fConst55 * (fConst24 - fConst61) + -64.0f;
		fConst64 = 6.0f * fConst58 + (96.0f - fConst18 * (8.0f * fConst57 + 16.0f * fConst52));
		fConst65 = fConst62 + fConst55 * (fConst61 - fConst24) + -64.0f;
		float fConst66 = fConst56 + fConst59 + 16.0f;
		fConst67 = 1.0f / fConst66;
		fConst68 = fConst57 / fConst66;
	}
	
	virtual void instanceResetUserInterface() {
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 5; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 5; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 5; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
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
			fRec1[0] = fTemp0 - fConst30 * (fConst28 * fRec1[1] + fConst27 * fRec1[2] + fConst26 * fRec1[3] + fConst22 * fRec1[4]);
			fRec2[0] = fTemp0 - fConst49 * (fConst47 * fRec2[1] + fConst46 * fRec2[2] + fConst45 * fRec2[3] + fConst42 * fRec2[4]);
			fRec3[0] = fTemp0 - fConst67 * (fConst65 * fRec3[1] + fConst64 * fRec3[2] + fConst63 * fRec3[3] + fConst60 * fRec3[4]);
			fRec0[0] = fConst18 * (fConst68 * (4.0f * fRec3[0] - 8.0f * fRec3[2] + 4.0f * fRec3[4]) + fConst50 * (4.0f * fRec2[0] - 8.0f * fRec2[2] + 4.0f * fRec2[4]) + fConst31 * (4.0f * fRec1[0] - 8.0f * fRec1[2] + 4.0f * fRec1[4])) - fConst5 * (fConst4 * fRec0[2] + fConst2 * fRec0[1]);
			output0[i0] = FAUSTFLOAT(fConst5 * (fRec0[2] + fRec0[0] + 2.0f * fRec0[1]));
			for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
				fRec1[j0] = fRec1[j0 - 1];
			}
			for (int j1 = 4; j1 > 0; j1 = j1 - 1) {
				fRec2[j1] = fRec2[j1 - 1];
			}
			for (int j2 = 4; j2 > 0; j2 = j2 - 1) {
				fRec3[j2] = fRec3[j2 - 1];
			}
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
