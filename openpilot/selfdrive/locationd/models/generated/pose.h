#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8339681123443581272);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6705168044293674932);
void pose_H_mod_fun(double *state, double *out_3171173837803021222);
void pose_f_fun(double *state, double dt, double *out_6959177262228455978);
void pose_F_fun(double *state, double dt, double *out_134948882805359800);
void pose_h_4(double *state, double *unused, double *out_3067790539928171688);
void pose_H_4(double *state, double *unused, double *out_9019255644554979943);
void pose_h_10(double *state, double *unused, double *out_5198743791020099387);
void pose_H_10(double *state, double *unused, double *out_6449683908913379398);
void pose_h_13(double *state, double *unused, double *out_6772545894929858100);
void pose_H_13(double *state, double *unused, double *out_5806981819222647142);
void pose_h_14(double *state, double *unused, double *out_8141694329334145149);
void pose_H_14(double *state, double *unused, double *out_5056014788215495414);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}