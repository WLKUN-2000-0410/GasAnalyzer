//
// File: CXSparseAPI.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef CXSPARSEAPI_H
#define CXSPARSEAPI_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include "solve_from_qr.h"
#include <cstddef>
#include <cstdlib>

// Type Declarations
namespace coder {
class sparse;

}

// Type Definitions
namespace coder {
namespace internal {
class CXSparseAPI {
public:
  static void iteratedQR(const sparse *A, const ::coder::array<double, 1U> &b,
                         int n, ::coder::array<double, 1U> &out);
};

} // namespace internal
} // namespace coder

#endif
//
// File trailer for CXSparseAPI.h
//
// [EOF]
//
