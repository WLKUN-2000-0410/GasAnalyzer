//
// File: xnrm2.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef XNRM2_H
#define XNRM2_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
namespace coder {
namespace internal {
namespace blas {
double b_xnrm2(int n, const ::coder::array<double, 1U> &x);

double xnrm2(int n, const ::coder::array<double, 2U> &x);

double xnrm2(int n, const ::coder::array<double, 2U> &x, int ix0);

double xnrm2(int n, const ::coder::array<double, 1U> &x);

} // namespace blas
} // namespace internal
} // namespace coder

#endif
//
// File trailer for xnrm2.h
//
// [EOF]
//
