#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_6603871954142347590);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5231810213090106883);
void car_H_mod_fun(double *state, double *out_5387182762756284349);
void car_f_fun(double *state, double dt, double *out_3537217138644757972);
void car_F_fun(double *state, double dt, double *out_4444794376365923008);
void car_h_25(double *state, double *unused, double *out_802644021077015166);
void car_H_25(double *state, double *unused, double *out_483490937571619509);
void car_h_24(double *state, double *unused, double *out_7734761337222146254);
void car_H_24(double *state, double *unused, double *out_6092080869019898592);
void car_h_30(double *state, double *unused, double *out_6328701457628038279);
void car_H_30(double *state, double *unused, double *out_612829884714859579);
void car_h_26(double *state, double *unused, double *out_5385191604726375844);
void car_H_26(double *state, double *unused, double *out_4224994256445675733);
void car_h_27(double *state, double *unused, double *out_5267184210792999100);
void car_H_27(double *state, double *unused, double *out_2787593196515284490);
void car_h_29(double *state, double *unused, double *out_4041842578232701334);
void car_H_29(double *state, double *unused, double *out_4500955923384835523);
void car_h_28(double *state, double *unused, double *out_3753359201647477342);
void car_H_28(double *state, double *unused, double *out_2537325651819509272);
void car_h_31(double *state, double *unused, double *out_2505592221633172304);
void car_H_31(double *state, double *unused, double *out_452844975694659081);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}