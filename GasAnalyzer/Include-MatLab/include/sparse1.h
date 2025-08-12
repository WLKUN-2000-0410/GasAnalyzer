//
// File: sparse1.h
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

#ifndef SPARSE1_H
#define SPARSE1_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Type Definitions
namespace coder {
class sparse {
public:
  void vertcat(const sparse *varargin_2, sparse *c) const;
  void ctranspose(sparse *y) const;
  void mtimes(const sparse *b, sparse *c) const;
  void mldivide(const ::coder::array<double, 1U> &b,
                ::coder::array<double, 1U> &y) const;
  void mtimes(const ::coder::array<double, 1U> &b,
              ::coder::array<double, 1U> &c) const;
  void times(double a, sparse *s) const;
  void plus(const sparse *b, sparse *s) const;
  void fillIn();

private:
  void b_fillIn();
  static void sparseSparseEqHeightBinOp(const sparse *a, const sparse *b,
                                        sparse *s);
  static void sparseSparseRowExpandBinOp(const sparse *rowA, const sparse *b,
                                         sparse *s, boolean_T expandB);
  static void b_sparseSparseRowExpandBinOp(const sparse *rowA, const sparse *b,
                                           sparse *s);
  static void c_sparseSparseRowExpandBinOp(const sparse *rowA, const sparse *b,
                                           sparse *s);

public:
  array<double, 1U> d;
  array<int, 1U> colidx;
  array<int, 1U> rowidx;
  int m;
  int n;
};

} // namespace coder

#endif
//
// File trailer for sparse1.h
//
// [EOF]
//
