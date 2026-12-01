// generated from file 'src/coralensemble.dsp' by dsp2cc:
// Code generated with Faust 2.85.9 (https://faust.grame.fr)


namespace coralensemble {

class Dsp: public PluginLV2 {
private:
	uint32_t fSampleRate;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT	*fEntry0_;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT	*fEntry1_;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst11;
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	double fConst18;
	double fVec0[2];
	double fConst19;
	double fConst20;
	double fRec7[2];
	double fConst21;
	double fConst22;
	double fConst23;
	double fRec6[2];
	double fRec5[2];
	double fConst24;
	double fConst25;
	double fConst26;
	double fConst27;
	double fConst28;
	double fConst29;
	double fRec8[3];
	double fConst30;
	double fConst31;
	double fConst32;
	double fVec1[2];
	double fConst33;
	double fConst34;
	double fConst35;
	double fRec4[2];
	double fConst36;
	double fConst37;
	double fConst38;
	double fConst39;
	double fConst40;
	double fConst41;
	double fConst42;
	double fConst43;
	double fConst44;
	double fConst45;
	double fRec10[2];
	double fRec9[4];
	double fConst46;
	double fConst47;
	double fConst48;
	double fConst49;
	double fConst50;
	int IOTA0;
	double fVec2[2048];
	int iConst51;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT	*fHslider0_;
	double fRec12[2];
	double fConst52;
	double fRec11[2];
	double fVec3[2];
	double fConst53;
	double fConst54;
	double fConst55;
	double fRec13[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT	*fHslider1_;
	double fRec14[2];
	double fVec4[2];
	double fRec3[3];
	double fRec2[3];
	double fRec1[2];
	double fConst56;
	double fConst57;
	double fConst58;
	double fConst59;
	double fConst60;
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT	*fEntry2_;
	double fConst61;
	double fRec17[2];
	double fRec16[4];
	double fRec15[3];
	double fConst62;
	double fConst63;
	double fConst64;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT	*fHslider2_;
	double fRec18[2];
	double fRec19[2];
	double fRec20[3];
	double fVec5[2];
	double fConst65;
	double fConst66;
	double fConst67;
	double fRec0[2];
	double fVec6[2];
	double fRec24[3];
	double fRec23[3];
	double fRec22[2];
	double fRec27[2];
	double fRec26[4];
	double fRec25[3];
	double fVec7[2];
	double fRec21[2];

	void connect(uint32_t port,void* data);
	void clear_state_f();
	void init(uint32_t sample_rate);
	void compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1);

	static void clear_state_f_static(PluginLV2*);
	static void init_static(uint32_t sample_rate, PluginLV2*);
	static void compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2*);
	static void del_instance(PluginLV2 *p);
	static void connect_static(uint32_t port,void* data, PluginLV2 *p);
public:
	Dsp();
	~Dsp();
};



Dsp::Dsp()
	: PluginLV2() {
	version = PLUGINLV2_VERSION;
	id = "coralensemble";
	name = N_("Coral Ensemble");
	mono_audio = 0;
	stereo_audio = compute_static;
	set_samplerate = init_static;
	activate_plugin = 0;
	connect_ports = connect_static;
	clear_state = clear_state_f_static;
	delete_instance = del_instance;
}

Dsp::~Dsp() {
}

