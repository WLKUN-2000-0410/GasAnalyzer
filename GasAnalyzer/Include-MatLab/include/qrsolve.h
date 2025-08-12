//
// File: qrsolve.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef QRSOLVE_H
#define QRSOLVE_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
namespace coder {
namespace internal {
void qrsolve(const ::coder::array<double, 2U> &A,
             const ::coder::array<double, 1U> &B, double Y[3], int *rankA,
             double R_data[], int R_size[2]);

}
} // namespace coder

#endif
//
// File trailer for qrsolve.h
//
// [EOF]
//
