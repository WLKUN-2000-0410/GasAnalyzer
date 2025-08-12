//
// File: spdiags.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef SPDIAGS_H
#define SPDIAGS_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Type Declarations
namespace coder {
class sparse;

}

// Function Declarations
namespace coder {
void b_spdiags(const ::coder::array<double, 2U> &arg1, double arg3, double arg4,
               sparse *res1);

void spdiags(const ::coder::array<double, 2U> &arg1,
             const ::coder::array<double, 2U> &arg2, double arg3, double arg4,
             sparse *res1);

void spdiags(const ::coder::array<double, 2U> &arg1, double arg3, double arg4,
             sparse *res1);

void spdiags(const ::coder::array<double, 1U> &arg1, double arg3, double arg4,
             sparse *res1);

} // namespace coder

#endif
//
// File trailer for spdiags.h
//
// [EOF]
//