inline void Dsp::clear_state_f()
{
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) fVec0[l0] = 0.0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec7[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec6[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) fRec5[l3] = 0.0;
	for (int l4 = 0; l4 < 3; l4 = l4 + 1) fRec8[l4] = 0.0;
	for (int l5 = 0; l5 < 2; l5 = l5 + 1) fVec1[l5] = 0.0;
	for (int l6 = 0; l6 < 2; l6 = l6 + 1) fRec4[l6] = 0.0;
	for (int l7 = 0; l7 < 2; l7 = l7 + 1) fRec10[l7] = 0.0;
	for (int l8 = 0; l8 < 4; l8 = l8 + 1) fRec9[l8] = 0.0;
	for (int l9 = 0; l9 < 2048; l9 = l9 + 1) fVec2[l9] = 0.0;
	for (int l10 = 0; l10 < 2; l10 = l10 + 1) fRec12[l10] = 0.0;
	for (int l11 = 0; l11 < 2; l11 = l11 + 1) fRec11[l11] = 0.0;
	for (int l12 = 0; l12 < 2; l12 = l12 + 1) fVec3[l12] = 0.0;
	for (int l13 = 0; l13 < 2; l13 = l13 + 1) fRec13[l13] = 0.0;
	for (int l14 = 0; l14 < 2; l14 = l14 + 1) fRec14[l14] = 0.0;
	for (int l15 = 0; l15 < 2; l15 = l15 + 1) fVec4[l15] = 0.0;
	for (int l16 = 0; l16 < 3; l16 = l16 + 1) fRec3[l16] = 0.0;
	for (int l17 = 0; l17 < 3; l17 = l17 + 1) fRec2[l17] = 0.0;
	for (int l18 = 0; l18 < 2; l18 = l18 + 1) fRec1[l18] = 0.0;
	for (int l19 = 0; l19 < 2; l19 = l19 + 1) fRec17[l19] = 0.0;
	for (int l20 = 0; l20 < 4; l20 = l20 + 1) fRec16[l20] = 0.0;
	for (int l21 = 0; l21 < 3; l21 = l21 + 1) fRec15[l21] = 0.0;
	for (int l22 = 0; l22 < 2; l22 = l22 + 1) fRec18[l22] = 0.0;
	for (int l23 = 0; l23 < 2; l23 = l23 + 1) fRec19[l23] = 0.0;
	for (int l24 = 0; l24 < 3; l24 = l24 + 1) fRec20[l24] = 0.0;
	for (int l25 = 0; l25 < 2; l25 = l25 + 1) fVec5[l25] = 0.0;
	for (int l26 = 0; l26 < 2; l26 = l26 + 1) fRec0[l26] = 0.0;
	for (int l27 = 0; l27 < 2; l27 = l27 + 1) fVec6[l27] = 0.0;
	for (int l28 = 0; l28 < 3; l28 = l28 + 1) fRec24[l28] = 0.0;
	for (int l29 = 0; l29 < 3; l29 = l29 + 1) fRec23[l29] = 0.0;
	for (int l30 = 0; l30 < 2; l30 = l30 + 1) fRec22[l30] = 0.0;
	for (int l31 = 0; l31 < 2; l31 = l31 + 1) fRec27[l31] = 0.0;
	for (int l32 = 0; l32 < 4; l32 = l32 + 1) fRec26[l32] = 0.0;
	for (int l33 = 0; l33 < 3; l33 = l33 + 1) fRec25[l33] = 0.0;
	for (int l34 = 0; l34 < 2; l34 = l34 + 1) fVec7[l34] = 0.0;
	for (int l35 = 0; l35 < 2; l35 = l35 + 1) fRec21[l35] = 0.0;
}

