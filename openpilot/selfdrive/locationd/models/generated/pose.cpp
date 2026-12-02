#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_688633821909308611) {
   out_688633821909308611[0] = delta_x[0] + nom_x[0];
   out_688633821909308611[1] = delta_x[1] + nom_x[1];
   out_688633821909308611[2] = delta_x[2] + nom_x[2];
   out_688633821909308611[3] = delta_x[3] + nom_x[3];
   out_688633821909308611[4] = delta_x[4] + nom_x[4];
   out_688633821909308611[5] = delta_x[5] + nom_x[5];
   out_688633821909308611[6] = delta_x[6] + nom_x[6];
   out_688633821909308611[7] = delta_x[7] + nom_x[7];
   out_688633821909308611[8] = delta_x[8] + nom_x[8];
   out_688633821909308611[9] = delta_x[9] + nom_x[9];
   out_688633821909308611[10] = delta_x[10] + nom_x[10];
   out_688633821909308611[11] = delta_x[11] + nom_x[11];
   out_688633821909308611[12] = delta_x[12] + nom_x[12];
   out_688633821909308611[13] = delta_x[13] + nom_x[13];
   out_688633821909308611[14] = delta_x[14] + nom_x[14];
   out_688633821909308611[15] = delta_x[15] + nom_x[15];
   out_688633821909308611[16] = delta_x[16] + nom_x[16];
   out_688633821909308611[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5460539687089645381) {
   out_5460539687089645381[0] = -nom_x[0] + true_x[0];
   out_5460539687089645381[1] = -nom_x[1] + true_x[1];
   out_5460539687089645381[2] = -nom_x[2] + true_x[2];
   out_5460539687089645381[3] = -nom_x[3] + true_x[3];
   out_5460539687089645381[4] = -nom_x[4] + true_x[4];
   out_5460539687089645381[5] = -nom_x[5] + true_x[5];
   out_5460539687089645381[6] = -nom_x[6] + true_x[6];
   out_5460539687089645381[7] = -nom_x[7] + true_x[7];
   out_5460539687089645381[8] = -nom_x[8] + true_x[8];
   out_5460539687089645381[9] = -nom_x[9] + true_x[9];
   out_5460539687089645381[10] = -nom_x[10] + true_x[10];
   out_5460539687089645381[11] = -nom_x[11] + true_x[11];
   out_5460539687089645381[12] = -nom_x[12] + true_x[12];
   out_5460539687089645381[13] = -nom_x[13] + true_x[13];
   out_5460539687089645381[14] = -nom_x[14] + true_x[14];
   out_5460539687089645381[15] = -nom_x[15] + true_x[15];
   out_5460539687089645381[16] = -nom_x[16] + true_x[16];
   out_5460539687089645381[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8768092405945172065) {
   out_8768092405945172065[0] = 1.0;
   out_8768092405945172065[1] = 0.0;
   out_8768092405945172065[2] = 0.0;
   out_8768092405945172065[3] = 0.0;
   out_8768092405945172065[4] = 0.0;
   out_8768092405945172065[5] = 0.0;
   out_8768092405945172065[6] = 0.0;
   out_8768092405945172065[7] = 0.0;
   out_8768092405945172065[8] = 0.0;
   out_8768092405945172065[9] = 0.0;
   out_8768092405945172065[10] = 0.0;
   out_8768092405945172065[11] = 0.0;
   out_8768092405945172065[12] = 0.0;
   out_8768092405945172065[13] = 0.0;
   out_8768092405945172065[14] = 0.0;
   out_8768092405945172065[15] = 0.0;
   out_8768092405945172065[16] = 0.0;
   out_8768092405945172065[17] = 0.0;
   out_8768092405945172065[18] = 0.0;
   out_8768092405945172065[19] = 1.0;
   out_8768092405945172065[20] = 0.0;
   out_8768092405945172065[21] = 0.0;
   out_8768092405945172065[22] = 0.0;
   out_8768092405945172065[23] = 0.0;
   out_8768092405945172065[24] = 0.0;
   out_8768092405945172065[25] = 0.0;
   out_8768092405945172065[26] = 0.0;
   out_8768092405945172065[27] = 0.0;
   out_8768092405945172065[28] = 0.0;
   out_8768092405945172065[29] = 0.0;
   out_8768092405945172065[30] = 0.0;
   out_8768092405945172065[31] = 0.0;
   out_8768092405945172065[32] = 0.0;
   out_8768092405945172065[33] = 0.0;
   out_8768092405945172065[34] = 0.0;
   out_8768092405945172065[35] = 0.0;
   out_8768092405945172065[36] = 0.0;
   out_8768092405945172065[37] = 0.0;
   out_8768092405945172065[38] = 1.0;
   out_8768092405945172065[39] = 0.0;
   out_8768092405945172065[40] = 0.0;
   out_8768092405945172065[41] = 0.0;
   out_8768092405945172065[42] = 0.0;
   out_8768092405945172065[43] = 0.0;
   out_8768092405945172065[44] = 0.0;
   out_8768092405945172065[45] = 0.0;
   out_8768092405945172065[46] = 0.0;
   out_8768092405945172065[47] = 0.0;
   out_8768092405945172065[48] = 0.0;
   out_8768092405945172065[49] = 0.0;
   out_8768092405945172065[50] = 0.0;
   out_8768092405945172065[51] = 0.0;
   out_8768092405945172065[52] = 0.0;
   out_8768092405945172065[53] = 0.0;
   out_8768092405945172065[54] = 0.0;
   out_8768092405945172065[55] = 0.0;
   out_8768092405945172065[56] = 0.0;
   out_8768092405945172065[57] = 1.0;
   out_8768092405945172065[58] = 0.0;
   out_8768092405945172065[59] = 0.0;
   out_8768092405945172065[60] = 0.0;
   out_8768092405945172065[61] = 0.0;
   out_8768092405945172065[62] = 0.0;
   out_8768092405945172065[63] = 0.0;
   out_8768092405945172065[64] = 0.0;
   out_8768092405945172065[65] = 0.0;
   out_8768092405945172065[66] = 0.0;
   out_8768092405945172065[67] = 0.0;
   out_8768092405945172065[68] = 0.0;
   out_8768092405945172065[69] = 0.0;
   out_8768092405945172065[70] = 0.0;
   out_8768092405945172065[71] = 0.0;
   out_8768092405945172065[72] = 0.0;
   out_8768092405945172065[73] = 0.0;
   out_8768092405945172065[74] = 0.0;
   out_8768092405945172065[75] = 0.0;
   out_8768092405945172065[76] = 1.0;
   out_8768092405945172065[77] = 0.0;
   out_8768092405945172065[78] = 0.0;
   out_8768092405945172065[79] = 0.0;
   out_8768092405945172065[80] = 0.0;
   out_8768092405945172065[81] = 0.0;
   out_8768092405945172065[82] = 0.0;
   out_8768092405945172065[83] = 0.0;
   out_8768092405945172065[84] = 0.0;
   out_8768092405945172065[85] = 0.0;
   out_8768092405945172065[86] = 0.0;
   out_8768092405945172065[87] = 0.0;
   out_8768092405945172065[88] = 0.0;
   out_8768092405945172065[89] = 0.0;
   out_8768092405945172065[90] = 0.0;
   out_8768092405945172065[91] = 0.0;
   out_8768092405945172065[92] = 0.0;
   out_8768092405945172065[93] = 0.0;
   out_8768092405945172065[94] = 0.0;
   out_8768092405945172065[95] = 1.0;
   out_8768092405945172065[96] = 0.0;
   out_8768092405945172065[97] = 0.0;
   out_8768092405945172065[98] = 0.0;
   out_8768092405945172065[99] = 0.0;
   out_8768092405945172065[100] = 0.0;
   out_8768092405945172065[101] = 0.0;
   out_8768092405945172065[102] = 0.0;
   out_8768092405945172065[103] = 0.0;
   out_8768092405945172065[104] = 0.0;
   out_8768092405945172065[105] = 0.0;
   out_8768092405945172065[106] = 0.0;
   out_8768092405945172065[107] = 0.0;
   out_8768092405945172065[108] = 0.0;
   out_8768092405945172065[109] = 0.0;
   out_8768092405945172065[110] = 0.0;
   out_8768092405945172065[111] = 0.0;
   out_8768092405945172065[112] = 0.0;
   out_8768092405945172065[113] = 0.0;
   out_8768092405945172065[114] = 1.0;
   out_8768092405945172065[115] = 0.0;
   out_8768092405945172065[116] = 0.0;
   out_8768092405945172065[117] = 0.0;
   out_8768092405945172065[118] = 0.0;
   out_8768092405945172065[119] = 0.0;
   out_8768092405945172065[120] = 0.0;
   out_8768092405945172065[121] = 0.0;
   out_8768092405945172065[122] = 0.0;
   out_8768092405945172065[123] = 0.0;
   out_8768092405945172065[124] = 0.0;
   out_8768092405945172065[125] = 0.0;
   out_8768092405945172065[126] = 0.0;
   out_8768092405945172065[127] = 0.0;
   out_8768092405945172065[128] = 0.0;
   out_8768092405945172065[129] = 0.0;
   out_8768092405945172065[130] = 0.0;
   out_8768092405945172065[131] = 0.0;
   out_8768092405945172065[132] = 0.0;
   out_8768092405945172065[133] = 1.0;
   out_8768092405945172065[134] = 0.0;
   out_8768092405945172065[135] = 0.0;
   out_8768092405945172065[136] = 0.0;
   out_8768092405945172065[137] = 0.0;
   out_8768092405945172065[138] = 0.0;
   out_8768092405945172065[139] = 0.0;
   out_8768092405945172065[140] = 0.0;
   out_8768092405945172065[141] = 0.0;
   out_8768092405945172065[142] = 0.0;
   out_8768092405945172065[143] = 0.0;
   out_8768092405945172065[144] = 0.0;
   out_8768092405945172065[145] = 0.0;
   out_8768092405945172065[146] = 0.0;
   out_8768092405945172065[147] = 0.0;
   out_8768092405945172065[148] = 0.0;
   out_8768092405945172065[149] = 0.0;
   out_8768092405945172065[150] = 0.0;
   out_8768092405945172065[151] = 0.0;
   out_8768092405945172065[152] = 1.0;
   out_8768092405945172065[153] = 0.0;
   out_8768092405945172065[154] = 0.0;
   out_8768092405945172065[155] = 0.0;
   out_8768092405945172065[156] = 0.0;
   out_8768092405945172065[157] = 0.0;
   out_8768092405945172065[158] = 0.0;
   out_8768092405945172065[159] = 0.0;
   out_8768092405945172065[160] = 0.0;
   out_8768092405945172065[161] = 0.0;
   out_8768092405945172065[162] = 0.0;
   out_8768092405945172065[163] = 0.0;
   out_8768092405945172065[164] = 0.0;
   out_8768092405945172065[165] = 0.0;
   out_8768092405945172065[166] = 0.0;
   out_8768092405945172065[167] = 0.0;
   out_8768092405945172065[168] = 0.0;
   out_8768092405945172065[169] = 0.0;
   out_8768092405945172065[170] = 0.0;
   out_8768092405945172065[171] = 1.0;
   out_8768092405945172065[172] = 0.0;
   out_8768092405945172065[173] = 0.0;
   out_8768092405945172065[174] = 0.0;
   out_8768092405945172065[175] = 0.0;
   out_8768092405945172065[176] = 0.0;
   out_8768092405945172065[177] = 0.0;
   out_8768092405945172065[178] = 0.0;
   out_8768092405945172065[179] = 0.0;
   out_8768092405945172065[180] = 0.0;
   out_8768092405945172065[181] = 0.0;
   out_8768092405945172065[182] = 0.0;
   out_8768092405945172065[183] = 0.0;
   out_8768092405945172065[184] = 0.0;
   out_8768092405945172065[185] = 0.0;
   out_8768092405945172065[186] = 0.0;
   out_8768092405945172065[187] = 0.0;
   out_8768092405945172065[188] = 0.0;
   out_8768092405945172065[189] = 0.0;
   out_8768092405945172065[190] = 1.0;
   out_8768092405945172065[191] = 0.0;
   out_8768092405945172065[192] = 0.0;
   out_8768092405945172065[193] = 0.0;
   out_8768092405945172065[194] = 0.0;
   out_8768092405945172065[195] = 0.0;
   out_8768092405945172065[196] = 0.0;
   out_8768092405945172065[197] = 0.0;
   out_8768092405945172065[198] = 0.0;
   out_8768092405945172065[199] = 0.0;
   out_8768092405945172065[200] = 0.0;
   out_8768092405945172065[201] = 0.0;
   out_8768092405945172065[202] = 0.0;
   out_8768092405945172065[203] = 0.0;
   out_8768092405945172065[204] = 0.0;
   out_8768092405945172065[205] = 0.0;
   out_8768092405945172065[206] = 0.0;
   out_8768092405945172065[207] = 0.0;
   out_8768092405945172065[208] = 0.0;
   out_8768092405945172065[209] = 1.0;
   out_8768092405945172065[210] = 0.0;
   out_8768092405945172065[211] = 0.0;
   out_8768092405945172065[212] = 0.0;
   out_8768092405945172065[213] = 0.0;
   out_8768092405945172065[214] = 0.0;
   out_8768092405945172065[215] = 0.0;
   out_8768092405945172065[216] = 0.0;
   out_8768092405945172065[217] = 0.0;
   out_8768092405945172065[218] = 0.0;
   out_8768092405945172065[219] = 0.0;
   out_8768092405945172065[220] = 0.0;
   out_8768092405945172065[221] = 0.0;
   out_8768092405945172065[222] = 0.0;
   out_8768092405945172065[223] = 0.0;
   out_8768092405945172065[224] = 0.0;
   out_8768092405945172065[225] = 0.0;
   out_8768092405945172065[226] = 0.0;
   out_8768092405945172065[227] = 0.0;
   out_8768092405945172065[228] = 1.0;
   out_8768092405945172065[229] = 0.0;
   out_8768092405945172065[230] = 0.0;
   out_8768092405945172065[231] = 0.0;
   out_8768092405945172065[232] = 0.0;
   out_8768092405945172065[233] = 0.0;
   out_8768092405945172065[234] = 0.0;
   out_8768092405945172065[235] = 0.0;
   out_8768092405945172065[236] = 0.0;
   out_8768092405945172065[237] = 0.0;
   out_8768092405945172065[238] = 0.0;
   out_8768092405945172065[239] = 0.0;
   out_8768092405945172065[240] = 0.0;
   out_8768092405945172065[241] = 0.0;
   out_8768092405945172065[242] = 0.0;
   out_8768092405945172065[243] = 0.0;
   out_8768092405945172065[244] = 0.0;
   out_8768092405945172065[245] = 0.0;
   out_8768092405945172065[246] = 0.0;
   out_8768092405945172065[247] = 1.0;
   out_8768092405945172065[248] = 0.0;
   out_8768092405945172065[249] = 0.0;
   out_8768092405945172065[250] = 0.0;
   out_8768092405945172065[251] = 0.0;
   out_8768092405945172065[252] = 0.0;
   out_8768092405945172065[253] = 0.0;
   out_8768092405945172065[254] = 0.0;
   out_8768092405945172065[255] = 0.0;
   out_8768092405945172065[256] = 0.0;
   out_8768092405945172065[257] = 0.0;
   out_8768092405945172065[258] = 0.0;
   out_8768092405945172065[259] = 0.0;
   out_8768092405945172065[260] = 0.0;
   out_8768092405945172065[261] = 0.0;
   out_8768092405945172065[262] = 0.0;
   out_8768092405945172065[263] = 0.0;
   out_8768092405945172065[264] = 0.0;
   out_8768092405945172065[265] = 0.0;
   out_8768092405945172065[266] = 1.0;
   out_8768092405945172065[267] = 0.0;
   out_8768092405945172065[268] = 0.0;
   out_8768092405945172065[269] = 0.0;
   out_8768092405945172065[270] = 0.0;
   out_8768092405945172065[271] = 0.0;
   out_8768092405945172065[272] = 0.0;
   out_8768092405945172065[273] = 0.0;
   out_8768092405945172065[274] = 0.0;
   out_8768092405945172065[275] = 0.0;
   out_8768092405945172065[276] = 0.0;
   out_8768092405945172065[277] = 0.0;
   out_8768092405945172065[278] = 0.0;
   out_8768092405945172065[279] = 0.0;
   out_8768092405945172065[280] = 0.0;
   out_8768092405945172065[281] = 0.0;
   out_8768092405945172065[282] = 0.0;
   out_8768092405945172065[283] = 0.0;
   out_8768092405945172065[284] = 0.0;
   out_8768092405945172065[285] = 1.0;
   out_8768092405945172065[286] = 0.0;
   out_8768092405945172065[287] = 0.0;
   out_8768092405945172065[288] = 0.0;
   out_8768092405945172065[289] = 0.0;
   out_8768092405945172065[290] = 0.0;
   out_8768092405945172065[291] = 0.0;
   out_8768092405945172065[292] = 0.0;
   out_8768092405945172065[293] = 0.0;
   out_8768092405945172065[294] = 0.0;
   out_8768092405945172065[295] = 0.0;
   out_8768092405945172065[296] = 0.0;
   out_8768092405945172065[297] = 0.0;
   out_8768092405945172065[298] = 0.0;
   out_8768092405945172065[299] = 0.0;
   out_8768092405945172065[300] = 0.0;
   out_8768092405945172065[301] = 0.0;
   out_8768092405945172065[302] = 0.0;
   out_8768092405945172065[303] = 0.0;
   out_8768092405945172065[304] = 1.0;
   out_8768092405945172065[305] = 0.0;
   out_8768092405945172065[306] = 0.0;
   out_8768092405945172065[307] = 0.0;
   out_8768092405945172065[308] = 0.0;
   out_8768092405945172065[309] = 0.0;
   out_8768092405945172065[310] = 0.0;
   out_8768092405945172065[311] = 0.0;
   out_8768092405945172065[312] = 0.0;
   out_8768092405945172065[313] = 0.0;
   out_8768092405945172065[314] = 0.0;
   out_8768092405945172065[315] = 0.0;
   out_8768092405945172065[316] = 0.0;
   out_8768092405945172065[317] = 0.0;
   out_8768092405945172065[318] = 0.0;
   out_8768092405945172065[319] = 0.0;
   out_8768092405945172065[320] = 0.0;
   out_8768092405945172065[321] = 0.0;
   out_8768092405945172065[322] = 0.0;
   out_8768092405945172065[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8822467541846381202) {
   out_8822467541846381202[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8822467541846381202[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8822467541846381202[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8822467541846381202[3] = dt*state[12] + state[3];
   out_8822467541846381202[4] = dt*state[13] + state[4];
   out_8822467541846381202[5] = dt*state[14] + state[5];
   out_8822467541846381202[6] = state[6];
   out_8822467541846381202[7] = state[7];
   out_8822467541846381202[8] = state[8];
   out_8822467541846381202[9] = state[9];
   out_8822467541846381202[10] = state[10];
   out_8822467541846381202[11] = state[11];
   out_8822467541846381202[12] = state[12];
   out_8822467541846381202[13] = state[13];
   out_8822467541846381202[14] = state[14];
   out_8822467541846381202[15] = state[15];
   out_8822467541846381202[16] = state[16];
   out_8822467541846381202[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8726499743792297328) {
   out_8726499743792297328[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8726499743792297328[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8726499743792297328[2] = 0;
   out_8726499743792297328[3] = 0;
   out_8726499743792297328[4] = 0;
   out_8726499743792297328[5] = 0;
   out_8726499743792297328[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8726499743792297328[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8726499743792297328[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8726499743792297328[9] = 0;
   out_8726499743792297328[10] = 0;
   out_8726499743792297328[11] = 0;
   out_8726499743792297328[12] = 0;
   out_8726499743792297328[13] = 0;
   out_8726499743792297328[14] = 0;
   out_8726499743792297328[15] = 0;
   out_8726499743792297328[16] = 0;
   out_8726499743792297328[17] = 0;
   out_8726499743792297328[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8726499743792297328[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8726499743792297328[20] = 0;
   out_8726499743792297328[21] = 0;
   out_8726499743792297328[22] = 0;
   out_8726499743792297328[23] = 0;
   out_8726499743792297328[24] = 0;
   out_8726499743792297328[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8726499743792297328[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8726499743792297328[27] = 0;
   out_8726499743792297328[28] = 0;
   out_8726499743792297328[29] = 0;
   out_8726499743792297328[30] = 0;
   out_8726499743792297328[31] = 0;
   out_8726499743792297328[32] = 0;
   out_8726499743792297328[33] = 0;
   out_8726499743792297328[34] = 0;
   out_8726499743792297328[35] = 0;
   out_8726499743792297328[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8726499743792297328[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8726499743792297328[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8726499743792297328[39] = 0;
   out_8726499743792297328[40] = 0;
   out_8726499743792297328[41] = 0;
   out_8726499743792297328[42] = 0;
   out_8726499743792297328[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8726499743792297328[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8726499743792297328[45] = 0;
   out_8726499743792297328[46] = 0;
   out_8726499743792297328[47] = 0;
   out_8726499743792297328[48] = 0;
   out_8726499743792297328[49] = 0;
   out_8726499743792297328[50] = 0;
   out_8726499743792297328[51] = 0;
   out_8726499743792297328[52] = 0;
   out_8726499743792297328[53] = 0;
   out_8726499743792297328[54] = 0;
   out_8726499743792297328[55] = 0;
   out_8726499743792297328[56] = 0;
   out_8726499743792297328[57] = 1;
   out_8726499743792297328[58] = 0;
   out_8726499743792297328[59] = 0;
   out_8726499743792297328[60] = 0;
   out_8726499743792297328[61] = 0;
   out_8726499743792297328[62] = 0;
   out_8726499743792297328[63] = 0;
   out_8726499743792297328[64] = 0;
   out_8726499743792297328[65] = 0;
   out_8726499743792297328[66] = dt;
   out_8726499743792297328[67] = 0;
   out_8726499743792297328[68] = 0;
   out_8726499743792297328[69] = 0;
   out_8726499743792297328[70] = 0;
   out_8726499743792297328[71] = 0;
   out_8726499743792297328[72] = 0;
   out_8726499743792297328[73] = 0;
   out_8726499743792297328[74] = 0;
   out_8726499743792297328[75] = 0;
   out_8726499743792297328[76] = 1;
   out_8726499743792297328[77] = 0;
   out_8726499743792297328[78] = 0;
   out_8726499743792297328[79] = 0;
   out_8726499743792297328[80] = 0;
   out_8726499743792297328[81] = 0;
   out_8726499743792297328[82] = 0;
   out_8726499743792297328[83] = 0;
   out_8726499743792297328[84] = 0;
   out_8726499743792297328[85] = dt;
   out_8726499743792297328[86] = 0;
   out_8726499743792297328[87] = 0;
   out_8726499743792297328[88] = 0;
   out_8726499743792297328[89] = 0;
   out_8726499743792297328[90] = 0;
   out_8726499743792297328[91] = 0;
   out_8726499743792297328[92] = 0;
   out_8726499743792297328[93] = 0;
   out_8726499743792297328[94] = 0;
   out_8726499743792297328[95] = 1;
   out_8726499743792297328[96] = 0;
   out_8726499743792297328[97] = 0;
   out_8726499743792297328[98] = 0;
   out_8726499743792297328[99] = 0;
   out_8726499743792297328[100] = 0;
   out_8726499743792297328[101] = 0;
   out_8726499743792297328[102] = 0;
   out_8726499743792297328[103] = 0;
   out_8726499743792297328[104] = dt;
   out_8726499743792297328[105] = 0;
   out_8726499743792297328[106] = 0;
   out_8726499743792297328[107] = 0;
   out_8726499743792297328[108] = 0;
   out_8726499743792297328[109] = 0;
   out_8726499743792297328[110] = 0;
   out_8726499743792297328[111] = 0;
   out_8726499743792297328[112] = 0;
   out_8726499743792297328[113] = 0;
   out_8726499743792297328[114] = 1;
   out_8726499743792297328[115] = 0;
   out_8726499743792297328[116] = 0;
   out_8726499743792297328[117] = 0;
   out_8726499743792297328[118] = 0;
   out_8726499743792297328[119] = 0;
   out_8726499743792297328[120] = 0;
   out_8726499743792297328[121] = 0;
   out_8726499743792297328[122] = 0;
   out_8726499743792297328[123] = 0;
   out_8726499743792297328[124] = 0;
   out_8726499743792297328[125] = 0;
   out_8726499743792297328[126] = 0;
   out_8726499743792297328[127] = 0;
   out_8726499743792297328[128] = 0;
   out_8726499743792297328[129] = 0;
   out_8726499743792297328[130] = 0;
   out_8726499743792297328[131] = 0;
   out_8726499743792297328[132] = 0;
   out_8726499743792297328[133] = 1;
   out_8726499743792297328[134] = 0;
   out_8726499743792297328[135] = 0;
   out_8726499743792297328[136] = 0;
   out_8726499743792297328[137] = 0;
   out_8726499743792297328[138] = 0;
   out_8726499743792297328[139] = 0;
   out_8726499743792297328[140] = 0;
   out_8726499743792297328[141] = 0;
   out_8726499743792297328[142] = 0;
   out_8726499743792297328[143] = 0;
   out_8726499743792297328[144] = 0;
   out_8726499743792297328[145] = 0;
   out_8726499743792297328[146] = 0;
   out_8726499743792297328[147] = 0;
   out_8726499743792297328[148] = 0;
   out_8726499743792297328[149] = 0;
   out_8726499743792297328[150] = 0;
   out_8726499743792297328[151] = 0;
   out_8726499743792297328[152] = 1;
   out_8726499743792297328[153] = 0;
   out_8726499743792297328[154] = 0;
   out_8726499743792297328[155] = 0;
   out_8726499743792297328[156] = 0;
   out_8726499743792297328[157] = 0;
   out_8726499743792297328[158] = 0;
   out_8726499743792297328[159] = 0;
   out_8726499743792297328[160] = 0;
   out_8726499743792297328[161] = 0;
   out_8726499743792297328[162] = 0;
   out_8726499743792297328[163] = 0;
   out_8726499743792297328[164] = 0;
   out_8726499743792297328[165] = 0;
   out_8726499743792297328[166] = 0;
   out_8726499743792297328[167] = 0;
   out_8726499743792297328[168] = 0;
   out_8726499743792297328[169] = 0;
   out_8726499743792297328[170] = 0;
   out_8726499743792297328[171] = 1;
   out_8726499743792297328[172] = 0;
   out_8726499743792297328[173] = 0;
   out_8726499743792297328[174] = 0;
   out_8726499743792297328[175] = 0;
   out_8726499743792297328[176] = 0;
   out_8726499743792297328[177] = 0;
   out_8726499743792297328[178] = 0;
   out_8726499743792297328[179] = 0;
   out_8726499743792297328[180] = 0;
   out_8726499743792297328[181] = 0;
   out_8726499743792297328[182] = 0;
   out_8726499743792297328[183] = 0;
   out_8726499743792297328[184] = 0;
   out_8726499743792297328[185] = 0;
   out_8726499743792297328[186] = 0;
   out_8726499743792297328[187] = 0;
   out_8726499743792297328[188] = 0;
   out_8726499743792297328[189] = 0;
   out_8726499743792297328[190] = 1;
   out_8726499743792297328[191] = 0;
   out_8726499743792297328[192] = 0;
   out_8726499743792297328[193] = 0;
   out_8726499743792297328[194] = 0;
   out_8726499743792297328[195] = 0;
   out_8726499743792297328[196] = 0;
   out_8726499743792297328[197] = 0;
   out_8726499743792297328[198] = 0;
   out_8726499743792297328[199] = 0;
   out_8726499743792297328[200] = 0;
   out_8726499743792297328[201] = 0;
   out_8726499743792297328[202] = 0;
   out_8726499743792297328[203] = 0;
   out_8726499743792297328[204] = 0;
   out_8726499743792297328[205] = 0;
   out_8726499743792297328[206] = 0;
   out_8726499743792297328[207] = 0;
   out_8726499743792297328[208] = 0;
   out_8726499743792297328[209] = 1;
   out_8726499743792297328[210] = 0;
   out_8726499743792297328[211] = 0;
   out_8726499743792297328[212] = 0;
   out_8726499743792297328[213] = 0;
   out_8726499743792297328[214] = 0;
   out_8726499743792297328[215] = 0;
   out_8726499743792297328[216] = 0;
   out_8726499743792297328[217] = 0;
   out_8726499743792297328[218] = 0;
   out_8726499743792297328[219] = 0;
   out_8726499743792297328[220] = 0;
   out_8726499743792297328[221] = 0;
   out_8726499743792297328[222] = 0;
   out_8726499743792297328[223] = 0;
   out_8726499743792297328[224] = 0;
   out_8726499743792297328[225] = 0;
   out_8726499743792297328[226] = 0;
   out_8726499743792297328[227] = 0;
   out_8726499743792297328[228] = 1;
   out_8726499743792297328[229] = 0;
   out_8726499743792297328[230] = 0;
   out_8726499743792297328[231] = 0;
   out_8726499743792297328[232] = 0;
   out_8726499743792297328[233] = 0;
   out_8726499743792297328[234] = 0;
   out_8726499743792297328[235] = 0;
   out_8726499743792297328[236] = 0;
   out_8726499743792297328[237] = 0;
   out_8726499743792297328[238] = 0;
   out_8726499743792297328[239] = 0;
   out_8726499743792297328[240] = 0;
   out_8726499743792297328[241] = 0;
   out_8726499743792297328[242] = 0;
   out_8726499743792297328[243] = 0;
   out_8726499743792297328[244] = 0;
   out_8726499743792297328[245] = 0;
   out_8726499743792297328[246] = 0;
   out_8726499743792297328[247] = 1;
   out_8726499743792297328[248] = 0;
   out_8726499743792297328[249] = 0;
   out_8726499743792297328[250] = 0;
   out_8726499743792297328[251] = 0;
   out_8726499743792297328[252] = 0;
   out_8726499743792297328[253] = 0;
   out_8726499743792297328[254] = 0;
   out_8726499743792297328[255] = 0;
   out_8726499743792297328[256] = 0;
   out_8726499743792297328[257] = 0;
   out_8726499743792297328[258] = 0;
   out_8726499743792297328[259] = 0;
   out_8726499743792297328[260] = 0;
   out_8726499743792297328[261] = 0;
   out_8726499743792297328[262] = 0;
   out_8726499743792297328[263] = 0;
   out_8726499743792297328[264] = 0;
   out_8726499743792297328[265] = 0;
   out_8726499743792297328[266] = 1;
   out_8726499743792297328[267] = 0;
   out_8726499743792297328[268] = 0;
   out_8726499743792297328[269] = 0;
   out_8726499743792297328[270] = 0;
   out_8726499743792297328[271] = 0;
   out_8726499743792297328[272] = 0;
   out_8726499743792297328[273] = 0;
   out_8726499743792297328[274] = 0;
   out_8726499743792297328[275] = 0;
   out_8726499743792297328[276] = 0;
   out_8726499743792297328[277] = 0;
   out_8726499743792297328[278] = 0;
   out_8726499743792297328[279] = 0;
   out_8726499743792297328[280] = 0;
   out_8726499743792297328[281] = 0;
   out_8726499743792297328[282] = 0;
   out_8726499743792297328[283] = 0;
   out_8726499743792297328[284] = 0;
   out_8726499743792297328[285] = 1;
   out_8726499743792297328[286] = 0;
   out_8726499743792297328[287] = 0;
   out_8726499743792297328[288] = 0;
   out_8726499743792297328[289] = 0;
   out_8726499743792297328[290] = 0;
   out_8726499743792297328[291] = 0;
   out_8726499743792297328[292] = 0;
   out_8726499743792297328[293] = 0;
   out_8726499743792297328[294] = 0;
   out_8726499743792297328[295] = 0;
   out_8726499743792297328[296] = 0;
   out_8726499743792297328[297] = 0;
   out_8726499743792297328[298] = 0;
   out_8726499743792297328[299] = 0;
   out_8726499743792297328[300] = 0;
   out_8726499743792297328[301] = 0;
   out_8726499743792297328[302] = 0;
   out_8726499743792297328[303] = 0;
   out_8726499743792297328[304] = 1;
   out_8726499743792297328[305] = 0;
   out_8726499743792297328[306] = 0;
   out_8726499743792297328[307] = 0;
   out_8726499743792297328[308] = 0;
   out_8726499743792297328[309] = 0;
   out_8726499743792297328[310] = 0;
   out_8726499743792297328[311] = 0;
   out_8726499743792297328[312] = 0;
   out_8726499743792297328[313] = 0;
   out_8726499743792297328[314] = 0;
   out_8726499743792297328[315] = 0;
   out_8726499743792297328[316] = 0;
   out_8726499743792297328[317] = 0;
   out_8726499743792297328[318] = 0;
   out_8726499743792297328[319] = 0;
   out_8726499743792297328[320] = 0;
   out_8726499743792297328[321] = 0;
   out_8726499743792297328[322] = 0;
   out_8726499743792297328[323] = 1;
}
void h_4(double *state, double *unused, double *out_6802206065654156107) {
   out_6802206065654156107[0] = state[6] + state[9];
   out_6802206065654156107[1] = state[7] + state[10];
   out_6802206065654156107[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3615574020906091330) {
   out_3615574020906091330[0] = 0;
   out_3615574020906091330[1] = 0;
   out_3615574020906091330[2] = 0;
   out_3615574020906091330[3] = 0;
   out_3615574020906091330[4] = 0;
   out_3615574020906091330[5] = 0;
   out_3615574020906091330[6] = 1;
   out_3615574020906091330[7] = 0;
   out_3615574020906091330[8] = 0;
   out_3615574020906091330[9] = 1;
   out_3615574020906091330[10] = 0;
   out_3615574020906091330[11] = 0;
   out_3615574020906091330[12] = 0;
   out_3615574020906091330[13] = 0;
   out_3615574020906091330[14] = 0;
   out_3615574020906091330[15] = 0;
   out_3615574020906091330[16] = 0;
   out_3615574020906091330[17] = 0;
   out_3615574020906091330[18] = 0;
   out_3615574020906091330[19] = 0;
   out_3615574020906091330[20] = 0;
   out_3615574020906091330[21] = 0;
   out_3615574020906091330[22] = 0;
   out_3615574020906091330[23] = 0;
   out_3615574020906091330[24] = 0;
   out_3615574020906091330[25] = 1;
   out_3615574020906091330[26] = 0;
   out_3615574020906091330[27] = 0;
   out_3615574020906091330[28] = 1;
   out_3615574020906091330[29] = 0;
   out_3615574020906091330[30] = 0;
   out_3615574020906091330[31] = 0;
   out_3615574020906091330[32] = 0;
   out_3615574020906091330[33] = 0;
   out_3615574020906091330[34] = 0;
   out_3615574020906091330[35] = 0;
   out_3615574020906091330[36] = 0;
   out_3615574020906091330[37] = 0;
   out_3615574020906091330[38] = 0;
   out_3615574020906091330[39] = 0;
   out_3615574020906091330[40] = 0;
   out_3615574020906091330[41] = 0;
   out_3615574020906091330[42] = 0;
   out_3615574020906091330[43] = 0;
   out_3615574020906091330[44] = 1;
   out_3615574020906091330[45] = 0;
   out_3615574020906091330[46] = 0;
   out_3615574020906091330[47] = 1;
   out_3615574020906091330[48] = 0;
   out_3615574020906091330[49] = 0;
   out_3615574020906091330[50] = 0;
   out_3615574020906091330[51] = 0;
   out_3615574020906091330[52] = 0;
   out_3615574020906091330[53] = 0;
}
void h_10(double *state, double *unused, double *out_7205104055898306586) {
   out_7205104055898306586[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7205104055898306586[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7205104055898306586[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4129720774361788324) {
   out_4129720774361788324[0] = 0;
   out_4129720774361788324[1] = 9.8100000000000005*cos(state[1]);
   out_4129720774361788324[2] = 0;
   out_4129720774361788324[3] = 0;
   out_4129720774361788324[4] = -state[8];
   out_4129720774361788324[5] = state[7];
   out_4129720774361788324[6] = 0;
   out_4129720774361788324[7] = state[5];
   out_4129720774361788324[8] = -state[4];
   out_4129720774361788324[9] = 0;
   out_4129720774361788324[10] = 0;
   out_4129720774361788324[11] = 0;
   out_4129720774361788324[12] = 1;
   out_4129720774361788324[13] = 0;
   out_4129720774361788324[14] = 0;
   out_4129720774361788324[15] = 1;
   out_4129720774361788324[16] = 0;
   out_4129720774361788324[17] = 0;
   out_4129720774361788324[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4129720774361788324[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4129720774361788324[20] = 0;
   out_4129720774361788324[21] = state[8];
   out_4129720774361788324[22] = 0;
   out_4129720774361788324[23] = -state[6];
   out_4129720774361788324[24] = -state[5];
   out_4129720774361788324[25] = 0;
   out_4129720774361788324[26] = state[3];
   out_4129720774361788324[27] = 0;
   out_4129720774361788324[28] = 0;
   out_4129720774361788324[29] = 0;
   out_4129720774361788324[30] = 0;
   out_4129720774361788324[31] = 1;
   out_4129720774361788324[32] = 0;
   out_4129720774361788324[33] = 0;
   out_4129720774361788324[34] = 1;
   out_4129720774361788324[35] = 0;
   out_4129720774361788324[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4129720774361788324[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4129720774361788324[38] = 0;
   out_4129720774361788324[39] = -state[7];
   out_4129720774361788324[40] = state[6];
   out_4129720774361788324[41] = 0;
   out_4129720774361788324[42] = state[4];
   out_4129720774361788324[43] = -state[3];
   out_4129720774361788324[44] = 0;
   out_4129720774361788324[45] = 0;
   out_4129720774361788324[46] = 0;
   out_4129720774361788324[47] = 0;
   out_4129720774361788324[48] = 0;
   out_4129720774361788324[49] = 0;
   out_4129720774361788324[50] = 1;
   out_4129720774361788324[51] = 0;
   out_4129720774361788324[52] = 0;
   out_4129720774361788324[53] = 1;
}
void h_13(double *state, double *unused, double *out_1888490490676929928) {
   out_1888490490676929928[0] = state[3];
   out_1888490490676929928[1] = state[4];
   out_1888490490676929928[2] = state[5];
}
void H_13(double *state, double *unused, double *out_403300195573758529) {
   out_403300195573758529[0] = 0;
   out_403300195573758529[1] = 0;
   out_403300195573758529[2] = 0;
   out_403300195573758529[3] = 1;
   out_403300195573758529[4] = 0;
   out_403300195573758529[5] = 0;
   out_403300195573758529[6] = 0;
   out_403300195573758529[7] = 0;
   out_403300195573758529[8] = 0;
   out_403300195573758529[9] = 0;
   out_403300195573758529[10] = 0;
   out_403300195573758529[11] = 0;
   out_403300195573758529[12] = 0;
   out_403300195573758529[13] = 0;
   out_403300195573758529[14] = 0;
   out_403300195573758529[15] = 0;
   out_403300195573758529[16] = 0;
   out_403300195573758529[17] = 0;
   out_403300195573758529[18] = 0;
   out_403300195573758529[19] = 0;
   out_403300195573758529[20] = 0;
   out_403300195573758529[21] = 0;
   out_403300195573758529[22] = 1;
   out_403300195573758529[23] = 0;
   out_403300195573758529[24] = 0;
   out_403300195573758529[25] = 0;
   out_403300195573758529[26] = 0;
   out_403300195573758529[27] = 0;
   out_403300195573758529[28] = 0;
   out_403300195573758529[29] = 0;
   out_403300195573758529[30] = 0;
   out_403300195573758529[31] = 0;
   out_403300195573758529[32] = 0;
   out_403300195573758529[33] = 0;
   out_403300195573758529[34] = 0;
   out_403300195573758529[35] = 0;
   out_403300195573758529[36] = 0;
   out_403300195573758529[37] = 0;
   out_403300195573758529[38] = 0;
   out_403300195573758529[39] = 0;
   out_403300195573758529[40] = 0;
   out_403300195573758529[41] = 1;
   out_403300195573758529[42] = 0;
   out_403300195573758529[43] = 0;
   out_403300195573758529[44] = 0;
   out_403300195573758529[45] = 0;
   out_403300195573758529[46] = 0;
   out_403300195573758529[47] = 0;
   out_403300195573758529[48] = 0;
   out_403300195573758529[49] = 0;
   out_403300195573758529[50] = 0;
   out_403300195573758529[51] = 0;
   out_403300195573758529[52] = 0;
   out_403300195573758529[53] = 0;
}
void h_14(double *state, double *unused, double *out_2801919154572635834) {
   out_2801919154572635834[0] = state[6];
   out_2801919154572635834[1] = state[7];
   out_2801919154572635834[2] = state[8];
}
void H_14(double *state, double *unused, double *out_347666835433393199) {
   out_347666835433393199[0] = 0;
   out_347666835433393199[1] = 0;
   out_347666835433393199[2] = 0;
   out_347666835433393199[3] = 0;
   out_347666835433393199[4] = 0;
   out_347666835433393199[5] = 0;
   out_347666835433393199[6] = 1;
   out_347666835433393199[7] = 0;
   out_347666835433393199[8] = 0;
   out_347666835433393199[9] = 0;
   out_347666835433393199[10] = 0;
   out_347666835433393199[11] = 0;
   out_347666835433393199[12] = 0;
   out_347666835433393199[13] = 0;
   out_347666835433393199[14] = 0;
   out_347666835433393199[15] = 0;
   out_347666835433393199[16] = 0;
   out_347666835433393199[17] = 0;
   out_347666835433393199[18] = 0;
   out_347666835433393199[19] = 0;
   out_347666835433393199[20] = 0;
   out_347666835433393199[21] = 0;
   out_347666835433393199[22] = 0;
   out_347666835433393199[23] = 0;
   out_347666835433393199[24] = 0;
   out_347666835433393199[25] = 1;
   out_347666835433393199[26] = 0;
   out_347666835433393199[27] = 0;
   out_347666835433393199[28] = 0;
   out_347666835433393199[29] = 0;
   out_347666835433393199[30] = 0;
   out_347666835433393199[31] = 0;
   out_347666835433393199[32] = 0;
   out_347666835433393199[33] = 0;
   out_347666835433393199[34] = 0;
   out_347666835433393199[35] = 0;
   out_347666835433393199[36] = 0;
   out_347666835433393199[37] = 0;
   out_347666835433393199[38] = 0;
   out_347666835433393199[39] = 0;
   out_347666835433393199[40] = 0;
   out_347666835433393199[41] = 0;
   out_347666835433393199[42] = 0;
   out_347666835433393199[43] = 0;
   out_347666835433393199[44] = 1;
   out_347666835433393199[45] = 0;
   out_347666835433393199[46] = 0;
   out_347666835433393199[47] = 0;
   out_347666835433393199[48] = 0;
   out_347666835433393199[49] = 0;
   out_347666835433393199[50] = 0;
   out_347666835433393199[51] = 0;
   out_347666835433393199[52] = 0;
   out_347666835433393199[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_688633821909308611) {
  err_fun(nom_x, delta_x, out_688633821909308611);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5460539687089645381) {
  inv_err_fun(nom_x, true_x, out_5460539687089645381);
}
void pose_H_mod_fun(double *state, double *out_8768092405945172065) {
  H_mod_fun(state, out_8768092405945172065);
}
void pose_f_fun(double *state, double dt, double *out_8822467541846381202) {
  f_fun(state,  dt, out_8822467541846381202);
}
void pose_F_fun(double *state, double dt, double *out_8726499743792297328) {
  F_fun(state,  dt, out_8726499743792297328);
}
void pose_h_4(double *state, double *unused, double *out_6802206065654156107) {
  h_4(state, unused, out_6802206065654156107);
}
void pose_H_4(double *state, double *unused, double *out_3615574020906091330) {
  H_4(state, unused, out_3615574020906091330);
}
void pose_h_10(double *state, double *unused, double *out_7205104055898306586) {
  h_10(state, unused, out_7205104055898306586);
}
void pose_H_10(double *state, double *unused, double *out_4129720774361788324) {
  H_10(state, unused, out_4129720774361788324);
}
void pose_h_13(double *state, double *unused, double *out_1888490490676929928) {
  h_13(state, unused, out_1888490490676929928);
}
void pose_H_13(double *state, double *unused, double *out_403300195573758529) {
  H_13(state, unused, out_403300195573758529);
}
void pose_h_14(double *state, double *unused, double *out_2801919154572635834) {
  h_14(state, unused, out_2801919154572635834);
}
void pose_H_14(double *state, double *unused, double *out_347666835433393199) {
  H_14(state, unused, out_347666835433393199);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
