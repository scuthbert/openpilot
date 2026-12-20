#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6603871954142347590) {
   out_6603871954142347590[0] = delta_x[0] + nom_x[0];
   out_6603871954142347590[1] = delta_x[1] + nom_x[1];
   out_6603871954142347590[2] = delta_x[2] + nom_x[2];
   out_6603871954142347590[3] = delta_x[3] + nom_x[3];
   out_6603871954142347590[4] = delta_x[4] + nom_x[4];
   out_6603871954142347590[5] = delta_x[5] + nom_x[5];
   out_6603871954142347590[6] = delta_x[6] + nom_x[6];
   out_6603871954142347590[7] = delta_x[7] + nom_x[7];
   out_6603871954142347590[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5231810213090106883) {
   out_5231810213090106883[0] = -nom_x[0] + true_x[0];
   out_5231810213090106883[1] = -nom_x[1] + true_x[1];
   out_5231810213090106883[2] = -nom_x[2] + true_x[2];
   out_5231810213090106883[3] = -nom_x[3] + true_x[3];
   out_5231810213090106883[4] = -nom_x[4] + true_x[4];
   out_5231810213090106883[5] = -nom_x[5] + true_x[5];
   out_5231810213090106883[6] = -nom_x[6] + true_x[6];
   out_5231810213090106883[7] = -nom_x[7] + true_x[7];
   out_5231810213090106883[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5387182762756284349) {
   out_5387182762756284349[0] = 1.0;
   out_5387182762756284349[1] = 0.0;
   out_5387182762756284349[2] = 0.0;
   out_5387182762756284349[3] = 0.0;
   out_5387182762756284349[4] = 0.0;
   out_5387182762756284349[5] = 0.0;
   out_5387182762756284349[6] = 0.0;
   out_5387182762756284349[7] = 0.0;
   out_5387182762756284349[8] = 0.0;
   out_5387182762756284349[9] = 0.0;
   out_5387182762756284349[10] = 1.0;
   out_5387182762756284349[11] = 0.0;
   out_5387182762756284349[12] = 0.0;
   out_5387182762756284349[13] = 0.0;
   out_5387182762756284349[14] = 0.0;
   out_5387182762756284349[15] = 0.0;
   out_5387182762756284349[16] = 0.0;
   out_5387182762756284349[17] = 0.0;
   out_5387182762756284349[18] = 0.0;
   out_5387182762756284349[19] = 0.0;
   out_5387182762756284349[20] = 1.0;
   out_5387182762756284349[21] = 0.0;
   out_5387182762756284349[22] = 0.0;
   out_5387182762756284349[23] = 0.0;
   out_5387182762756284349[24] = 0.0;
   out_5387182762756284349[25] = 0.0;
   out_5387182762756284349[26] = 0.0;
   out_5387182762756284349[27] = 0.0;
   out_5387182762756284349[28] = 0.0;
   out_5387182762756284349[29] = 0.0;
   out_5387182762756284349[30] = 1.0;
   out_5387182762756284349[31] = 0.0;
   out_5387182762756284349[32] = 0.0;
   out_5387182762756284349[33] = 0.0;
   out_5387182762756284349[34] = 0.0;
   out_5387182762756284349[35] = 0.0;
   out_5387182762756284349[36] = 0.0;
   out_5387182762756284349[37] = 0.0;
   out_5387182762756284349[38] = 0.0;
   out_5387182762756284349[39] = 0.0;
   out_5387182762756284349[40] = 1.0;
   out_5387182762756284349[41] = 0.0;
   out_5387182762756284349[42] = 0.0;
   out_5387182762756284349[43] = 0.0;
   out_5387182762756284349[44] = 0.0;
   out_5387182762756284349[45] = 0.0;
   out_5387182762756284349[46] = 0.0;
   out_5387182762756284349[47] = 0.0;
   out_5387182762756284349[48] = 0.0;
   out_5387182762756284349[49] = 0.0;
   out_5387182762756284349[50] = 1.0;
   out_5387182762756284349[51] = 0.0;
   out_5387182762756284349[52] = 0.0;
   out_5387182762756284349[53] = 0.0;
   out_5387182762756284349[54] = 0.0;
   out_5387182762756284349[55] = 0.0;
   out_5387182762756284349[56] = 0.0;
   out_5387182762756284349[57] = 0.0;
   out_5387182762756284349[58] = 0.0;
   out_5387182762756284349[59] = 0.0;
   out_5387182762756284349[60] = 1.0;
   out_5387182762756284349[61] = 0.0;
   out_5387182762756284349[62] = 0.0;
   out_5387182762756284349[63] = 0.0;
   out_5387182762756284349[64] = 0.0;
   out_5387182762756284349[65] = 0.0;
   out_5387182762756284349[66] = 0.0;
   out_5387182762756284349[67] = 0.0;
   out_5387182762756284349[68] = 0.0;
   out_5387182762756284349[69] = 0.0;
   out_5387182762756284349[70] = 1.0;
   out_5387182762756284349[71] = 0.0;
   out_5387182762756284349[72] = 0.0;
   out_5387182762756284349[73] = 0.0;
   out_5387182762756284349[74] = 0.0;
   out_5387182762756284349[75] = 0.0;
   out_5387182762756284349[76] = 0.0;
   out_5387182762756284349[77] = 0.0;
   out_5387182762756284349[78] = 0.0;
   out_5387182762756284349[79] = 0.0;
   out_5387182762756284349[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3537217138644757972) {
   out_3537217138644757972[0] = state[0];
   out_3537217138644757972[1] = state[1];
   out_3537217138644757972[2] = state[2];
   out_3537217138644757972[3] = state[3];
   out_3537217138644757972[4] = state[4];
   out_3537217138644757972[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3537217138644757972[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3537217138644757972[7] = state[7];
   out_3537217138644757972[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4444794376365923008) {
   out_4444794376365923008[0] = 1;
   out_4444794376365923008[1] = 0;
   out_4444794376365923008[2] = 0;
   out_4444794376365923008[3] = 0;
   out_4444794376365923008[4] = 0;
   out_4444794376365923008[5] = 0;
   out_4444794376365923008[6] = 0;
   out_4444794376365923008[7] = 0;
   out_4444794376365923008[8] = 0;
   out_4444794376365923008[9] = 0;
   out_4444794376365923008[10] = 1;
   out_4444794376365923008[11] = 0;
   out_4444794376365923008[12] = 0;
   out_4444794376365923008[13] = 0;
   out_4444794376365923008[14] = 0;
   out_4444794376365923008[15] = 0;
   out_4444794376365923008[16] = 0;
   out_4444794376365923008[17] = 0;
   out_4444794376365923008[18] = 0;
   out_4444794376365923008[19] = 0;
   out_4444794376365923008[20] = 1;
   out_4444794376365923008[21] = 0;
   out_4444794376365923008[22] = 0;
   out_4444794376365923008[23] = 0;
   out_4444794376365923008[24] = 0;
   out_4444794376365923008[25] = 0;
   out_4444794376365923008[26] = 0;
   out_4444794376365923008[27] = 0;
   out_4444794376365923008[28] = 0;
   out_4444794376365923008[29] = 0;
   out_4444794376365923008[30] = 1;
   out_4444794376365923008[31] = 0;
   out_4444794376365923008[32] = 0;
   out_4444794376365923008[33] = 0;
   out_4444794376365923008[34] = 0;
   out_4444794376365923008[35] = 0;
   out_4444794376365923008[36] = 0;
   out_4444794376365923008[37] = 0;
   out_4444794376365923008[38] = 0;
   out_4444794376365923008[39] = 0;
   out_4444794376365923008[40] = 1;
   out_4444794376365923008[41] = 0;
   out_4444794376365923008[42] = 0;
   out_4444794376365923008[43] = 0;
   out_4444794376365923008[44] = 0;
   out_4444794376365923008[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4444794376365923008[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4444794376365923008[47] = -dt*stiffness_front*state[0]/state[1];
   out_4444794376365923008[48] = -dt*stiffness_front*state[0]/state[1];
   out_4444794376365923008[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4444794376365923008[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4444794376365923008[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4444794376365923008[52] = dt*stiffness_front*state[0]/state[1];
   out_4444794376365923008[53] = -9.8100000000000005*dt;
   out_4444794376365923008[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4444794376365923008[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4444794376365923008[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4444794376365923008[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4444794376365923008[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4444794376365923008[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4444794376365923008[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4444794376365923008[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4444794376365923008[62] = 0;
   out_4444794376365923008[63] = 0;
   out_4444794376365923008[64] = 0;
   out_4444794376365923008[65] = 0;
   out_4444794376365923008[66] = 0;
   out_4444794376365923008[67] = 0;
   out_4444794376365923008[68] = 0;
   out_4444794376365923008[69] = 0;
   out_4444794376365923008[70] = 1;
   out_4444794376365923008[71] = 0;
   out_4444794376365923008[72] = 0;
   out_4444794376365923008[73] = 0;
   out_4444794376365923008[74] = 0;
   out_4444794376365923008[75] = 0;
   out_4444794376365923008[76] = 0;
   out_4444794376365923008[77] = 0;
   out_4444794376365923008[78] = 0;
   out_4444794376365923008[79] = 0;
   out_4444794376365923008[80] = 1;
}
void h_25(double *state, double *unused, double *out_802644021077015166) {
   out_802644021077015166[0] = state[6];
}
void H_25(double *state, double *unused, double *out_483490937571619509) {
   out_483490937571619509[0] = 0;
   out_483490937571619509[1] = 0;
   out_483490937571619509[2] = 0;
   out_483490937571619509[3] = 0;
   out_483490937571619509[4] = 0;
   out_483490937571619509[5] = 0;
   out_483490937571619509[6] = 1;
   out_483490937571619509[7] = 0;
   out_483490937571619509[8] = 0;
}
void h_24(double *state, double *unused, double *out_7734761337222146254) {
   out_7734761337222146254[0] = state[4];
   out_7734761337222146254[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6092080869019898592) {
   out_6092080869019898592[0] = 0;
   out_6092080869019898592[1] = 0;
   out_6092080869019898592[2] = 0;
   out_6092080869019898592[3] = 0;
   out_6092080869019898592[4] = 1;
   out_6092080869019898592[5] = 0;
   out_6092080869019898592[6] = 0;
   out_6092080869019898592[7] = 0;
   out_6092080869019898592[8] = 0;
   out_6092080869019898592[9] = 0;
   out_6092080869019898592[10] = 0;
   out_6092080869019898592[11] = 0;
   out_6092080869019898592[12] = 0;
   out_6092080869019898592[13] = 0;
   out_6092080869019898592[14] = 1;
   out_6092080869019898592[15] = 0;
   out_6092080869019898592[16] = 0;
   out_6092080869019898592[17] = 0;
}
void h_30(double *state, double *unused, double *out_6328701457628038279) {
   out_6328701457628038279[0] = state[4];
}
void H_30(double *state, double *unused, double *out_612829884714859579) {
   out_612829884714859579[0] = 0;
   out_612829884714859579[1] = 0;
   out_612829884714859579[2] = 0;
   out_612829884714859579[3] = 0;
   out_612829884714859579[4] = 1;
   out_612829884714859579[5] = 0;
   out_612829884714859579[6] = 0;
   out_612829884714859579[7] = 0;
   out_612829884714859579[8] = 0;
}
void h_26(double *state, double *unused, double *out_5385191604726375844) {
   out_5385191604726375844[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4224994256445675733) {
   out_4224994256445675733[0] = 0;
   out_4224994256445675733[1] = 0;
   out_4224994256445675733[2] = 0;
   out_4224994256445675733[3] = 0;
   out_4224994256445675733[4] = 0;
   out_4224994256445675733[5] = 0;
   out_4224994256445675733[6] = 0;
   out_4224994256445675733[7] = 1;
   out_4224994256445675733[8] = 0;
}
void h_27(double *state, double *unused, double *out_5267184210792999100) {
   out_5267184210792999100[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2787593196515284490) {
   out_2787593196515284490[0] = 0;
   out_2787593196515284490[1] = 0;
   out_2787593196515284490[2] = 0;
   out_2787593196515284490[3] = 1;
   out_2787593196515284490[4] = 0;
   out_2787593196515284490[5] = 0;
   out_2787593196515284490[6] = 0;
   out_2787593196515284490[7] = 0;
   out_2787593196515284490[8] = 0;
}
void h_29(double *state, double *unused, double *out_4041842578232701334) {
   out_4041842578232701334[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4500955923384835523) {
   out_4500955923384835523[0] = 0;
   out_4500955923384835523[1] = 1;
   out_4500955923384835523[2] = 0;
   out_4500955923384835523[3] = 0;
   out_4500955923384835523[4] = 0;
   out_4500955923384835523[5] = 0;
   out_4500955923384835523[6] = 0;
   out_4500955923384835523[7] = 0;
   out_4500955923384835523[8] = 0;
}
void h_28(double *state, double *unused, double *out_3753359201647477342) {
   out_3753359201647477342[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2537325651819509272) {
   out_2537325651819509272[0] = 1;
   out_2537325651819509272[1] = 0;
   out_2537325651819509272[2] = 0;
   out_2537325651819509272[3] = 0;
   out_2537325651819509272[4] = 0;
   out_2537325651819509272[5] = 0;
   out_2537325651819509272[6] = 0;
   out_2537325651819509272[7] = 0;
   out_2537325651819509272[8] = 0;
}
void h_31(double *state, double *unused, double *out_2505592221633172304) {
   out_2505592221633172304[0] = state[8];
}
void H_31(double *state, double *unused, double *out_452844975694659081) {
   out_452844975694659081[0] = 0;
   out_452844975694659081[1] = 0;
   out_452844975694659081[2] = 0;
   out_452844975694659081[3] = 0;
   out_452844975694659081[4] = 0;
   out_452844975694659081[5] = 0;
   out_452844975694659081[6] = 0;
   out_452844975694659081[7] = 0;
   out_452844975694659081[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6603871954142347590) {
  err_fun(nom_x, delta_x, out_6603871954142347590);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5231810213090106883) {
  inv_err_fun(nom_x, true_x, out_5231810213090106883);
}
void car_H_mod_fun(double *state, double *out_5387182762756284349) {
  H_mod_fun(state, out_5387182762756284349);
}
void car_f_fun(double *state, double dt, double *out_3537217138644757972) {
  f_fun(state,  dt, out_3537217138644757972);
}
void car_F_fun(double *state, double dt, double *out_4444794376365923008) {
  F_fun(state,  dt, out_4444794376365923008);
}
void car_h_25(double *state, double *unused, double *out_802644021077015166) {
  h_25(state, unused, out_802644021077015166);
}
void car_H_25(double *state, double *unused, double *out_483490937571619509) {
  H_25(state, unused, out_483490937571619509);
}
void car_h_24(double *state, double *unused, double *out_7734761337222146254) {
  h_24(state, unused, out_7734761337222146254);
}
void car_H_24(double *state, double *unused, double *out_6092080869019898592) {
  H_24(state, unused, out_6092080869019898592);
}
void car_h_30(double *state, double *unused, double *out_6328701457628038279) {
  h_30(state, unused, out_6328701457628038279);
}
void car_H_30(double *state, double *unused, double *out_612829884714859579) {
  H_30(state, unused, out_612829884714859579);
}
void car_h_26(double *state, double *unused, double *out_5385191604726375844) {
  h_26(state, unused, out_5385191604726375844);
}
void car_H_26(double *state, double *unused, double *out_4224994256445675733) {
  H_26(state, unused, out_4224994256445675733);
}
void car_h_27(double *state, double *unused, double *out_5267184210792999100) {
  h_27(state, unused, out_5267184210792999100);
}
void car_H_27(double *state, double *unused, double *out_2787593196515284490) {
  H_27(state, unused, out_2787593196515284490);
}
void car_h_29(double *state, double *unused, double *out_4041842578232701334) {
  h_29(state, unused, out_4041842578232701334);
}
void car_H_29(double *state, double *unused, double *out_4500955923384835523) {
  H_29(state, unused, out_4500955923384835523);
}
void car_h_28(double *state, double *unused, double *out_3753359201647477342) {
  h_28(state, unused, out_3753359201647477342);
}
void car_H_28(double *state, double *unused, double *out_2537325651819509272) {
  H_28(state, unused, out_2537325651819509272);
}
void car_h_31(double *state, double *unused, double *out_2505592221633172304) {
  h_31(state, unused, out_2505592221633172304);
}
void car_H_31(double *state, double *unused, double *out_452844975694659081) {
  H_31(state, unused, out_452844975694659081);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
