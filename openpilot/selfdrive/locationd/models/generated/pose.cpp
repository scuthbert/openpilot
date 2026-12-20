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
void err_fun(double *nom_x, double *delta_x, double *out_8339681123443581272) {
   out_8339681123443581272[0] = delta_x[0] + nom_x[0];
   out_8339681123443581272[1] = delta_x[1] + nom_x[1];
   out_8339681123443581272[2] = delta_x[2] + nom_x[2];
   out_8339681123443581272[3] = delta_x[3] + nom_x[3];
   out_8339681123443581272[4] = delta_x[4] + nom_x[4];
   out_8339681123443581272[5] = delta_x[5] + nom_x[5];
   out_8339681123443581272[6] = delta_x[6] + nom_x[6];
   out_8339681123443581272[7] = delta_x[7] + nom_x[7];
   out_8339681123443581272[8] = delta_x[8] + nom_x[8];
   out_8339681123443581272[9] = delta_x[9] + nom_x[9];
   out_8339681123443581272[10] = delta_x[10] + nom_x[10];
   out_8339681123443581272[11] = delta_x[11] + nom_x[11];
   out_8339681123443581272[12] = delta_x[12] + nom_x[12];
   out_8339681123443581272[13] = delta_x[13] + nom_x[13];
   out_8339681123443581272[14] = delta_x[14] + nom_x[14];
   out_8339681123443581272[15] = delta_x[15] + nom_x[15];
   out_8339681123443581272[16] = delta_x[16] + nom_x[16];
   out_8339681123443581272[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6705168044293674932) {
   out_6705168044293674932[0] = -nom_x[0] + true_x[0];
   out_6705168044293674932[1] = -nom_x[1] + true_x[1];
   out_6705168044293674932[2] = -nom_x[2] + true_x[2];
   out_6705168044293674932[3] = -nom_x[3] + true_x[3];
   out_6705168044293674932[4] = -nom_x[4] + true_x[4];
   out_6705168044293674932[5] = -nom_x[5] + true_x[5];
   out_6705168044293674932[6] = -nom_x[6] + true_x[6];
   out_6705168044293674932[7] = -nom_x[7] + true_x[7];
   out_6705168044293674932[8] = -nom_x[8] + true_x[8];
   out_6705168044293674932[9] = -nom_x[9] + true_x[9];
   out_6705168044293674932[10] = -nom_x[10] + true_x[10];
   out_6705168044293674932[11] = -nom_x[11] + true_x[11];
   out_6705168044293674932[12] = -nom_x[12] + true_x[12];
   out_6705168044293674932[13] = -nom_x[13] + true_x[13];
   out_6705168044293674932[14] = -nom_x[14] + true_x[14];
   out_6705168044293674932[15] = -nom_x[15] + true_x[15];
   out_6705168044293674932[16] = -nom_x[16] + true_x[16];
   out_6705168044293674932[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3171173837803021222) {
   out_3171173837803021222[0] = 1.0;
   out_3171173837803021222[1] = 0.0;
   out_3171173837803021222[2] = 0.0;
   out_3171173837803021222[3] = 0.0;
   out_3171173837803021222[4] = 0.0;
   out_3171173837803021222[5] = 0.0;
   out_3171173837803021222[6] = 0.0;
   out_3171173837803021222[7] = 0.0;
   out_3171173837803021222[8] = 0.0;
   out_3171173837803021222[9] = 0.0;
   out_3171173837803021222[10] = 0.0;
   out_3171173837803021222[11] = 0.0;
   out_3171173837803021222[12] = 0.0;
   out_3171173837803021222[13] = 0.0;
   out_3171173837803021222[14] = 0.0;
   out_3171173837803021222[15] = 0.0;
   out_3171173837803021222[16] = 0.0;
   out_3171173837803021222[17] = 0.0;
   out_3171173837803021222[18] = 0.0;
   out_3171173837803021222[19] = 1.0;
   out_3171173837803021222[20] = 0.0;
   out_3171173837803021222[21] = 0.0;
   out_3171173837803021222[22] = 0.0;
   out_3171173837803021222[23] = 0.0;
   out_3171173837803021222[24] = 0.0;
   out_3171173837803021222[25] = 0.0;
   out_3171173837803021222[26] = 0.0;
   out_3171173837803021222[27] = 0.0;
   out_3171173837803021222[28] = 0.0;
   out_3171173837803021222[29] = 0.0;
   out_3171173837803021222[30] = 0.0;
   out_3171173837803021222[31] = 0.0;
   out_3171173837803021222[32] = 0.0;
   out_3171173837803021222[33] = 0.0;
   out_3171173837803021222[34] = 0.0;
   out_3171173837803021222[35] = 0.0;
   out_3171173837803021222[36] = 0.0;
   out_3171173837803021222[37] = 0.0;
   out_3171173837803021222[38] = 1.0;
   out_3171173837803021222[39] = 0.0;
   out_3171173837803021222[40] = 0.0;
   out_3171173837803021222[41] = 0.0;
   out_3171173837803021222[42] = 0.0;
   out_3171173837803021222[43] = 0.0;
   out_3171173837803021222[44] = 0.0;
   out_3171173837803021222[45] = 0.0;
   out_3171173837803021222[46] = 0.0;
   out_3171173837803021222[47] = 0.0;
   out_3171173837803021222[48] = 0.0;
   out_3171173837803021222[49] = 0.0;
   out_3171173837803021222[50] = 0.0;
   out_3171173837803021222[51] = 0.0;
   out_3171173837803021222[52] = 0.0;
   out_3171173837803021222[53] = 0.0;
   out_3171173837803021222[54] = 0.0;
   out_3171173837803021222[55] = 0.0;
   out_3171173837803021222[56] = 0.0;
   out_3171173837803021222[57] = 1.0;
   out_3171173837803021222[58] = 0.0;
   out_3171173837803021222[59] = 0.0;
   out_3171173837803021222[60] = 0.0;
   out_3171173837803021222[61] = 0.0;
   out_3171173837803021222[62] = 0.0;
   out_3171173837803021222[63] = 0.0;
   out_3171173837803021222[64] = 0.0;
   out_3171173837803021222[65] = 0.0;
   out_3171173837803021222[66] = 0.0;
   out_3171173837803021222[67] = 0.0;
   out_3171173837803021222[68] = 0.0;
   out_3171173837803021222[69] = 0.0;
   out_3171173837803021222[70] = 0.0;
   out_3171173837803021222[71] = 0.0;
   out_3171173837803021222[72] = 0.0;
   out_3171173837803021222[73] = 0.0;
   out_3171173837803021222[74] = 0.0;
   out_3171173837803021222[75] = 0.0;
   out_3171173837803021222[76] = 1.0;
   out_3171173837803021222[77] = 0.0;
   out_3171173837803021222[78] = 0.0;
   out_3171173837803021222[79] = 0.0;
   out_3171173837803021222[80] = 0.0;
   out_3171173837803021222[81] = 0.0;
   out_3171173837803021222[82] = 0.0;
   out_3171173837803021222[83] = 0.0;
   out_3171173837803021222[84] = 0.0;
   out_3171173837803021222[85] = 0.0;
   out_3171173837803021222[86] = 0.0;
   out_3171173837803021222[87] = 0.0;
   out_3171173837803021222[88] = 0.0;
   out_3171173837803021222[89] = 0.0;
   out_3171173837803021222[90] = 0.0;
   out_3171173837803021222[91] = 0.0;
   out_3171173837803021222[92] = 0.0;
   out_3171173837803021222[93] = 0.0;
   out_3171173837803021222[94] = 0.0;
   out_3171173837803021222[95] = 1.0;
   out_3171173837803021222[96] = 0.0;
   out_3171173837803021222[97] = 0.0;
   out_3171173837803021222[98] = 0.0;
   out_3171173837803021222[99] = 0.0;
   out_3171173837803021222[100] = 0.0;
   out_3171173837803021222[101] = 0.0;
   out_3171173837803021222[102] = 0.0;
   out_3171173837803021222[103] = 0.0;
   out_3171173837803021222[104] = 0.0;
   out_3171173837803021222[105] = 0.0;
   out_3171173837803021222[106] = 0.0;
   out_3171173837803021222[107] = 0.0;
   out_3171173837803021222[108] = 0.0;
   out_3171173837803021222[109] = 0.0;
   out_3171173837803021222[110] = 0.0;
   out_3171173837803021222[111] = 0.0;
   out_3171173837803021222[112] = 0.0;
   out_3171173837803021222[113] = 0.0;
   out_3171173837803021222[114] = 1.0;
   out_3171173837803021222[115] = 0.0;
   out_3171173837803021222[116] = 0.0;
   out_3171173837803021222[117] = 0.0;
   out_3171173837803021222[118] = 0.0;
   out_3171173837803021222[119] = 0.0;
   out_3171173837803021222[120] = 0.0;
   out_3171173837803021222[121] = 0.0;
   out_3171173837803021222[122] = 0.0;
   out_3171173837803021222[123] = 0.0;
   out_3171173837803021222[124] = 0.0;
   out_3171173837803021222[125] = 0.0;
   out_3171173837803021222[126] = 0.0;
   out_3171173837803021222[127] = 0.0;
   out_3171173837803021222[128] = 0.0;
   out_3171173837803021222[129] = 0.0;
   out_3171173837803021222[130] = 0.0;
   out_3171173837803021222[131] = 0.0;
   out_3171173837803021222[132] = 0.0;
   out_3171173837803021222[133] = 1.0;
   out_3171173837803021222[134] = 0.0;
   out_3171173837803021222[135] = 0.0;
   out_3171173837803021222[136] = 0.0;
   out_3171173837803021222[137] = 0.0;
   out_3171173837803021222[138] = 0.0;
   out_3171173837803021222[139] = 0.0;
   out_3171173837803021222[140] = 0.0;
   out_3171173837803021222[141] = 0.0;
   out_3171173837803021222[142] = 0.0;
   out_3171173837803021222[143] = 0.0;
   out_3171173837803021222[144] = 0.0;
   out_3171173837803021222[145] = 0.0;
   out_3171173837803021222[146] = 0.0;
   out_3171173837803021222[147] = 0.0;
   out_3171173837803021222[148] = 0.0;
   out_3171173837803021222[149] = 0.0;
   out_3171173837803021222[150] = 0.0;
   out_3171173837803021222[151] = 0.0;
   out_3171173837803021222[152] = 1.0;
   out_3171173837803021222[153] = 0.0;
   out_3171173837803021222[154] = 0.0;
   out_3171173837803021222[155] = 0.0;
   out_3171173837803021222[156] = 0.0;
   out_3171173837803021222[157] = 0.0;
   out_3171173837803021222[158] = 0.0;
   out_3171173837803021222[159] = 0.0;
   out_3171173837803021222[160] = 0.0;
   out_3171173837803021222[161] = 0.0;
   out_3171173837803021222[162] = 0.0;
   out_3171173837803021222[163] = 0.0;
   out_3171173837803021222[164] = 0.0;
   out_3171173837803021222[165] = 0.0;
   out_3171173837803021222[166] = 0.0;
   out_3171173837803021222[167] = 0.0;
   out_3171173837803021222[168] = 0.0;
   out_3171173837803021222[169] = 0.0;
   out_3171173837803021222[170] = 0.0;
   out_3171173837803021222[171] = 1.0;
   out_3171173837803021222[172] = 0.0;
   out_3171173837803021222[173] = 0.0;
   out_3171173837803021222[174] = 0.0;
   out_3171173837803021222[175] = 0.0;
   out_3171173837803021222[176] = 0.0;
   out_3171173837803021222[177] = 0.0;
   out_3171173837803021222[178] = 0.0;
   out_3171173837803021222[179] = 0.0;
   out_3171173837803021222[180] = 0.0;
   out_3171173837803021222[181] = 0.0;
   out_3171173837803021222[182] = 0.0;
   out_3171173837803021222[183] = 0.0;
   out_3171173837803021222[184] = 0.0;
   out_3171173837803021222[185] = 0.0;
   out_3171173837803021222[186] = 0.0;
   out_3171173837803021222[187] = 0.0;
   out_3171173837803021222[188] = 0.0;
   out_3171173837803021222[189] = 0.0;
   out_3171173837803021222[190] = 1.0;
   out_3171173837803021222[191] = 0.0;
   out_3171173837803021222[192] = 0.0;
   out_3171173837803021222[193] = 0.0;
   out_3171173837803021222[194] = 0.0;
   out_3171173837803021222[195] = 0.0;
   out_3171173837803021222[196] = 0.0;
   out_3171173837803021222[197] = 0.0;
   out_3171173837803021222[198] = 0.0;
   out_3171173837803021222[199] = 0.0;
   out_3171173837803021222[200] = 0.0;
   out_3171173837803021222[201] = 0.0;
   out_3171173837803021222[202] = 0.0;
   out_3171173837803021222[203] = 0.0;
   out_3171173837803021222[204] = 0.0;
   out_3171173837803021222[205] = 0.0;
   out_3171173837803021222[206] = 0.0;
   out_3171173837803021222[207] = 0.0;
   out_3171173837803021222[208] = 0.0;
   out_3171173837803021222[209] = 1.0;
   out_3171173837803021222[210] = 0.0;
   out_3171173837803021222[211] = 0.0;
   out_3171173837803021222[212] = 0.0;
   out_3171173837803021222[213] = 0.0;
   out_3171173837803021222[214] = 0.0;
   out_3171173837803021222[215] = 0.0;
   out_3171173837803021222[216] = 0.0;
   out_3171173837803021222[217] = 0.0;
   out_3171173837803021222[218] = 0.0;
   out_3171173837803021222[219] = 0.0;
   out_3171173837803021222[220] = 0.0;
   out_3171173837803021222[221] = 0.0;
   out_3171173837803021222[222] = 0.0;
   out_3171173837803021222[223] = 0.0;
   out_3171173837803021222[224] = 0.0;
   out_3171173837803021222[225] = 0.0;
   out_3171173837803021222[226] = 0.0;
   out_3171173837803021222[227] = 0.0;
   out_3171173837803021222[228] = 1.0;
   out_3171173837803021222[229] = 0.0;
   out_3171173837803021222[230] = 0.0;
   out_3171173837803021222[231] = 0.0;
   out_3171173837803021222[232] = 0.0;
   out_3171173837803021222[233] = 0.0;
   out_3171173837803021222[234] = 0.0;
   out_3171173837803021222[235] = 0.0;
   out_3171173837803021222[236] = 0.0;
   out_3171173837803021222[237] = 0.0;
   out_3171173837803021222[238] = 0.0;
   out_3171173837803021222[239] = 0.0;
   out_3171173837803021222[240] = 0.0;
   out_3171173837803021222[241] = 0.0;
   out_3171173837803021222[242] = 0.0;
   out_3171173837803021222[243] = 0.0;
   out_3171173837803021222[244] = 0.0;
   out_3171173837803021222[245] = 0.0;
   out_3171173837803021222[246] = 0.0;
   out_3171173837803021222[247] = 1.0;
   out_3171173837803021222[248] = 0.0;
   out_3171173837803021222[249] = 0.0;
   out_3171173837803021222[250] = 0.0;
   out_3171173837803021222[251] = 0.0;
   out_3171173837803021222[252] = 0.0;
   out_3171173837803021222[253] = 0.0;
   out_3171173837803021222[254] = 0.0;
   out_3171173837803021222[255] = 0.0;
   out_3171173837803021222[256] = 0.0;
   out_3171173837803021222[257] = 0.0;
   out_3171173837803021222[258] = 0.0;
   out_3171173837803021222[259] = 0.0;
   out_3171173837803021222[260] = 0.0;
   out_3171173837803021222[261] = 0.0;
   out_3171173837803021222[262] = 0.0;
   out_3171173837803021222[263] = 0.0;
   out_3171173837803021222[264] = 0.0;
   out_3171173837803021222[265] = 0.0;
   out_3171173837803021222[266] = 1.0;
   out_3171173837803021222[267] = 0.0;
   out_3171173837803021222[268] = 0.0;
   out_3171173837803021222[269] = 0.0;
   out_3171173837803021222[270] = 0.0;
   out_3171173837803021222[271] = 0.0;
   out_3171173837803021222[272] = 0.0;
   out_3171173837803021222[273] = 0.0;
   out_3171173837803021222[274] = 0.0;
   out_3171173837803021222[275] = 0.0;
   out_3171173837803021222[276] = 0.0;
   out_3171173837803021222[277] = 0.0;
   out_3171173837803021222[278] = 0.0;
   out_3171173837803021222[279] = 0.0;
   out_3171173837803021222[280] = 0.0;
   out_3171173837803021222[281] = 0.0;
   out_3171173837803021222[282] = 0.0;
   out_3171173837803021222[283] = 0.0;
   out_3171173837803021222[284] = 0.0;
   out_3171173837803021222[285] = 1.0;
   out_3171173837803021222[286] = 0.0;
   out_3171173837803021222[287] = 0.0;
   out_3171173837803021222[288] = 0.0;
   out_3171173837803021222[289] = 0.0;
   out_3171173837803021222[290] = 0.0;
   out_3171173837803021222[291] = 0.0;
   out_3171173837803021222[292] = 0.0;
   out_3171173837803021222[293] = 0.0;
   out_3171173837803021222[294] = 0.0;
   out_3171173837803021222[295] = 0.0;
   out_3171173837803021222[296] = 0.0;
   out_3171173837803021222[297] = 0.0;
   out_3171173837803021222[298] = 0.0;
   out_3171173837803021222[299] = 0.0;
   out_3171173837803021222[300] = 0.0;
   out_3171173837803021222[301] = 0.0;
   out_3171173837803021222[302] = 0.0;
   out_3171173837803021222[303] = 0.0;
   out_3171173837803021222[304] = 1.0;
   out_3171173837803021222[305] = 0.0;
   out_3171173837803021222[306] = 0.0;
   out_3171173837803021222[307] = 0.0;
   out_3171173837803021222[308] = 0.0;
   out_3171173837803021222[309] = 0.0;
   out_3171173837803021222[310] = 0.0;
   out_3171173837803021222[311] = 0.0;
   out_3171173837803021222[312] = 0.0;
   out_3171173837803021222[313] = 0.0;
   out_3171173837803021222[314] = 0.0;
   out_3171173837803021222[315] = 0.0;
   out_3171173837803021222[316] = 0.0;
   out_3171173837803021222[317] = 0.0;
   out_3171173837803021222[318] = 0.0;
   out_3171173837803021222[319] = 0.0;
   out_3171173837803021222[320] = 0.0;
   out_3171173837803021222[321] = 0.0;
   out_3171173837803021222[322] = 0.0;
   out_3171173837803021222[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6959177262228455978) {
   out_6959177262228455978[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6959177262228455978[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6959177262228455978[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6959177262228455978[3] = dt*state[12] + state[3];
   out_6959177262228455978[4] = dt*state[13] + state[4];
   out_6959177262228455978[5] = dt*state[14] + state[5];
   out_6959177262228455978[6] = state[6];
   out_6959177262228455978[7] = state[7];
   out_6959177262228455978[8] = state[8];
   out_6959177262228455978[9] = state[9];
   out_6959177262228455978[10] = state[10];
   out_6959177262228455978[11] = state[11];
   out_6959177262228455978[12] = state[12];
   out_6959177262228455978[13] = state[13];
   out_6959177262228455978[14] = state[14];
   out_6959177262228455978[15] = state[15];
   out_6959177262228455978[16] = state[16];
   out_6959177262228455978[17] = state[17];
}
void F_fun(double *state, double dt, double *out_134948882805359800) {
   out_134948882805359800[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_134948882805359800[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_134948882805359800[2] = 0;
   out_134948882805359800[3] = 0;
   out_134948882805359800[4] = 0;
   out_134948882805359800[5] = 0;
   out_134948882805359800[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_134948882805359800[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_134948882805359800[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_134948882805359800[9] = 0;
   out_134948882805359800[10] = 0;
   out_134948882805359800[11] = 0;
   out_134948882805359800[12] = 0;
   out_134948882805359800[13] = 0;
   out_134948882805359800[14] = 0;
   out_134948882805359800[15] = 0;
   out_134948882805359800[16] = 0;
   out_134948882805359800[17] = 0;
   out_134948882805359800[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_134948882805359800[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_134948882805359800[20] = 0;
   out_134948882805359800[21] = 0;
   out_134948882805359800[22] = 0;
   out_134948882805359800[23] = 0;
   out_134948882805359800[24] = 0;
   out_134948882805359800[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_134948882805359800[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_134948882805359800[27] = 0;
   out_134948882805359800[28] = 0;
   out_134948882805359800[29] = 0;
   out_134948882805359800[30] = 0;
   out_134948882805359800[31] = 0;
   out_134948882805359800[32] = 0;
   out_134948882805359800[33] = 0;
   out_134948882805359800[34] = 0;
   out_134948882805359800[35] = 0;
   out_134948882805359800[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_134948882805359800[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_134948882805359800[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_134948882805359800[39] = 0;
   out_134948882805359800[40] = 0;
   out_134948882805359800[41] = 0;
   out_134948882805359800[42] = 0;
   out_134948882805359800[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_134948882805359800[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_134948882805359800[45] = 0;
   out_134948882805359800[46] = 0;
   out_134948882805359800[47] = 0;
   out_134948882805359800[48] = 0;
   out_134948882805359800[49] = 0;
   out_134948882805359800[50] = 0;
   out_134948882805359800[51] = 0;
   out_134948882805359800[52] = 0;
   out_134948882805359800[53] = 0;
   out_134948882805359800[54] = 0;
   out_134948882805359800[55] = 0;
   out_134948882805359800[56] = 0;
   out_134948882805359800[57] = 1;
   out_134948882805359800[58] = 0;
   out_134948882805359800[59] = 0;
   out_134948882805359800[60] = 0;
   out_134948882805359800[61] = 0;
   out_134948882805359800[62] = 0;
   out_134948882805359800[63] = 0;
   out_134948882805359800[64] = 0;
   out_134948882805359800[65] = 0;
   out_134948882805359800[66] = dt;
   out_134948882805359800[67] = 0;
   out_134948882805359800[68] = 0;
   out_134948882805359800[69] = 0;
   out_134948882805359800[70] = 0;
   out_134948882805359800[71] = 0;
   out_134948882805359800[72] = 0;
   out_134948882805359800[73] = 0;
   out_134948882805359800[74] = 0;
   out_134948882805359800[75] = 0;
   out_134948882805359800[76] = 1;
   out_134948882805359800[77] = 0;
   out_134948882805359800[78] = 0;
   out_134948882805359800[79] = 0;
   out_134948882805359800[80] = 0;
   out_134948882805359800[81] = 0;
   out_134948882805359800[82] = 0;
   out_134948882805359800[83] = 0;
   out_134948882805359800[84] = 0;
   out_134948882805359800[85] = dt;
   out_134948882805359800[86] = 0;
   out_134948882805359800[87] = 0;
   out_134948882805359800[88] = 0;
   out_134948882805359800[89] = 0;
   out_134948882805359800[90] = 0;
   out_134948882805359800[91] = 0;
   out_134948882805359800[92] = 0;
   out_134948882805359800[93] = 0;
   out_134948882805359800[94] = 0;
   out_134948882805359800[95] = 1;
   out_134948882805359800[96] = 0;
   out_134948882805359800[97] = 0;
   out_134948882805359800[98] = 0;
   out_134948882805359800[99] = 0;
   out_134948882805359800[100] = 0;
   out_134948882805359800[101] = 0;
   out_134948882805359800[102] = 0;
   out_134948882805359800[103] = 0;
   out_134948882805359800[104] = dt;
   out_134948882805359800[105] = 0;
   out_134948882805359800[106] = 0;
   out_134948882805359800[107] = 0;
   out_134948882805359800[108] = 0;
   out_134948882805359800[109] = 0;
   out_134948882805359800[110] = 0;
   out_134948882805359800[111] = 0;
   out_134948882805359800[112] = 0;
   out_134948882805359800[113] = 0;
   out_134948882805359800[114] = 1;
   out_134948882805359800[115] = 0;
   out_134948882805359800[116] = 0;
   out_134948882805359800[117] = 0;
   out_134948882805359800[118] = 0;
   out_134948882805359800[119] = 0;
   out_134948882805359800[120] = 0;
   out_134948882805359800[121] = 0;
   out_134948882805359800[122] = 0;
   out_134948882805359800[123] = 0;
   out_134948882805359800[124] = 0;
   out_134948882805359800[125] = 0;
   out_134948882805359800[126] = 0;
   out_134948882805359800[127] = 0;
   out_134948882805359800[128] = 0;
   out_134948882805359800[129] = 0;
   out_134948882805359800[130] = 0;
   out_134948882805359800[131] = 0;
   out_134948882805359800[132] = 0;
   out_134948882805359800[133] = 1;
   out_134948882805359800[134] = 0;
   out_134948882805359800[135] = 0;
   out_134948882805359800[136] = 0;
   out_134948882805359800[137] = 0;
   out_134948882805359800[138] = 0;
   out_134948882805359800[139] = 0;
   out_134948882805359800[140] = 0;
   out_134948882805359800[141] = 0;
   out_134948882805359800[142] = 0;
   out_134948882805359800[143] = 0;
   out_134948882805359800[144] = 0;
   out_134948882805359800[145] = 0;
   out_134948882805359800[146] = 0;
   out_134948882805359800[147] = 0;
   out_134948882805359800[148] = 0;
   out_134948882805359800[149] = 0;
   out_134948882805359800[150] = 0;
   out_134948882805359800[151] = 0;
   out_134948882805359800[152] = 1;
   out_134948882805359800[153] = 0;
   out_134948882805359800[154] = 0;
   out_134948882805359800[155] = 0;
   out_134948882805359800[156] = 0;
   out_134948882805359800[157] = 0;
   out_134948882805359800[158] = 0;
   out_134948882805359800[159] = 0;
   out_134948882805359800[160] = 0;
   out_134948882805359800[161] = 0;
   out_134948882805359800[162] = 0;
   out_134948882805359800[163] = 0;
   out_134948882805359800[164] = 0;
   out_134948882805359800[165] = 0;
   out_134948882805359800[166] = 0;
   out_134948882805359800[167] = 0;
   out_134948882805359800[168] = 0;
   out_134948882805359800[169] = 0;
   out_134948882805359800[170] = 0;
   out_134948882805359800[171] = 1;
   out_134948882805359800[172] = 0;
   out_134948882805359800[173] = 0;
   out_134948882805359800[174] = 0;
   out_134948882805359800[175] = 0;
   out_134948882805359800[176] = 0;
   out_134948882805359800[177] = 0;
   out_134948882805359800[178] = 0;
   out_134948882805359800[179] = 0;
   out_134948882805359800[180] = 0;
   out_134948882805359800[181] = 0;
   out_134948882805359800[182] = 0;
   out_134948882805359800[183] = 0;
   out_134948882805359800[184] = 0;
   out_134948882805359800[185] = 0;
   out_134948882805359800[186] = 0;
   out_134948882805359800[187] = 0;
   out_134948882805359800[188] = 0;
   out_134948882805359800[189] = 0;
   out_134948882805359800[190] = 1;
   out_134948882805359800[191] = 0;
   out_134948882805359800[192] = 0;
   out_134948882805359800[193] = 0;
   out_134948882805359800[194] = 0;
   out_134948882805359800[195] = 0;
   out_134948882805359800[196] = 0;
   out_134948882805359800[197] = 0;
   out_134948882805359800[198] = 0;
   out_134948882805359800[199] = 0;
   out_134948882805359800[200] = 0;
   out_134948882805359800[201] = 0;
   out_134948882805359800[202] = 0;
   out_134948882805359800[203] = 0;
   out_134948882805359800[204] = 0;
   out_134948882805359800[205] = 0;
   out_134948882805359800[206] = 0;
   out_134948882805359800[207] = 0;
   out_134948882805359800[208] = 0;
   out_134948882805359800[209] = 1;
   out_134948882805359800[210] = 0;
   out_134948882805359800[211] = 0;
   out_134948882805359800[212] = 0;
   out_134948882805359800[213] = 0;
   out_134948882805359800[214] = 0;
   out_134948882805359800[215] = 0;
   out_134948882805359800[216] = 0;
   out_134948882805359800[217] = 0;
   out_134948882805359800[218] = 0;
   out_134948882805359800[219] = 0;
   out_134948882805359800[220] = 0;
   out_134948882805359800[221] = 0;
   out_134948882805359800[222] = 0;
   out_134948882805359800[223] = 0;
   out_134948882805359800[224] = 0;
   out_134948882805359800[225] = 0;
   out_134948882805359800[226] = 0;
   out_134948882805359800[227] = 0;
   out_134948882805359800[228] = 1;
   out_134948882805359800[229] = 0;
   out_134948882805359800[230] = 0;
   out_134948882805359800[231] = 0;
   out_134948882805359800[232] = 0;
   out_134948882805359800[233] = 0;
   out_134948882805359800[234] = 0;
   out_134948882805359800[235] = 0;
   out_134948882805359800[236] = 0;
   out_134948882805359800[237] = 0;
   out_134948882805359800[238] = 0;
   out_134948882805359800[239] = 0;
   out_134948882805359800[240] = 0;
   out_134948882805359800[241] = 0;
   out_134948882805359800[242] = 0;
   out_134948882805359800[243] = 0;
   out_134948882805359800[244] = 0;
   out_134948882805359800[245] = 0;
   out_134948882805359800[246] = 0;
   out_134948882805359800[247] = 1;
   out_134948882805359800[248] = 0;
   out_134948882805359800[249] = 0;
   out_134948882805359800[250] = 0;
   out_134948882805359800[251] = 0;
   out_134948882805359800[252] = 0;
   out_134948882805359800[253] = 0;
   out_134948882805359800[254] = 0;
   out_134948882805359800[255] = 0;
   out_134948882805359800[256] = 0;
   out_134948882805359800[257] = 0;
   out_134948882805359800[258] = 0;
   out_134948882805359800[259] = 0;
   out_134948882805359800[260] = 0;
   out_134948882805359800[261] = 0;
   out_134948882805359800[262] = 0;
   out_134948882805359800[263] = 0;
   out_134948882805359800[264] = 0;
   out_134948882805359800[265] = 0;
   out_134948882805359800[266] = 1;
   out_134948882805359800[267] = 0;
   out_134948882805359800[268] = 0;
   out_134948882805359800[269] = 0;
   out_134948882805359800[270] = 0;
   out_134948882805359800[271] = 0;
   out_134948882805359800[272] = 0;
   out_134948882805359800[273] = 0;
   out_134948882805359800[274] = 0;
   out_134948882805359800[275] = 0;
   out_134948882805359800[276] = 0;
   out_134948882805359800[277] = 0;
   out_134948882805359800[278] = 0;
   out_134948882805359800[279] = 0;
   out_134948882805359800[280] = 0;
   out_134948882805359800[281] = 0;
   out_134948882805359800[282] = 0;
   out_134948882805359800[283] = 0;
   out_134948882805359800[284] = 0;
   out_134948882805359800[285] = 1;
   out_134948882805359800[286] = 0;
   out_134948882805359800[287] = 0;
   out_134948882805359800[288] = 0;
   out_134948882805359800[289] = 0;
   out_134948882805359800[290] = 0;
   out_134948882805359800[291] = 0;
   out_134948882805359800[292] = 0;
   out_134948882805359800[293] = 0;
   out_134948882805359800[294] = 0;
   out_134948882805359800[295] = 0;
   out_134948882805359800[296] = 0;
   out_134948882805359800[297] = 0;
   out_134948882805359800[298] = 0;
   out_134948882805359800[299] = 0;
   out_134948882805359800[300] = 0;
   out_134948882805359800[301] = 0;
   out_134948882805359800[302] = 0;
   out_134948882805359800[303] = 0;
   out_134948882805359800[304] = 1;
   out_134948882805359800[305] = 0;
   out_134948882805359800[306] = 0;
   out_134948882805359800[307] = 0;
   out_134948882805359800[308] = 0;
   out_134948882805359800[309] = 0;
   out_134948882805359800[310] = 0;
   out_134948882805359800[311] = 0;
   out_134948882805359800[312] = 0;
   out_134948882805359800[313] = 0;
   out_134948882805359800[314] = 0;
   out_134948882805359800[315] = 0;
   out_134948882805359800[316] = 0;
   out_134948882805359800[317] = 0;
   out_134948882805359800[318] = 0;
   out_134948882805359800[319] = 0;
   out_134948882805359800[320] = 0;
   out_134948882805359800[321] = 0;
   out_134948882805359800[322] = 0;
   out_134948882805359800[323] = 1;
}
void h_4(double *state, double *unused, double *out_3067790539928171688) {
   out_3067790539928171688[0] = state[6] + state[9];
   out_3067790539928171688[1] = state[7] + state[10];
   out_3067790539928171688[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_9019255644554979943) {
   out_9019255644554979943[0] = 0;
   out_9019255644554979943[1] = 0;
   out_9019255644554979943[2] = 0;
   out_9019255644554979943[3] = 0;
   out_9019255644554979943[4] = 0;
   out_9019255644554979943[5] = 0;
   out_9019255644554979943[6] = 1;
   out_9019255644554979943[7] = 0;
   out_9019255644554979943[8] = 0;
   out_9019255644554979943[9] = 1;
   out_9019255644554979943[10] = 0;
   out_9019255644554979943[11] = 0;
   out_9019255644554979943[12] = 0;
   out_9019255644554979943[13] = 0;
   out_9019255644554979943[14] = 0;
   out_9019255644554979943[15] = 0;
   out_9019255644554979943[16] = 0;
   out_9019255644554979943[17] = 0;
   out_9019255644554979943[18] = 0;
   out_9019255644554979943[19] = 0;
   out_9019255644554979943[20] = 0;
   out_9019255644554979943[21] = 0;
   out_9019255644554979943[22] = 0;
   out_9019255644554979943[23] = 0;
   out_9019255644554979943[24] = 0;
   out_9019255644554979943[25] = 1;
   out_9019255644554979943[26] = 0;
   out_9019255644554979943[27] = 0;
   out_9019255644554979943[28] = 1;
   out_9019255644554979943[29] = 0;
   out_9019255644554979943[30] = 0;
   out_9019255644554979943[31] = 0;
   out_9019255644554979943[32] = 0;
   out_9019255644554979943[33] = 0;
   out_9019255644554979943[34] = 0;
   out_9019255644554979943[35] = 0;
   out_9019255644554979943[36] = 0;
   out_9019255644554979943[37] = 0;
   out_9019255644554979943[38] = 0;
   out_9019255644554979943[39] = 0;
   out_9019255644554979943[40] = 0;
   out_9019255644554979943[41] = 0;
   out_9019255644554979943[42] = 0;
   out_9019255644554979943[43] = 0;
   out_9019255644554979943[44] = 1;
   out_9019255644554979943[45] = 0;
   out_9019255644554979943[46] = 0;
   out_9019255644554979943[47] = 1;
   out_9019255644554979943[48] = 0;
   out_9019255644554979943[49] = 0;
   out_9019255644554979943[50] = 0;
   out_9019255644554979943[51] = 0;
   out_9019255644554979943[52] = 0;
   out_9019255644554979943[53] = 0;
}
void h_10(double *state, double *unused, double *out_5198743791020099387) {
   out_5198743791020099387[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5198743791020099387[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5198743791020099387[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6449683908913379398) {
   out_6449683908913379398[0] = 0;
   out_6449683908913379398[1] = 9.8100000000000005*cos(state[1]);
   out_6449683908913379398[2] = 0;
   out_6449683908913379398[3] = 0;
   out_6449683908913379398[4] = -state[8];
   out_6449683908913379398[5] = state[7];
   out_6449683908913379398[6] = 0;
   out_6449683908913379398[7] = state[5];
   out_6449683908913379398[8] = -state[4];
   out_6449683908913379398[9] = 0;
   out_6449683908913379398[10] = 0;
   out_6449683908913379398[11] = 0;
   out_6449683908913379398[12] = 1;
   out_6449683908913379398[13] = 0;
   out_6449683908913379398[14] = 0;
   out_6449683908913379398[15] = 1;
   out_6449683908913379398[16] = 0;
   out_6449683908913379398[17] = 0;
   out_6449683908913379398[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6449683908913379398[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6449683908913379398[20] = 0;
   out_6449683908913379398[21] = state[8];
   out_6449683908913379398[22] = 0;
   out_6449683908913379398[23] = -state[6];
   out_6449683908913379398[24] = -state[5];
   out_6449683908913379398[25] = 0;
   out_6449683908913379398[26] = state[3];
   out_6449683908913379398[27] = 0;
   out_6449683908913379398[28] = 0;
   out_6449683908913379398[29] = 0;
   out_6449683908913379398[30] = 0;
   out_6449683908913379398[31] = 1;
   out_6449683908913379398[32] = 0;
   out_6449683908913379398[33] = 0;
   out_6449683908913379398[34] = 1;
   out_6449683908913379398[35] = 0;
   out_6449683908913379398[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6449683908913379398[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6449683908913379398[38] = 0;
   out_6449683908913379398[39] = -state[7];
   out_6449683908913379398[40] = state[6];
   out_6449683908913379398[41] = 0;
   out_6449683908913379398[42] = state[4];
   out_6449683908913379398[43] = -state[3];
   out_6449683908913379398[44] = 0;
   out_6449683908913379398[45] = 0;
   out_6449683908913379398[46] = 0;
   out_6449683908913379398[47] = 0;
   out_6449683908913379398[48] = 0;
   out_6449683908913379398[49] = 0;
   out_6449683908913379398[50] = 1;
   out_6449683908913379398[51] = 0;
   out_6449683908913379398[52] = 0;
   out_6449683908913379398[53] = 1;
}
void h_13(double *state, double *unused, double *out_6772545894929858100) {
   out_6772545894929858100[0] = state[3];
   out_6772545894929858100[1] = state[4];
   out_6772545894929858100[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5806981819222647142) {
   out_5806981819222647142[0] = 0;
   out_5806981819222647142[1] = 0;
   out_5806981819222647142[2] = 0;
   out_5806981819222647142[3] = 1;
   out_5806981819222647142[4] = 0;
   out_5806981819222647142[5] = 0;
   out_5806981819222647142[6] = 0;
   out_5806981819222647142[7] = 0;
   out_5806981819222647142[8] = 0;
   out_5806981819222647142[9] = 0;
   out_5806981819222647142[10] = 0;
   out_5806981819222647142[11] = 0;
   out_5806981819222647142[12] = 0;
   out_5806981819222647142[13] = 0;
   out_5806981819222647142[14] = 0;
   out_5806981819222647142[15] = 0;
   out_5806981819222647142[16] = 0;
   out_5806981819222647142[17] = 0;
   out_5806981819222647142[18] = 0;
   out_5806981819222647142[19] = 0;
   out_5806981819222647142[20] = 0;
   out_5806981819222647142[21] = 0;
   out_5806981819222647142[22] = 1;
   out_5806981819222647142[23] = 0;
   out_5806981819222647142[24] = 0;
   out_5806981819222647142[25] = 0;
   out_5806981819222647142[26] = 0;
   out_5806981819222647142[27] = 0;
   out_5806981819222647142[28] = 0;
   out_5806981819222647142[29] = 0;
   out_5806981819222647142[30] = 0;
   out_5806981819222647142[31] = 0;
   out_5806981819222647142[32] = 0;
   out_5806981819222647142[33] = 0;
   out_5806981819222647142[34] = 0;
   out_5806981819222647142[35] = 0;
   out_5806981819222647142[36] = 0;
   out_5806981819222647142[37] = 0;
   out_5806981819222647142[38] = 0;
   out_5806981819222647142[39] = 0;
   out_5806981819222647142[40] = 0;
   out_5806981819222647142[41] = 1;
   out_5806981819222647142[42] = 0;
   out_5806981819222647142[43] = 0;
   out_5806981819222647142[44] = 0;
   out_5806981819222647142[45] = 0;
   out_5806981819222647142[46] = 0;
   out_5806981819222647142[47] = 0;
   out_5806981819222647142[48] = 0;
   out_5806981819222647142[49] = 0;
   out_5806981819222647142[50] = 0;
   out_5806981819222647142[51] = 0;
   out_5806981819222647142[52] = 0;
   out_5806981819222647142[53] = 0;
}
void h_14(double *state, double *unused, double *out_8141694329334145149) {
   out_8141694329334145149[0] = state[6];
   out_8141694329334145149[1] = state[7];
   out_8141694329334145149[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5056014788215495414) {
   out_5056014788215495414[0] = 0;
   out_5056014788215495414[1] = 0;
   out_5056014788215495414[2] = 0;
   out_5056014788215495414[3] = 0;
   out_5056014788215495414[4] = 0;
   out_5056014788215495414[5] = 0;
   out_5056014788215495414[6] = 1;
   out_5056014788215495414[7] = 0;
   out_5056014788215495414[8] = 0;
   out_5056014788215495414[9] = 0;
   out_5056014788215495414[10] = 0;
   out_5056014788215495414[11] = 0;
   out_5056014788215495414[12] = 0;
   out_5056014788215495414[13] = 0;
   out_5056014788215495414[14] = 0;
   out_5056014788215495414[15] = 0;
   out_5056014788215495414[16] = 0;
   out_5056014788215495414[17] = 0;
   out_5056014788215495414[18] = 0;
   out_5056014788215495414[19] = 0;
   out_5056014788215495414[20] = 0;
   out_5056014788215495414[21] = 0;
   out_5056014788215495414[22] = 0;
   out_5056014788215495414[23] = 0;
   out_5056014788215495414[24] = 0;
   out_5056014788215495414[25] = 1;
   out_5056014788215495414[26] = 0;
   out_5056014788215495414[27] = 0;
   out_5056014788215495414[28] = 0;
   out_5056014788215495414[29] = 0;
   out_5056014788215495414[30] = 0;
   out_5056014788215495414[31] = 0;
   out_5056014788215495414[32] = 0;
   out_5056014788215495414[33] = 0;
   out_5056014788215495414[34] = 0;
   out_5056014788215495414[35] = 0;
   out_5056014788215495414[36] = 0;
   out_5056014788215495414[37] = 0;
   out_5056014788215495414[38] = 0;
   out_5056014788215495414[39] = 0;
   out_5056014788215495414[40] = 0;
   out_5056014788215495414[41] = 0;
   out_5056014788215495414[42] = 0;
   out_5056014788215495414[43] = 0;
   out_5056014788215495414[44] = 1;
   out_5056014788215495414[45] = 0;
   out_5056014788215495414[46] = 0;
   out_5056014788215495414[47] = 0;
   out_5056014788215495414[48] = 0;
   out_5056014788215495414[49] = 0;
   out_5056014788215495414[50] = 0;
   out_5056014788215495414[51] = 0;
   out_5056014788215495414[52] = 0;
   out_5056014788215495414[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8339681123443581272) {
  err_fun(nom_x, delta_x, out_8339681123443581272);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6705168044293674932) {
  inv_err_fun(nom_x, true_x, out_6705168044293674932);
}
void pose_H_mod_fun(double *state, double *out_3171173837803021222) {
  H_mod_fun(state, out_3171173837803021222);
}
void pose_f_fun(double *state, double dt, double *out_6959177262228455978) {
  f_fun(state,  dt, out_6959177262228455978);
}
void pose_F_fun(double *state, double dt, double *out_134948882805359800) {
  F_fun(state,  dt, out_134948882805359800);
}
void pose_h_4(double *state, double *unused, double *out_3067790539928171688) {
  h_4(state, unused, out_3067790539928171688);
}
void pose_H_4(double *state, double *unused, double *out_9019255644554979943) {
  H_4(state, unused, out_9019255644554979943);
}
void pose_h_10(double *state, double *unused, double *out_5198743791020099387) {
  h_10(state, unused, out_5198743791020099387);
}
void pose_H_10(double *state, double *unused, double *out_6449683908913379398) {
  H_10(state, unused, out_6449683908913379398);
}
void pose_h_13(double *state, double *unused, double *out_6772545894929858100) {
  h_13(state, unused, out_6772545894929858100);
}
void pose_H_13(double *state, double *unused, double *out_5806981819222647142) {
  H_13(state, unused, out_5806981819222647142);
}
void pose_h_14(double *state, double *unused, double *out_8141694329334145149) {
  h_14(state, unused, out_8141694329334145149);
}
void pose_H_14(double *state, double *unused, double *out_5056014788215495414) {
  H_14(state, unused, out_5056014788215495414);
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
