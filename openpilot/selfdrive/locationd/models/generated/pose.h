#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_688633821909308611);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5460539687089645381);
void pose_H_mod_fun(double *state, double *out_8768092405945172065);
void pose_f_fun(double *state, double dt, double *out_8822467541846381202);
void pose_F_fun(double *state, double dt, double *out_8726499743792297328);
void pose_h_4(double *state, double *unused, double *out_6802206065654156107);
void pose_H_4(double *state, double *unused, double *out_3615574020906091330);
void pose_h_10(double *state, double *unused, double *out_7205104055898306586);
void pose_H_10(double *state, double *unused, double *out_4129720774361788324);
void pose_h_13(double *state, double *unused, double *out_1888490490676929928);
void pose_H_13(double *state, double *unused, double *out_403300195573758529);
void pose_h_14(double *state, double *unused, double *out_2801919154572635834);
void pose_H_14(double *state, double *unused, double *out_347666835433393199);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}