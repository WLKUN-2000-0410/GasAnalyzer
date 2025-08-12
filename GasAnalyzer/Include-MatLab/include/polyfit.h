//
// File: polyfit.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef POLYFIT_H
#define POLYFIT_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
namespace coder {
void polyfit(::coder::array<double, 2U> &x, const ::coder::array<double, 2U> &y,
             double p[3], double S_R_data[], int S_R_size[2], double *S_df,
             double *S_normr, double mu[2]);

}

#endif
//
// File trailer for polyfit.h
//
// [EOF]
//
