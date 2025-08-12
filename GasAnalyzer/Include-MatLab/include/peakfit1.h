//
// File: peakfit1.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef PEAKFIT1_H
#define PEAKFIT1_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
extern void peakfit1(const coder::array<double, 2U> &b_signal, double center,
                     double window, double FitResults_data[],
                     int FitResults_size[2]);

double peakfit1_anonFcn1(const coder::array<double, 2U> &xx,
                         const coder::array<double, 2U> &yy,
                         const double lambda_data[]);

#endif
//
// File trailer for peakfit1.h
//
// [EOF]
//
