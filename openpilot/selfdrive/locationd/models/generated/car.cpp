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
void err_fun(double *nom_x, double *delta_x, double *out_4190117623554167175) {
   out_4190117623554167175[0] = delta_x[0] + nom_x[0];
   out_4190117623554167175[1] = delta_x[1] + nom_x[1];
   out_4190117623554167175[2] = delta_x[2] + nom_x[2];
   out_4190117623554167175[3] = delta_x[3] + nom_x[3];
   out_4190117623554167175[4] = delta_x[4] + nom_x[4];
   out_4190117623554167175[5] = delta_x[5] + nom_x[5];
   out_4190117623554167175[6] = delta_x[6] + nom_x[6];
   out_4190117623554167175[7] = delta_x[7] + nom_x[7];
   out_4190117623554167175[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6671807561464688398) {
   out_6671807561464688398[0] = -nom_x[0] + true_x[0];
   out_6671807561464688398[1] = -nom_x[1] + true_x[1];
   out_6671807561464688398[2] = -nom_x[2] + true_x[2];
   out_6671807561464688398[3] = -nom_x[3] + true_x[3];
   out_6671807561464688398[4] = -nom_x[4] + true_x[4];
   out_6671807561464688398[5] = -nom_x[5] + true_x[5];
   out_6671807561464688398[6] = -nom_x[6] + true_x[6];
   out_6671807561464688398[7] = -nom_x[7] + true_x[7];
   out_6671807561464688398[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7215460778505531791) {
   out_7215460778505531791[0] = 1.0;
   out_7215460778505531791[1] = 0.0;
   out_7215460778505531791[2] = 0.0;
   out_7215460778505531791[3] = 0.0;
   out_7215460778505531791[4] = 0.0;
   out_7215460778505531791[5] = 0.0;
   out_7215460778505531791[6] = 0.0;
   out_7215460778505531791[7] = 0.0;
   out_7215460778505531791[8] = 0.0;
   out_7215460778505531791[9] = 0.0;
   out_7215460778505531791[10] = 1.0;
   out_7215460778505531791[11] = 0.0;
   out_7215460778505531791[12] = 0.0;
   out_7215460778505531791[13] = 0.0;
   out_7215460778505531791[14] = 0.0;
   out_7215460778505531791[15] = 0.0;
   out_7215460778505531791[16] = 0.0;
   out_7215460778505531791[17] = 0.0;
   out_7215460778505531791[18] = 0.0;
   out_7215460778505531791[19] = 0.0;
   out_7215460778505531791[20] = 1.0;
   out_7215460778505531791[21] = 0.0;
   out_7215460778505531791[22] = 0.0;
   out_7215460778505531791[23] = 0.0;
   out_7215460778505531791[24] = 0.0;
   out_7215460778505531791[25] = 0.0;
   out_7215460778505531791[26] = 0.0;
   out_7215460778505531791[27] = 0.0;
   out_7215460778505531791[28] = 0.0;
   out_7215460778505531791[29] = 0.0;
   out_7215460778505531791[30] = 1.0;
   out_7215460778505531791[31] = 0.0;
   out_7215460778505531791[32] = 0.0;
   out_7215460778505531791[33] = 0.0;
   out_7215460778505531791[34] = 0.0;
   out_7215460778505531791[35] = 0.0;
   out_7215460778505531791[36] = 0.0;
   out_7215460778505531791[37] = 0.0;
   out_7215460778505531791[38] = 0.0;
   out_7215460778505531791[39] = 0.0;
   out_7215460778505531791[40] = 1.0;
   out_7215460778505531791[41] = 0.0;
   out_7215460778505531791[42] = 0.0;
   out_7215460778505531791[43] = 0.0;
   out_7215460778505531791[44] = 0.0;
   out_7215460778505531791[45] = 0.0;
   out_7215460778505531791[46] = 0.0;
   out_7215460778505531791[47] = 0.0;
   out_7215460778505531791[48] = 0.0;
   out_7215460778505531791[49] = 0.0;
   out_7215460778505531791[50] = 1.0;
   out_7215460778505531791[51] = 0.0;
   out_7215460778505531791[52] = 0.0;
   out_7215460778505531791[53] = 0.0;
   out_7215460778505531791[54] = 0.0;
   out_7215460778505531791[55] = 0.0;
   out_7215460778505531791[56] = 0.0;
   out_7215460778505531791[57] = 0.0;
   out_7215460778505531791[58] = 0.0;
   out_7215460778505531791[59] = 0.0;
   out_7215460778505531791[60] = 1.0;
   out_7215460778505531791[61] = 0.0;
   out_7215460778505531791[62] = 0.0;
   out_7215460778505531791[63] = 0.0;
   out_7215460778505531791[64] = 0.0;
   out_7215460778505531791[65] = 0.0;
   out_7215460778505531791[66] = 0.0;
   out_7215460778505531791[67] = 0.0;
   out_7215460778505531791[68] = 0.0;
   out_7215460778505531791[69] = 0.0;
   out_7215460778505531791[70] = 1.0;
   out_7215460778505531791[71] = 0.0;
   out_7215460778505531791[72] = 0.0;
   out_7215460778505531791[73] = 0.0;
   out_7215460778505531791[74] = 0.0;
   out_7215460778505531791[75] = 0.0;
   out_7215460778505531791[76] = 0.0;
   out_7215460778505531791[77] = 0.0;
   out_7215460778505531791[78] = 0.0;
   out_7215460778505531791[79] = 0.0;
   out_7215460778505531791[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3480006298539110270) {
   out_3480006298539110270[0] = state[0];
   out_3480006298539110270[1] = state[1];
   out_3480006298539110270[2] = state[2];
   out_3480006298539110270[3] = state[3];
   out_3480006298539110270[4] = state[4];
   out_3480006298539110270[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3480006298539110270[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3480006298539110270[7] = state[7];
   out_3480006298539110270[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7442586013440587382) {
   out_7442586013440587382[0] = 1;
   out_7442586013440587382[1] = 0;
   out_7442586013440587382[2] = 0;
   out_7442586013440587382[3] = 0;
   out_7442586013440587382[4] = 0;
   out_7442586013440587382[5] = 0;
   out_7442586013440587382[6] = 0;
   out_7442586013440587382[7] = 0;
   out_7442586013440587382[8] = 0;
   out_7442586013440587382[9] = 0;
   out_7442586013440587382[10] = 1;
   out_7442586013440587382[11] = 0;
   out_7442586013440587382[12] = 0;
   out_7442586013440587382[13] = 0;
   out_7442586013440587382[14] = 0;
   out_7442586013440587382[15] = 0;
   out_7442586013440587382[16] = 0;
   out_7442586013440587382[17] = 0;
   out_7442586013440587382[18] = 0;
   out_7442586013440587382[19] = 0;
   out_7442586013440587382[20] = 1;
   out_7442586013440587382[21] = 0;
   out_7442586013440587382[22] = 0;
   out_7442586013440587382[23] = 0;
   out_7442586013440587382[24] = 0;
   out_7442586013440587382[25] = 0;
   out_7442586013440587382[26] = 0;
   out_7442586013440587382[27] = 0;
   out_7442586013440587382[28] = 0;
   out_7442586013440587382[29] = 0;
   out_7442586013440587382[30] = 1;
   out_7442586013440587382[31] = 0;
   out_7442586013440587382[32] = 0;
   out_7442586013440587382[33] = 0;
   out_7442586013440587382[34] = 0;
   out_7442586013440587382[35] = 0;
   out_7442586013440587382[36] = 0;
   out_7442586013440587382[37] = 0;
   out_7442586013440587382[38] = 0;
   out_7442586013440587382[39] = 0;
   out_7442586013440587382[40] = 1;
   out_7442586013440587382[41] = 0;
   out_7442586013440587382[42] = 0;
   out_7442586013440587382[43] = 0;
   out_7442586013440587382[44] = 0;
   out_7442586013440587382[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7442586013440587382[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7442586013440587382[47] = -dt*stiffness_front*state[0]/state[1];
   out_7442586013440587382[48] = -dt*stiffness_front*state[0]/state[1];
   out_7442586013440587382[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7442586013440587382[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7442586013440587382[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7442586013440587382[52] = dt*stiffness_front*state[0]/state[1];
   out_7442586013440587382[53] = -9.8100000000000005*dt;
   out_7442586013440587382[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7442586013440587382[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7442586013440587382[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7442586013440587382[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7442586013440587382[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7442586013440587382[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7442586013440587382[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7442586013440587382[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7442586013440587382[62] = 0;
   out_7442586013440587382[63] = 0;
   out_7442586013440587382[64] = 0;
   out_7442586013440587382[65] = 0;
   out_7442586013440587382[66] = 0;
   out_7442586013440587382[67] = 0;
   out_7442586013440587382[68] = 0;
   out_7442586013440587382[69] = 0;
   out_7442586013440587382[70] = 1;
   out_7442586013440587382[71] = 0;
   out_7442586013440587382[72] = 0;
   out_7442586013440587382[73] = 0;
   out_7442586013440587382[74] = 0;
   out_7442586013440587382[75] = 0;
   out_7442586013440587382[76] = 0;
   out_7442586013440587382[77] = 0;
   out_7442586013440587382[78] = 0;
   out_7442586013440587382[79] = 0;
   out_7442586013440587382[80] = 1;
}
void h_25(double *state, double *unused, double *out_6861057988978999107) {
   out_6861057988978999107[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2038095069291782588) {
   out_2038095069291782588[0] = 0;
   out_2038095069291782588[1] = 0;
   out_2038095069291782588[2] = 0;
   out_2038095069291782588[3] = 0;
   out_2038095069291782588[4] = 0;
   out_2038095069291782588[5] = 0;
   out_2038095069291782588[6] = 1;
   out_2038095069291782588[7] = 0;
   out_2038095069291782588[8] = 0;
}
void h_24(double *state, double *unused, double *out_6668607241759996229) {
   out_6668607241759996229[0] = state[4];
   out_6668607241759996229[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4263802853270651150) {
   out_4263802853270651150[0] = 0;
   out_4263802853270651150[1] = 0;
   out_4263802853270651150[2] = 0;
   out_4263802853270651150[3] = 0;
   out_4263802853270651150[4] = 1;
   out_4263802853270651150[5] = 0;
   out_4263802853270651150[6] = 0;
   out_4263802853270651150[7] = 0;
   out_4263802853270651150[8] = 0;
   out_4263802853270651150[9] = 0;
   out_4263802853270651150[10] = 0;
   out_4263802853270651150[11] = 0;
   out_4263802853270651150[12] = 0;
   out_4263802853270651150[13] = 0;
   out_4263802853270651150[14] = 1;
   out_4263802853270651150[15] = 0;
   out_4263802853270651150[16] = 0;
   out_4263802853270651150[17] = 0;
}
void h_30(double *state, double *unused, double *out_2692776973812559468) {
   out_2692776973812559468[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8954785410783399343) {
   out_8954785410783399343[0] = 0;
   out_8954785410783399343[1] = 0;
   out_8954785410783399343[2] = 0;
   out_8954785410783399343[3] = 0;
   out_8954785410783399343[4] = 1;
   out_8954785410783399343[5] = 0;
   out_8954785410783399343[6] = 0;
   out_8954785410783399343[7] = 0;
   out_8954785410783399343[8] = 0;
}
void h_26(double *state, double *unused, double *out_7694450241473405113) {
   out_7694450241473405113[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2694949133402094492) {
   out_2694949133402094492[0] = 0;
   out_2694949133402094492[1] = 0;
   out_2694949133402094492[2] = 0;
   out_2694949133402094492[3] = 0;
   out_2694949133402094492[4] = 0;
   out_2694949133402094492[5] = 0;
   out_2694949133402094492[6] = 0;
   out_2694949133402094492[7] = 1;
   out_2694949133402094492[8] = 0;
}
void h_27(double *state, double *unused, double *out_3824271937534666422) {
   out_3824271937534666422[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6780022098982974432) {
   out_6780022098982974432[0] = 0;
   out_6780022098982974432[1] = 0;
   out_6780022098982974432[2] = 0;
   out_6780022098982974432[3] = 1;
   out_6780022098982974432[4] = 0;
   out_6780022098982974432[5] = 0;
   out_6780022098982974432[6] = 0;
   out_6780022098982974432[7] = 0;
   out_6780022098982974432[8] = 0;
}
void h_29(double *state, double *unused, double *out_3636286826714221903) {
   out_3636286826714221903[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8981727318611760089) {
   out_8981727318611760089[0] = 0;
   out_8981727318611760089[1] = 1;
   out_8981727318611760089[2] = 0;
   out_8981727318611760089[3] = 0;
   out_8981727318611760089[4] = 0;
   out_8981727318611760089[5] = 0;
   out_8981727318611760089[6] = 0;
   out_8981727318611760089[7] = 0;
   out_8981727318611760089[8] = 0;
}
void h_28(double *state, double *unused, double *out_8825945205195512067) {
   out_8825945205195512067[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4382617738028260953) {
   out_4382617738028260953[0] = 1;
   out_4382617738028260953[1] = 0;
   out_4382617738028260953[2] = 0;
   out_4382617738028260953[3] = 0;
   out_4382617738028260953[4] = 0;
   out_4382617738028260953[5] = 0;
   out_4382617738028260953[6] = 0;
   out_4382617738028260953[7] = 0;
   out_4382617738028260953[8] = 0;
}
void h_31(double *state, double *unused, double *out_4814850858380201573) {
   out_4814850858380201573[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2068741031168743016) {
   out_2068741031168743016[0] = 0;
   out_2068741031168743016[1] = 0;
   out_2068741031168743016[2] = 0;
   out_2068741031168743016[3] = 0;
   out_2068741031168743016[4] = 0;
   out_2068741031168743016[5] = 0;
   out_2068741031168743016[6] = 0;
   out_2068741031168743016[7] = 0;
   out_2068741031168743016[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4190117623554167175) {
  err_fun(nom_x, delta_x, out_4190117623554167175);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6671807561464688398) {
  inv_err_fun(nom_x, true_x, out_6671807561464688398);
}
void car_H_mod_fun(double *state, double *out_7215460778505531791) {
  H_mod_fun(state, out_7215460778505531791);
}
void car_f_fun(double *state, double dt, double *out_3480006298539110270) {
  f_fun(state,  dt, out_3480006298539110270);
}
void car_F_fun(double *state, double dt, double *out_7442586013440587382) {
  F_fun(state,  dt, out_7442586013440587382);
}
void car_h_25(double *state, double *unused, double *out_6861057988978999107) {
  h_25(state, unused, out_6861057988978999107);
}
void car_H_25(double *state, double *unused, double *out_2038095069291782588) {
  H_25(state, unused, out_2038095069291782588);
}
void car_h_24(double *state, double *unused, double *out_6668607241759996229) {
  h_24(state, unused, out_6668607241759996229);
}
void car_H_24(double *state, double *unused, double *out_4263802853270651150) {
  H_24(state, unused, out_4263802853270651150);
}
void car_h_30(double *state, double *unused, double *out_2692776973812559468) {
  h_30(state, unused, out_2692776973812559468);
}
void car_H_30(double *state, double *unused, double *out_8954785410783399343) {
  H_30(state, unused, out_8954785410783399343);
}
void car_h_26(double *state, double *unused, double *out_7694450241473405113) {
  h_26(state, unused, out_7694450241473405113);
}
void car_H_26(double *state, double *unused, double *out_2694949133402094492) {
  H_26(state, unused, out_2694949133402094492);
}
void car_h_27(double *state, double *unused, double *out_3824271937534666422) {
  h_27(state, unused, out_3824271937534666422);
}
void car_H_27(double *state, double *unused, double *out_6780022098982974432) {
  H_27(state, unused, out_6780022098982974432);
}
void car_h_29(double *state, double *unused, double *out_3636286826714221903) {
  h_29(state, unused, out_3636286826714221903);
}
void car_H_29(double *state, double *unused, double *out_8981727318611760089) {
  H_29(state, unused, out_8981727318611760089);
}
void car_h_28(double *state, double *unused, double *out_8825945205195512067) {
  h_28(state, unused, out_8825945205195512067);
}
void car_H_28(double *state, double *unused, double *out_4382617738028260953) {
  H_28(state, unused, out_4382617738028260953);
}
void car_h_31(double *state, double *unused, double *out_4814850858380201573) {
  h_31(state, unused, out_4814850858380201573);
}
void car_H_31(double *state, double *unused, double *out_2068741031168743016) {
  H_31(state, unused, out_2068741031168743016);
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