void Dsp::clear_state_f_static(PluginLV2 *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(uint32_t sample_rate)
{
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
	fConst1 = 395833333.3333333 * fConst0;
	fConst2 = fConst1 + 212765957446.80847;
	fConst3 = 212765957446.80847 - fConst1;
	fConst4 = fConst3 / fConst2;
	fConst5 = std::tan(15707.963267948966 / fConst0);
	fConst6 = 2.0 * (1.0 - 1.0 / mydsp_faustpower2_f(fConst5));
	fConst7 = 1.0 / fConst5;
	fConst8 = (fConst7 + -0.7653668647301795) / fConst5 + 1.0;
	fConst9 = 1.0 / ((fConst7 + 0.7653668647301795) / fConst5 + 1.0);
	fConst10 = (fConst7 + -1.8477590650225735) / fConst5 + 1.0;
	fConst11 = 1.0 / ((fConst7 + 1.8477590650225735) / fConst5 + 1.0);
	fConst12 = 2e+08 * fConst0;
	fConst13 = fConst12 + 212765957446.80847;
	fConst14 = 212765957446.80847 - fConst12;
	fConst15 = fConst14 / fConst13;
	fConst16 = std::tan(22.58661968649772 / fConst0);
	fConst17 = 1.0 / fConst16;
	fConst18 = 1.0 - fConst17;
	fConst19 = 0.5 / fConst16;
	fConst20 = 1.0 / (fConst17 + 1.0);
	fConst21 = 1.0 / std::tan(22.634676324128563 / fConst0);
	fConst22 = 1.0 - fConst21;
	fConst23 = 1.0 / (fConst21 + 1.0);
	fConst24 = 1.0 / fConst13;
	fConst25 = 8.836e+13 * fConst0;
	fConst26 = fConst0 * (fConst25 + -1.0049705882352941e+19) + 6.911764705882353e+22;
	fConst27 = mydsp_faustpower2_f(fConst0);
	fConst28 = 1.3823529411764706e+23 - 1.7672e+14 * fConst27;
	fConst29 = 1.0 / (fConst0 * (fConst25 + 1.0049705882352941e+19) + 6.911764705882353e+22);
	fConst30 = 5.358e+19 * fConst0;
	fConst31 = fConst30 + -6.911764705882353e+22;
	fConst32 = -6.911764705882353e+22 - fConst30;
	fConst33 = 1.0 / std::tan(62.83185307179586 / fConst0);
	fConst34 = 1.0 - fConst33;
	fConst35 = 1.0 / (fConst33 + 1.0);
	fConst36 = 508728.0 * fConst27;
	fConst37 = 7.574e+10 * fConst0;
	fConst38 = fConst0 * (fConst37 + -1.291e+15 - fConst36) + 5e+18;
	fConst39 = 1526184.0 * fConst27;
	fConst40 = fConst0 * (fConst39 + (-1.291e+15 - fConst37)) + 1.5e+19;
	fConst41 = fConst0 * (1.291e+15 - fConst37 - fConst39) + 1.5e+19;
	fConst42 = 1.0 / (fConst0 * (fConst37 + 1.291e+15 + fConst36) + 5e+18);
	fConst43 = 1.0 / std::tan(151.51515151515153 / fConst0);
	fConst44 = 1.0 - fConst43;
	fConst45 = 1.0 / (fConst43 + 1.0);
	fConst46 = 8.2e+14 * fConst0;
	fConst47 = 5e+18 - fConst46;
	fConst48 = 1.5e+19 - fConst46;
	fConst49 = fConst46 + 1.5e+19;
	fConst50 = fConst46 + 5e+18;
	iConst51 = static_cast<int>(0.008 * fConst0) + 8;
	fConst52 = 1.0 / fConst0;
	fConst53 = 1.0 / std::tan(226.1946710584651 / fConst0);
	fConst54 = 1.0 - fConst53;
	fConst55 = 1.0 / (fConst53 + 1.0);
	fConst56 = 1.0 / fConst2;
	fConst57 = 1.88e+09 * fConst0;
	fConst58 = fConst0 * (fConst57 + -1153823529411764.8) + 1.4705882352941176e+18;
	fConst59 = 2.9411764705882353e+18 - 3.76e+09 * fConst27;
	fConst60 = 1.0 / (fConst0 * (fConst57 + 1153823529411764.8) + 1.4705882352941176e+18);
	fConst61 = 1.5151515151515152e-06 / fConst0;
	fConst62 = 2e+14 * fConst0;
	fConst63 = fConst62 + -1.4705882352941176e+18;
	fConst64 = -1.4705882352941176e+18 - fConst62;
	fConst65 = 1.0 / std::tan(5.000000000000001 / fConst0);
	fConst66 = 1.0 - fConst65;
	fConst67 = 1.0 / (fConst65 + 1.0);
	IOTA0 = 0;
	clear_state_f();
}

void Dsp::init_static(uint32_t sample_rate, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

void always_inline Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1)
{
#define fEntry0 (*fEntry0_)
#define fEntry1 (*fEntry1_)
#define fHslider0 (*fHslider0_)
#define fHslider1 (*fHslider1_)
#define fEntry2 (*fEntry2_)
#define fHslider2 (*fHslider2_)
	int iSlow0 = static_cast<int>(static_cast<double>(fEntry0) + 0.5);
	int iSlow1 = iSlow0 == 0;
	int iSlow2 = iSlow0 == 1;
	int iSlow3 = static_cast<int>(static_cast<double>(fEntry1) + 0.5);
	int iSlow4 = iSlow3 == 0;
	double fSlow5 = ((iSlow4) ? 2.5 : 3.0);
	int iSlow6 = iSlow3 == 1;
	double fSlow7 = 0.0010000000000000009 * static_cast<double>(fHslider0);
	double fSlow8 = 0.0010000000000000009 * static_cast<double>(fHslider1);
	double fSlow9 = std::tan(fConst61 / ((static_cast<int>(static_cast<double>(fEntry2) + 0.5)) ? 1.2e-08 : 3.3e-08));
	double fSlow10 = 1.0 / fSlow9;
	double fSlow11 = fSlow10 + 1.0;
	double fSlow12 = 1.0 - fSlow10;
	double fSlow13 = 0.0010000000000000009 * static_cast<double>(fHslider2);
	double fSlow14 = ((iSlow3 == 2) ? 0.0 : 1.0);
	int iSlow15 = iSlow0 == 2;
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		double fTemp0 = static_cast<double>(input0[i0]) + static_cast<double>(input1[i0]);
		fVec0[0] = fTemp0;
		fRec7[0] = fConst20 * (fConst19 * (fTemp0 - fVec0[1]) - fConst18 * fRec7[1]);
		fRec6[0] = -(fConst23 * (fConst22 * fRec6[1] - fConst21 * (fRec7[0] - fRec7[1])));
		fRec5[0] = fRec6[0] - fConst15 * fRec5[1];
		double fTemp1 = fConst24 * (fConst2 * fRec5[0] + fConst3 * fRec5[1]);
		fRec8[0] = fRec6[0] - fConst29 * (fConst28 * fRec8[1] + fConst26 * fRec8[2]);
		double fTemp2 = fConst29 * (fConst32 * fRec8[0] - 1.3823529411764706e+23 * fRec8[1] + fConst31 * fRec8[2]);
		double fTemp3 = ((iSlow4) ? fTemp2 : fTemp1);
		fVec1[0] = fTemp3;
		double fTemp4 = fTemp3 - fVec1[1];
		fRec4[0] = -(fConst35 * (fConst34 * fRec4[1] - fConst33 * fTemp4));
		fRec10[0] = -(fConst45 * (fConst44 * fRec10[1] - fConst43 * fTemp4));
		fRec9[0] = fRec10[0] - fConst42 * (fConst41 * fRec9[1] + fConst40 * fRec9[2] + fConst38 * fRec9[3]);
		double fTemp5 = ((iSlow4) ? fConst42 * (fConst50 * fRec9[0] + fConst49 * fRec9[1] + fConst48 * fRec9[2] + fConst47 * fRec9[3]) : fRec4[0]);
		double fTemp6 = fTemp5 / std::sqrt(std::sqrt(mydsp_faustpower4_f(std::fabs(fTemp5) / fSlow5) + 1.0));
		fVec2[IOTA0 & 2047] = fTemp6;
		fRec12[0] = fSlow7 + 0.999 * fRec12[1];
		double fTemp7 = fRec11[1] + fConst52 * ((iSlow4) ? 0.32 * fRec12[0] + 0.3 : ((iSlow6) ? 0.266025641025641 * fRec12[0] + 0.4166666666666667 : 0.8034188034188035 * fRec12[0] + 3.0769230769230766));
		fRec11[0] = fTemp7 - std::floor(fTemp7);
		double fTemp8 = 2.0 * (1.0 - std::fabs(2.0 * fRec11[0] + -1.0)) + -1.0;
		fVec3[0] = fTemp8;
		fRec13[0] = -(fConst55 * (fConst54 * fRec13[1] - (fTemp8 + fVec3[1])));
		fRec14[0] = fSlow8 + 0.999 * fRec14[1];
		double fTemp9 = fRec14[0] * ((iSlow4) ? fRec13[0] : ((iSlow6) ? fTemp8 : std::sin(6.283185307179586 * fRec11[0])));
		double fTemp10 = 0.00014933333333333335 * fTemp9;
		double fTemp11 = 0.0246 * fTemp9;
		double fTemp12 = fConst0 * ((iSlow4) ? 0.004654545454545455 / (1.0 - fTemp11) : fTemp10 + 0.0027733333333333334);
		double fTemp13 = fTemp12 + -1.499995;
		int iTemp14 = static_cast<int>(fTemp13);
		double fTemp15 = std::floor(fTemp13);
		double fTemp16 = fTemp12 + (-3.0 - fTemp15);
		double fTemp17 = fTemp12 + (-2.0 - fTemp15);
		double fTemp18 = fTemp12 + (-1.0 - fTemp15);
		double fTemp19 = fTemp12 - fTemp15;
		double fTemp20 = fTemp19 * fTemp18;
		double fTemp21 = fTemp20 * fTemp17;
		double fTemp22 = (fTemp12 + (-4.0 - fTemp15)) * (fTemp16 * (fTemp17 * (0.041666666666666664 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp14))) & 2047] * fTemp18 - 0.16666666666666666 * fTemp19 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp14 + 1))) & 2047]) + 0.25 * fTemp20 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp14 + 2))) & 2047]) - 0.16666666666666666 * fTemp21 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp14 + 3))) & 2047]) + 0.041666666666666664 * fTemp21 * fTemp16 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp14 + 4))) & 2047];
		fVec4[0] = fTemp22;
		fRec3[0] = fTemp22 - fConst11 * (fConst10 * fRec3[2] + fConst6 * fRec3[1]);
		fRec2[0] = fConst11 * (fRec3[2] + fRec3[0] + 2.0 * fRec3[1]) - fConst9 * (fConst8 * fRec2[2] + fConst6 * fRec2[1]);
		fRec1[0] = fConst9 * (fRec2[2] + fRec2[0] + 2.0 * fRec2[1]) - fConst4 * fRec1[1];
		fRec17[0] = -((fRec17[1] * fSlow12 - (fTemp22 - fVec4[1]) / fSlow9) / fSlow11);
		fRec16[0] = fRec17[0] - fConst42 * (fConst41 * fRec16[1] + fConst40 * fRec16[2] + fConst38 * fRec16[3]);
		fRec15[0] = fConst42 * (fConst50 * fRec16[0] + fConst49 * fRec16[1] + fConst48 * fRec16[2] + fConst47 * fRec16[3]) - fConst60 * (fConst59 * fRec15[1] + fConst58 * fRec15[2]);
		fRec18[0] = fSlow13 + 0.999 * fRec18[1];
		double fTemp23 = 0.1 * fRec18[0] * ((iSlow4) ? fConst60 * (fConst64 * fRec15[0] - 2.9411764705882353e+18 * fRec15[1] + fConst63 * fRec15[2]) : fConst56 * (fConst13 * fRec1[0] + fConst14 * fRec1[1]));
		fRec19[0] = fTemp1 - fConst4 * fRec19[1];
		fRec20[0] = fTemp2 - fConst60 * (fConst59 * fRec20[1] + fConst58 * fRec20[2]);
		double fTemp24 = ((iSlow4) ? fConst60 * (fConst64 * fRec20[0] - 2.9411764705882353e+18 * fRec20[1] + fConst63 * fRec20[2]) : fConst56 * (fConst13 * fRec19[0] + fConst14 * fRec19[1]));
		double fTemp25 = fSlow14 * fTemp24;
		double fTemp26 = fTemp25 + fTemp23;
		double fTemp27 = ((iSlow1) ? fTemp26 : ((iSlow2) ? fTemp23 : fTemp26));
		fVec5[0] = fTemp27;
		fRec0[0] = -(fConst67 * (fConst66 * fRec0[1] - fConst65 * (fTemp27 - fVec5[1])));
		output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
		double fTemp28 = fConst0 * ((iSlow4) ? 0.004654545454545455 / (fTemp11 + 1.0) : 0.0027733333333333334 - fTemp10);
		double fTemp29 = fTemp28 + -1.499995;
		int iTemp30 = static_cast<int>(fTemp29);
		double fTemp31 = std::floor(fTemp29);
		double fTemp32 = fTemp28 + (-3.0 - fTemp31);
		double fTemp33 = fTemp28 + (-2.0 - fTemp31);
		double fTemp34 = fTemp28 + (-1.0 - fTemp31);
		double fTemp35 = fTemp28 - fTemp31;
		double fTemp36 = fTemp35 * fTemp34;
		double fTemp37 = fTemp36 * fTemp33;
		double fTemp38 = (fTemp28 + (-4.0 - fTemp31)) * (fTemp32 * (fTemp33 * (0.041666666666666664 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp30))) & 2047] * fTemp34 - 0.16666666666666666 * fTemp35 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp30 + 1))) & 2047]) + 0.25 * fTemp36 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp30 + 2))) & 2047]) - 0.16666666666666666 * fTemp37 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp30 + 3))) & 2047]) + 0.041666666666666664 * fTemp37 * fTemp32 * fVec2[(IOTA0 - std::min<int>(iConst51, std::max<int>(0, iTemp30 + 4))) & 2047];
		fVec6[0] = fTemp38;
		fRec24[0] = fTemp38 - fConst11 * (fConst10 * fRec24[2] + fConst6 * fRec24[1]);
		fRec23[0] = fConst11 * (fRec24[2] + fRec24[0] + 2.0 * fRec24[1]) - fConst9 * (fConst8 * fRec23[2] + fConst6 * fRec23[1]);
		fRec22[0] = fConst9 * (fRec23[2] + fRec23[0] + 2.0 * fRec23[1]) - fConst4 * fRec22[1];
		fRec27[0] = -((fSlow12 * fRec27[1] - (fTemp38 - fVec6[1]) / fSlow9) / fSlow11);
		fRec26[0] = fRec27[0] - fConst42 * (fConst41 * fRec26[1] + fConst40 * fRec26[2] + fConst38 * fRec26[3]);
		fRec25[0] = fConst42 * (fConst50 * fRec26[0] + fConst49 * fRec26[1] + fConst48 * fRec26[2] + fConst47 * fRec26[3]) - fConst60 * (fConst59 * fRec25[1] + fConst58 * fRec25[2]);
		double fTemp39 = ((iSlow1) ? fTemp26 : ((iSlow2) ? fTemp24 : ((iSlow15) ? fTemp25 - fTemp23 : fTemp25 + 0.1 * fRec18[0] * ((iSlow4) ? fConst60 * (fConst64 * fRec25[0] - 2.9411764705882353e+18 * fRec25[1] + fConst63 * fRec25[2]) : fConst56 * (fConst13 * fRec22[0] + fConst14 * fRec22[1])))));
		fVec7[0] = fTemp39;
		fRec21[0] = -(fConst67 * (fConst66 * fRec21[1] - fConst65 * (fTemp39 - fVec7[1])));
		output1[i0] = static_cast<FAUSTFLOAT>(fRec21[0]);
		fVec0[1] = fVec0[0];
		fRec7[1] = fRec7[0];
		fRec6[1] = fRec6[0];
		fRec5[1] = fRec5[0];
		fRec8[2] = fRec8[1];
		fRec8[1] = fRec8[0];
		fVec1[1] = fVec1[0];
		fRec4[1] = fRec4[0];
		fRec10[1] = fRec10[0];
		for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
			fRec9[j0] = fRec9[j0 - 1];
		}
		IOTA0 = IOTA0 + 1;
		fRec12[1] = fRec12[0];
		fRec11[1] = fRec11[0];
		fVec3[1] = fVec3[0];
		fRec13[1] = fRec13[0];
		fRec14[1] = fRec14[0];
		fVec4[1] = fVec4[0];
		fRec3[2] = fRec3[1];
		fRec3[1] = fRec3[0];
		fRec2[2] = fRec2[1];
		fRec2[1] = fRec2[0];
		fRec1[1] = fRec1[0];
		fRec17[1] = fRec17[0];
		for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
			fRec16[j1] = fRec16[j1 - 1];
		}
		fRec15[2] = fRec15[1];
		fRec15[1] = fRec15[0];
		fRec18[1] = fRec18[0];
		fRec19[1] = fRec19[0];
		fRec20[2] = fRec20[1];
		fRec20[1] = fRec20[0];
		fVec5[1] = fVec5[0];
		fRec0[1] = fRec0[0];
		fVec6[1] = fVec6[0];
		fRec24[2] = fRec24[1];
		fRec24[1] = fRec24[0];
		fRec23[2] = fRec23[1];
		fRec23[1] = fRec23[0];
		fRec22[1] = fRec22[0];
		fRec27[1] = fRec27[0];
		for (int j2 = 3; j2 > 0; j2 = j2 - 1) {
			fRec26[j2] = fRec26[j2 - 1];
		}
		fRec25[2] = fRec25[1];
		fRec25[1] = fRec25[0];
		fVec7[1] = fVec7[0];
		fRec21[1] = fRec21[0];
	}
#undef fEntry0
#undef fEntry1
#undef fHslider0
#undef fHslider1
#undef fEntry2
#undef fHslider2
}

void __rt_func Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, input1, output0, output1);
}


void Dsp::connect(uint32_t port,void* data)
{
	switch ((PortIndex)port)
	{
	case DEPTH: 
		fHslider1_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.1 
		break;
	case MIX: 
		fHslider2_ = (float*)data; // , 1e+01, 0.0, 1e+01, 0.1 
		break;
	case RATE: 
		fHslider0_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.1 
		break;
	case MODE: 
		fEntry1_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	case MODEL: 
		fEntry2_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
		break;
	case STEREO: 
		fEntry0_ = (float*)data; // , 0.0, 0.0, 3.0, 1.0 
		break;
	default:
		break;
	}
}

void Dsp::connect_static(uint32_t port,void* data, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->connect(port, data);
}


PluginLV2 *plugin() {
	return new Dsp();
}

void Dsp::del_instance(PluginLV2 *p)
{
	delete static_cast<Dsp*>(p);
}

/*
typedef enum
{
   DEPTH, 
   MIX, 
   MODE, 
   MODEL, 
   RATE, 
   STEREO, 
} PortIndex;
*/

} // end namespace coralensemble
