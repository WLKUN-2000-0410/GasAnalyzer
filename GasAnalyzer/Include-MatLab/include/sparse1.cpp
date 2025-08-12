//
// File: sparse1.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "sparse1.h"
#include "CXSparseAPI.h"
#include "introsort.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include "cs.h"
#include "makeCXSparseMatrix.h"
#include "solve_from_lu.h"

// Function Definitions
//
// Arguments    : void
// Return Type  : void
//
namespace coder {
void sparse::b_fillIn()
{
  int i;
  int idx;
  idx = 1;
  i = colidx.size(0);
  for (int c{0}; c <= i - 2; c++) {
    int ridx;
    ridx = colidx[c];
    colidx[c] = idx;
    while (ridx < colidx[c + 1]) {
      double val;
      int currRowIdx;
      currRowIdx = rowidx[ridx - 1];
      val = d[ridx - 1];
      ridx++;
      if (val != 0.0) {
        d[idx - 1] = val;
        rowidx[idx - 1] = currRowIdx;
        idx++;
      }
    }
  }
  colidx[colidx.size(0) - 1] = idx;
}

//
// Arguments    : const sparse *rowA
//                const sparse *b
//                sparse *s
// Return Type  : void
//
void sparse::b_sparseSparseRowExpandBinOp(const sparse *rowA, const sparse *b,
                                          sparse *s)
{
  int b_n;
  int didx;
  didx = 1;
  s->colidx[0] = 1;
  b_n = s->n;
  for (int c{0}; c < b_n; c++) {
    double av;
    if (rowA->colidx[c] == rowA->colidx[c + 1]) {
      av = 0.0;
    } else {
      av = rowA->d[rowA->colidx[c] - 1];
    }
    if (b->colidx[0] == b->colidx[1]) {
      if (av != 0.0) {
        int i;
        i = s->m;
        for (int r{0}; r < i; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r + 1;
            didx++;
          }
        }
      }
      s->colidx[c + 1] = didx;
    } else {
      int firstNonZeroRow_tmp;
      int i;
      int lastNonZeroRow_tmp;
      int offset;
      firstNonZeroRow_tmp = b->rowidx[b->colidx[0] - 1];
      lastNonZeroRow_tmp = b->rowidx[b->colidx[1] - 2];
      if (av != 0.0) {
        for (int r{0}; r <= firstNonZeroRow_tmp - 2; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r + 1;
            didx++;
          }
        }
      }
      offset = -1;
      for (int r{firstNonZeroRow_tmp}; r <= lastNonZeroRow_tmp; r++) {
        i = b->colidx[0] + offset;
        if (b->rowidx[i] == r) {
          double val;
          val = b->d[i] + av;
          if (val != 0.0) {
            s->d[didx - 1] = val;
            s->rowidx[didx - 1] = r;
            didx++;
          }
          offset++;
        } else if (av != 0.0) {
          s->d[didx - 1] = av;
          s->rowidx[didx - 1] = r;
          didx++;
        }
      }
      if (av != 0.0) {
        i = lastNonZeroRow_tmp + 1;
        firstNonZeroRow_tmp = s->m;
        for (int r{i}; r <= firstNonZeroRow_tmp; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r;
            didx++;
          }
        }
      }
      s->colidx[c + 1] = didx;
    }
  }
}

//
// Arguments    : const sparse *rowA
//                const sparse *b
//                sparse *s
// Return Type  : void
//
void sparse::c_sparseSparseRowExpandBinOp(const sparse *rowA, const sparse *b,
                                          sparse *s)
{
  int b_n;
  int bc;
  int didx;
  didx = 1;
  s->colidx[0] = 1;
  b_n = s->n;
  bc = 0;
  for (int c{0}; c < b_n; c++) {
    double av;
    int i;
    if (rowA->colidx[c] == rowA->colidx[c + 1]) {
      av = 0.0;
    } else {
      av = rowA->d[rowA->colidx[c] - 1];
    }
    i = b->colidx[bc + 1];
    if (b->colidx[bc] == i) {
      if (av != 0.0) {
        i = s->m;
        for (int r{0}; r < i; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r + 1;
            didx++;
          }
        }
      }
      s->colidx[c + 1] = didx;
      bc++;
    } else {
      int firstNonZeroRow_tmp;
      int lastNonZeroRow_tmp;
      int offset;
      firstNonZeroRow_tmp = b->rowidx[b->colidx[bc] - 1];
      lastNonZeroRow_tmp = b->rowidx[i - 2];
      if (av != 0.0) {
        for (int r{0}; r <= firstNonZeroRow_tmp - 2; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r + 1;
            didx++;
          }
        }
      }
      offset = -1;
      for (int r{firstNonZeroRow_tmp}; r <= lastNonZeroRow_tmp; r++) {
        i = b->colidx[bc] + offset;
        if (b->rowidx[i] == r) {
          double val;
          val = b->d[i] + av;
          if (val != 0.0) {
            s->d[didx - 1] = val;
            s->rowidx[didx - 1] = r;
            didx++;
          }
          offset++;
        } else if (av != 0.0) {
          s->d[didx - 1] = av;
          s->rowidx[didx - 1] = r;
          didx++;
        }
      }
      if (av != 0.0) {
        i = lastNonZeroRow_tmp + 1;
        firstNonZeroRow_tmp = s->m;
        for (int r{i}; r <= firstNonZeroRow_tmp; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r;
            didx++;
          }
        }
      }
      s->colidx[c + 1] = didx;
      bc++;
    }
  }
}

//
// Arguments    : const sparse *a
//                const sparse *b
//                sparse *s
// Return Type  : void
//
void sparse::sparseSparseEqHeightBinOp(const sparse *a, const sparse *b,
                                       sparse *s)
{
  int b_n;
  int didx;
  didx = 1;
  s->colidx[0] = 1;
  b_n = s->n;
  for (int c{0}; c < b_n; c++) {
    int aidx;
    int bidx;
    int bidx_tmp;
    int moreAToDo_tmp;
    boolean_T moreAToDo;
    boolean_T moreBToDo;
    aidx = a->colidx[c] - 1;
    bidx_tmp = b->colidx[c];
    bidx = bidx_tmp - 1;
    moreAToDo_tmp = a->colidx[c + 1];
    moreAToDo = (a->colidx[c] < moreAToDo_tmp);
    moreBToDo = (bidx_tmp < b->colidx[c + 1]);
    while (moreAToDo || moreBToDo) {
      while ((aidx + 1 < moreAToDo_tmp) &&
             ((!moreBToDo) || (a->rowidx[aidx] < b->rowidx[bidx]))) {
        if (a->d[aidx] != 0.0) {
          s->d[didx - 1] = a->d[aidx];
          s->rowidx[didx - 1] = a->rowidx[aidx];
          didx++;
        }
        aidx++;
      }
      moreAToDo = (aidx + 1 < moreAToDo_tmp);
      while ((bidx + 1 < b->colidx[c + 1]) &&
             ((!moreAToDo) || (b->rowidx[bidx] < a->rowidx[aidx]))) {
        if (b->d[bidx] != 0.0) {
          s->d[didx - 1] = b->d[bidx];
          s->rowidx[didx - 1] = b->rowidx[bidx];
          didx++;
        }
        bidx++;
      }
      while ((aidx + 1 < moreAToDo_tmp) && (bidx + 1 < b->colidx[c + 1]) &&
             (a->rowidx[aidx] == b->rowidx[bidx])) {
        double val;
        val = a->d[aidx] + b->d[bidx];
        if (val != 0.0) {
          s->d[didx - 1] = val;
          s->rowidx[didx - 1] = b->rowidx[bidx];
          didx++;
        }
        bidx++;
        aidx++;
      }
      moreAToDo = (aidx + 1 < moreAToDo_tmp);
      moreBToDo = (bidx + 1 < b->colidx[c + 1]);
    }
    s->colidx[c + 1] = didx;
  }
}

//
// Arguments    : const sparse *rowA
//                const sparse *b
//                sparse *s
//                boolean_T expandB
// Return Type  : void
//
void sparse::sparseSparseRowExpandBinOp(const sparse *rowA, const sparse *b,
                                        sparse *s, boolean_T expandB)
{
  int b_n;
  int bc;
  int bcInc;
  int didx;
  didx = 1;
  s->colidx[0] = 1;
  b_n = s->n;
  bc = 0;
  bcInc = !expandB;
  for (int c{0}; c < b_n; c++) {
    double av;
    int i;
    if (rowA->colidx[c] == rowA->colidx[c + 1]) {
      av = 0.0;
    } else {
      av = rowA->d[rowA->colidx[c] - 1];
    }
    i = b->colidx[bc + 1];
    if (b->colidx[bc] == i) {
      if (av != 0.0) {
        i = s->m;
        for (int r{0}; r < i; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r + 1;
            didx++;
          }
        }
      }
      s->colidx[c + 1] = didx;
      bc += bcInc;
    } else {
      int firstNonZeroRow_tmp;
      int lastNonZeroRow_tmp;
      int offset;
      firstNonZeroRow_tmp = b->rowidx[b->colidx[bc] - 1];
      lastNonZeroRow_tmp = b->rowidx[i - 2];
      if (av != 0.0) {
        for (int r{0}; r <= firstNonZeroRow_tmp - 2; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r + 1;
            didx++;
          }
        }
      }
      offset = -1;
      for (int r{firstNonZeroRow_tmp}; r <= lastNonZeroRow_tmp; r++) {
        i = b->colidx[bc] + offset;
        if (b->rowidx[i] == r) {
          double val;
          val = av + b->d[i];
          if (val != 0.0) {
            s->d[didx - 1] = val;
            s->rowidx[didx - 1] = r;
            didx++;
          }
          offset++;
        } else if (av != 0.0) {
          s->d[didx - 1] = av;
          s->rowidx[didx - 1] = r;
          didx++;
        }
      }
      if (av != 0.0) {
        i = lastNonZeroRow_tmp + 1;
        firstNonZeroRow_tmp = s->m;
        for (int r{i}; r <= firstNonZeroRow_tmp; r++) {
          if (av != 0.0) {
            s->d[didx - 1] = av;
            s->rowidx[didx - 1] = r;
            didx++;
          }
        }
      }
      s->colidx[c + 1] = didx;
      bc += bcInc;
    }
  }
}

//
// Arguments    : sparse *y
// Return Type  : void
//
void sparse::ctranspose(sparse *y) const
{
  array<int, 1U> counts;
  int i;
  int n_tmp;
  int nl;
  int numalloc;
  int outridx;
  nl = n;
  n_tmp = m;
  y->m = n;
  y->n = m;
  if (colidx[colidx.size(0) - 1] - 1 >= 1) {
    numalloc = colidx[colidx.size(0) - 1] - 2;
  } else {
    numalloc = 0;
  }
  y->d.set_size(numalloc + 1);
  i = m + 1;
  y->colidx.set_size(i);
  y->colidx[0] = 1;
  y->rowidx.set_size(numalloc + 1);
  for (outridx = 0; outridx <= numalloc; outridx++) {
    y->d[outridx] = 0.0;
    y->rowidx[outridx] = 0;
  }
  for (int c{0}; c < n_tmp; c++) {
    y->colidx[c + 1] = 1;
  }
  y->fillIn();
  if ((m != 0) && (n != 0)) {
    numalloc = y->colidx.size(0);
    for (outridx = 0; outridx < numalloc; outridx++) {
      y->colidx[outridx] = 0;
    }
    outridx = colidx[colidx.size(0) - 1];
    for (numalloc = 0; numalloc <= outridx - 2; numalloc++) {
      y->colidx[rowidx[numalloc]] = y->colidx[rowidx[numalloc]] + 1;
    }
    y->colidx[0] = 1;
    for (numalloc = 2; numalloc <= i; numalloc++) {
      y->colidx[numalloc - 1] =
          y->colidx[numalloc - 1] + y->colidx[numalloc - 2];
    }
    counts.set_size(m);
    for (i = 0; i < n_tmp; i++) {
      counts[i] = 0;
    }
    for (int c{0}; c < nl; c++) {
      for (numalloc = colidx[c] - 1; numalloc + 1 < colidx[c + 1]; numalloc++) {
        n_tmp = counts[rowidx[numalloc] - 1];
        outridx = (n_tmp + y->colidx[rowidx[numalloc] - 1]) - 1;
        y->d[outridx] = d[numalloc];
        y->rowidx[outridx] = c + 1;
        counts[rowidx[numalloc] - 1] = n_tmp + 1;
      }
    }
  }
}

//
// Arguments    : void
// Return Type  : void
//
void sparse::fillIn()
{
  int i;
  int idx;
  idx = 1;
  i = colidx.size(0);
  for (int c{0}; c <= i - 2; c++) {
    int ridx;
    ridx = colidx[c];
    colidx[c] = idx;
    int exitg1;
    int i1;
    do {
      exitg1 = 0;
      i1 = colidx[c + 1];
      if (ridx < i1) {
        double val;
        int currRowIdx;
        val = 0.0;
        currRowIdx = rowidx[ridx - 1];
        while ((ridx < i1) && (rowidx[ridx - 1] == currRowIdx)) {
          val += d[ridx - 1];
          ridx++;
        }
        if (val != 0.0) {
          d[idx - 1] = val;
          rowidx[idx - 1] = currRowIdx;
          idx++;
        }
      } else {
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  colidx[colidx.size(0) - 1] = idx;
}

//
// Arguments    : const ::coder::array<double, 1U> &b
//                ::coder::array<double, 1U> &y
// Return Type  : void
//
void sparse::mldivide(const ::coder::array<double, 1U> &b,
                      ::coder::array<double, 1U> &y) const
{
  sparse in;
  if ((m == 0) || (n == 0) || (b.size(0) == 0)) {
    int loop_ub;
    y.set_size(n);
    loop_ub = n;
    for (int i{0}; i < loop_ub; i++) {
      y[i] = 0.0;
    }
  } else if (b.size(0) == n) {
    cs_di *cxA;
    cs_din *N;
    cs_dis *S;
    if (m < n) {
      ctranspose(&in);
      cxA = makeCXSparseMatrix(in.colidx[in.colidx.size(0) - 1] - 1, in.n, in.m,
                               &(in.colidx.data())[0], &(in.rowidx.data())[0],
                               &(in.d.data())[0]);
    } else {
      cxA =
          makeCXSparseMatrix(colidx[colidx.size(0) - 1] - 1, n, m,
                             &(((::coder::array<int, 1U> *)&colidx)->data())[0],
                             &(((::coder::array<int, 1U> *)&rowidx)->data())[0],
                             &(((::coder::array<double, 1U> *)&d)->data())[0]);
    }
    S = cs_di_sqr(2, cxA, 0);
    N = cs_di_lu(cxA, S, 1);
    cs_di_spfree(cxA);
    if (N == nullptr) {
      cs_di_sfree(S);
      cs_di_nfree(N);
      internal::CXSparseAPI::iteratedQR(this, b, n, y);
    } else {
      int loop_ub;
      y.set_size(b.size(0));
      loop_ub = b.size(0);
      for (int i{0}; i < loop_ub; i++) {
        y[i] = b[i];
      }
      solve_from_lu_di(N, S, (double *)&(y.data())[0], b.size(0));
      cs_di_sfree(S);
      cs_di_nfree(N);
    }
  } else {
    internal::CXSparseAPI::iteratedQR(this, b, n, y);
  }
}

//
// Arguments    : const sparse *b
//                sparse *c
// Return Type  : void
//
void sparse::mtimes(const sparse *b, sparse *c) const
{
  array<double, 1U> wd;
  array<int, 1U> flag;
  int bcidx;
  int blen;
  int cmax;
  int cnnz;
  int cstart;
  int i;
  int i1;
  int j;
  int pb;
  c->colidx.set_size(b->colidx.size(0));
  blen = b->colidx.size(0);
  for (i = 0; i < blen; i++) {
    c->colidx[i] = 0;
  }
  flag.set_size(m);
  blen = m;
  for (i = 0; i < blen; i++) {
    flag[i] = 0;
  }
  cnnz = 0;
  j = 0;
  int exitg1;
  do {
    exitg1 = 0;
    if (j <= b->n - 1) {
      bcidx = b->colidx[j];
      cstart = cnnz;
      cmax = cnnz + m;
      c->colidx[j] = cnnz + 1;
      while ((bcidx < b->colidx[j + 1]) && (cnnz <= cmax)) {
        blen = b->rowidx[bcidx - 1];
        pb = colidx[blen] - 1;
        i = colidx[blen - 1];
        for (blen = i; blen <= pb; blen++) {
          i1 = rowidx[blen - 1] - 1;
          if (flag[i1] != j + 1) {
            flag[i1] = j + 1;
            cnnz++;
          }
        }
        bcidx++;
      }
      if (cnnz < cstart) {
        exitg1 = 1;
      } else {
        j++;
      }
    } else {
      c->colidx[b->n] = cnnz + 1;
      exitg1 = 1;
    }
  } while (exitg1 == 0);
  c->m = m;
  c->n = b->n;
  if (cnnz < 1) {
    cnnz = 1;
  }
  c->d.set_size(cnnz);
  c->rowidx.set_size(cnnz);
  wd.set_size(m);
  flag.set_size(m);
  blen = m;
  for (i = 0; i < blen; i++) {
    flag[i] = 0;
  }
  pb = 0;
  cnnz = -1;
  i = b->n;
  for (j = 0; j < i; j++) {
    int pcstart;
    boolean_T needSort;
    needSort = false;
    pcstart = cnnz + 2;
    blen = (b->colidx[j + 1] - pb) - 1;
    if (blen != 0) {
      if (blen == 1) {
        cmax = colidx[b->rowidx[pb]] - 1;
        i1 = colidx[b->rowidx[pb] - 1];
        for (int pa{i1}; pa <= cmax; pa++) {
          blen = rowidx[pa - 1];
          c->rowidx[((cnnz + pa) - i1) + 1] = blen;
          wd[blen - 1] = d[pa - 1] * b->d[pb];
        }
        cnnz = (cnnz + colidx[b->rowidx[pb]]) - colidx[b->rowidx[pb] - 1];
        pb++;
      } else {
        blen = colidx[b->rowidx[pb]];
        cmax = blen - 1;
        i1 = colidx[b->rowidx[pb] - 1];
        for (int pa{i1}; pa <= cmax; pa++) {
          bcidx = rowidx[pa - 1];
          cstart = (cnnz + pa) - i1;
          flag[bcidx - 1] = cstart + 2;
          c->rowidx[cstart + 1] = bcidx;
          wd[bcidx - 1] = d[pa - 1] * b->d[pb];
        }
        cnnz = (cnnz + blen) - i1;
        for (pb++; pb + 1 < b->colidx[j + 1]; pb++) {
          double bd;
          bd = b->d[pb];
          cmax = colidx[b->rowidx[pb]] - 1;
          i1 = colidx[b->rowidx[pb] - 1];
          for (int pa{i1}; pa <= cmax; pa++) {
            blen = rowidx[pa - 1];
            if (flag[blen - 1] < pcstart) {
              cnnz++;
              flag[blen - 1] = cnnz + 1;
              c->rowidx[cnnz] = blen;
              wd[blen - 1] = d[pa - 1] * bd;
              needSort = true;
            } else {
              wd[blen - 1] = wd[blen - 1] + d[pa - 1] * bd;
            }
          }
        }
      }
    }
    blen = c->colidx[j + 1] - 1;
    pcstart = c->colidx[j];
    if (needSort) {
      internal::introsort(c->rowidx, c->colidx[j], c->colidx[j + 1] - 1);
    }
    for (bcidx = pcstart; bcidx <= blen; bcidx++) {
      c->d[bcidx - 1] = wd[c->rowidx[bcidx - 1] - 1];
    }
  }
  c->b_fillIn();
}

//
// Arguments    : const ::coder::array<double, 1U> &b
//                ::coder::array<double, 1U> &c
// Return Type  : void
//
void sparse::mtimes(const ::coder::array<double, 1U> &b,
                    ::coder::array<double, 1U> &c) const
{
  int apend;
  int i;
  c.set_size(m);
  apend = m;
  for (i = 0; i < apend; i++) {
    c[i] = 0.0;
  }
  if ((n != 0) && (m != 0) && (colidx[colidx.size(0) - 1] - 1 != 0)) {
    i = n;
    for (int acol{0}; acol < i; acol++) {
      double bc;
      int i1;
      int nap;
      bc = b[acol];
      i1 = colidx[acol];
      apend = colidx[acol + 1];
      nap = apend - colidx[acol];
      if (nap >= 4) {
        int c_tmp;
        apend = (apend - nap) + ((nap / 4) << 2);
        for (int ap{i1}; ap <= apend - 1; ap += 4) {
          c_tmp = rowidx[ap - 1] - 1;
          c[c_tmp] = c[c_tmp] + d[ap - 1] * bc;
          c[rowidx[ap] - 1] = c[rowidx[ap] - 1] + d[ap] * bc;
          c_tmp = rowidx[ap + 1] - 1;
          c[c_tmp] = c[c_tmp] + d[ap + 1] * bc;
          c_tmp = rowidx[ap + 2] - 1;
          c[c_tmp] = c[c_tmp] + d[ap + 2] * bc;
        }
        nap = colidx[acol + 1] - 1;
        for (int ap{apend}; ap <= nap; ap++) {
          c_tmp = rowidx[ap - 1] - 1;
          c[c_tmp] = c[c_tmp] + d[ap - 1] * bc;
        }
      } else {
        apend--;
        for (int ap{i1}; ap <= apend; ap++) {
          int c_tmp;
          c_tmp = rowidx[ap - 1] - 1;
          c[c_tmp] = c[c_tmp] + d[ap - 1] * bc;
        }
      }
    }
  }
}

//
// Arguments    : const sparse *b
//                sparse *s
// Return Type  : void
//
void sparse::plus(const sparse *b, sparse *s) const
{
  int b_u1;
  int nza;
  int nzb;
  int u1;
  boolean_T x[2];
  boolean_T exitg1;
  boolean_T moreAToDo;
  nza = m;
  u1 = b->m;
  if (nza >= u1) {
    u1 = nza;
  }
  nza = n;
  b_u1 = b->n;
  if (nza >= b_u1) {
    b_u1 = nza;
  }
  nza = colidx[colidx.size(0) - 1] - 1;
  nzb = b->colidx[b->colidx.size(0) - 1] - 1;
  if ((m != b->m) || (n != b->n)) {
    if (n == 1) {
      nza = (colidx[colidx.size(0) - 1] - 1) * b->n;
    } else if (m == 1) {
      nza = (colidx[colidx.size(0) - 1] - 1) * b->m;
    }
    if (b->n == 1) {
      nzb = (b->colidx[b->colidx.size(0) - 1] - 1) * n;
    } else if (m == 1) {
      nzb = b->colidx[b->colidx.size(0) - 1] - 1;
    }
  }
  nza += nzb;
  nzb = b_u1 * u1;
  if (nza <= nzb) {
    nzb = nza;
  }
  if (nzb < 1) {
    nzb = 1;
  }
  s->m = u1;
  s->n = b_u1;
  s->d.set_size(nzb);
  s->rowidx.set_size(nzb);
  s->colidx.set_size(b_u1 + 1);
  x[0] = (m == b->m);
  x[1] = (n == b->n);
  moreAToDo = true;
  nza = 0;
  exitg1 = false;
  while ((!exitg1) && (nza < 2)) {
    if (!x[nza]) {
      moreAToDo = false;
      exitg1 = true;
    } else {
      nza++;
    }
  }
  if (moreAToDo) {
    sparse::sparseSparseEqHeightBinOp(this, b, s);
  } else if (n == 1) {
    if (b->m == 1) {
      sparse::b_sparseSparseRowExpandBinOp(b, this, s);
    } else {
      nza = 1;
      s->colidx[0] = 1;
      for (int c{0}; c < b_u1; c++) {
        int bidx;
        boolean_T moreBToDo;
        nzb = colidx[0] - 1;
        u1 = b->colidx[c];
        bidx = u1 - 1;
        moreAToDo = (colidx[0] < colidx[1]);
        moreBToDo = (u1 < b->colidx[c + 1]);
        while (moreAToDo || moreBToDo) {
          while ((nzb + 1 < colidx[1]) &&
                 ((!moreBToDo) || (rowidx[nzb] < b->rowidx[bidx]))) {
            if (d[nzb] != 0.0) {
              s->d[nza - 1] = d[nzb];
              s->rowidx[nza - 1] = rowidx[nzb];
              nza++;
            }
            nzb++;
          }
          moreAToDo = (nzb + 1 < colidx[1]);
          while ((bidx + 1 < b->colidx[c + 1]) &&
                 ((!moreAToDo) || (b->rowidx[bidx] < rowidx[nzb]))) {
            if (b->d[bidx] != 0.0) {
              s->d[nza - 1] = b->d[bidx];
              s->rowidx[nza - 1] = b->rowidx[bidx];
              nza++;
            }
            bidx++;
          }
          while ((nzb + 1 < colidx[1]) && (bidx + 1 < b->colidx[c + 1]) &&
                 (rowidx[nzb] == b->rowidx[bidx])) {
            double val;
            val = d[nzb] + b->d[bidx];
            if (val != 0.0) {
              s->d[nza - 1] = val;
              s->rowidx[nza - 1] = b->rowidx[bidx];
              nza++;
            }
            bidx++;
            nzb++;
          }
          moreAToDo = (nzb + 1 < colidx[1]);
          moreBToDo = (bidx + 1 < b->colidx[c + 1]);
        }
        s->colidx[c + 1] = nza;
      }
    }
  } else if (b->n == 1) {
    if (m == 1) {
      sparse::sparseSparseRowExpandBinOp(this, b, s, true);
    } else {
      nza = 1;
      s->colidx[0] = 1;
      for (int c{0}; c < b_u1; c++) {
        int bidx;
        boolean_T moreBToDo;
        nzb = b->colidx[0] - 1;
        u1 = colidx[c];
        bidx = u1 - 1;
        moreAToDo = (b->colidx[0] < b->colidx[1]);
        moreBToDo = (u1 < colidx[c + 1]);
        while (moreAToDo || moreBToDo) {
          while ((nzb + 1 < b->colidx[1]) &&
                 ((!moreBToDo) || (b->rowidx[nzb] < rowidx[bidx]))) {
            if (b->d[nzb] != 0.0) {
              s->d[nza - 1] = b->d[nzb];
              s->rowidx[nza - 1] = b->rowidx[nzb];
              nza++;
            }
            nzb++;
          }
          moreAToDo = (nzb + 1 < b->colidx[1]);
          while ((bidx + 1 < colidx[c + 1]) &&
                 ((!moreAToDo) || (rowidx[bidx] < b->rowidx[nzb]))) {
            if (d[bidx] != 0.0) {
              s->d[nza - 1] = d[bidx];
              s->rowidx[nza - 1] = rowidx[bidx];
              nza++;
            }
            bidx++;
          }
          while ((nzb + 1 < b->colidx[1]) && (bidx + 1 < colidx[c + 1]) &&
                 (b->rowidx[nzb] == rowidx[bidx])) {
            double val;
            val = d[bidx] + b->d[nzb];
            if (val != 0.0) {
              s->d[nza - 1] = val;
              s->rowidx[nza - 1] = rowidx[bidx];
              nza++;
            }
            bidx++;
            nzb++;
          }
          moreAToDo = (nzb + 1 < b->colidx[1]);
          moreBToDo = (bidx + 1 < colidx[c + 1]);
        }
        s->colidx[c + 1] = nza;
      }
    }
  } else if (m == 1) {
    sparse::sparseSparseRowExpandBinOp(this, b, s, false);
  } else if (b->m == 1) {
    sparse::c_sparseSparseRowExpandBinOp(b, this, s);
  }
}

//
// Arguments    : double a
//                sparse *s
// Return Type  : void
//
void sparse::times(double a, sparse *s) const
{
  array<double, 2U> S;
  array<double, 1U> tmpd;
  if (a * 0.0 == 0.0) {
    int b_n;
    int i;
    int idx;
    int loop_ub;
    idx = colidx[colidx.size(0) - 1];
    if (colidx[colidx.size(0) - 1] - 1 < 1) {
      loop_ub = 0;
    } else {
      loop_ub = colidx[colidx.size(0) - 1] - 1;
    }
    tmpd.set_size(loop_ub);
    for (i = 0; i < loop_ub; i++) {
      tmpd[i] = a * d[i];
    }
    s->m = m;
    s->n = n;
    if (colidx[colidx.size(0) - 1] - 1 >= 1) {
      b_n = colidx[colidx.size(0) - 1] - 2;
    } else {
      b_n = 0;
    }
    s->d.set_size(b_n + 1);
    s->colidx.set_size(n + 1);
    s->rowidx.set_size(b_n + 1);
    for (i = 0; i <= b_n; i++) {
      s->d[i] = 0.0;
      s->rowidx[i] = 0;
    }
    i = n;
    for (b_n = 0; b_n < i; b_n++) {
      s->colidx[b_n + 1] = 1;
    }
    i = s->colidx.size(0);
    for (b_n = 0; b_n <= i - 2; b_n++) {
      s->colidx[b_n] = 1;
    }
    if (colidx[colidx.size(0) - 1] - 1 < 1) {
      loop_ub = 1;
    } else {
      loop_ub = colidx[colidx.size(0) - 1];
    }
    for (i = 0; i <= loop_ub - 2; i++) {
      s->rowidx[i] = rowidx[i];
    }
    s->colidx.set_size(colidx.size(0));
    loop_ub = colidx.size(0);
    for (i = 0; i < loop_ub; i++) {
      s->colidx[i] = colidx[i];
    }
    for (int col{0}; col <= idx - 2; col++) {
      s->d[col] = tmpd[col];
    }
    s->b_fillIn();
  } else {
    int b_n;
    int i;
    int i1;
    int loop_ub;
    S.set_size(m, n);
    loop_ub = m * n;
    for (i = 0; i < loop_ub; i++) {
      S[i] = rtNaN;
    }
    b_n = n;
    for (int col{0}; col < b_n; col++) {
      i = colidx[col];
      i1 = colidx[col + 1] - 1;
      for (int idx{i}; idx <= i1; idx++) {
        S[(rowidx[idx - 1] + S.size(0) * col) - 1] = a * d[idx - 1];
      }
    }
    if (m < 1) {
      i = 0;
    } else {
      i = m;
    }
    if (n < 1) {
      loop_ub = 0;
    } else {
      loop_ub = n;
    }
    b_n = 0;
    i1 = i * loop_ub;
    for (int col{0}; col < i1; col++) {
      if (S[col % i + S.size(0) * static_cast<int>(
                                      static_cast<unsigned int>(col) /
                                      static_cast<unsigned int>(i))] != 0.0) {
        b_n++;
      }
    }
    s->m = i;
    s->n = loop_ub;
    if (b_n < 1) {
      b_n = 1;
    }
    s->d.set_size(b_n);
    for (i1 = 0; i1 < b_n; i1++) {
      s->d[i1] = 0.0;
    }
    s->colidx.set_size(loop_ub + 1);
    for (i1 = 0; i1 <= loop_ub; i1++) {
      s->colidx[i1] = 0;
    }
    s->colidx[0] = 1;
    s->rowidx.set_size(b_n);
    for (i1 = 0; i1 < b_n; i1++) {
      s->rowidx[i1] = 0;
    }
    s->rowidx[0] = 1;
    b_n = 0;
    for (int col{0}; col < loop_ub; col++) {
      for (int idx{0}; idx < i; idx++) {
        double xrc;
        xrc = S[idx + S.size(0) * col];
        if (xrc != 0.0) {
          s->rowidx[b_n] = idx + 1;
          s->d[b_n] = xrc;
          b_n++;
        }
      }
      s->colidx[col + 1] = b_n + 1;
    }
  }
}

//
// Arguments    : const sparse *varargin_2
//                sparse *c
// Return Type  : void
//
void sparse::vertcat(const sparse *varargin_2, sparse *c) const
{
  int cnfixeddim;
  int cnvardim;
  int i;
  int numalloc;
  boolean_T allEmpty;
  boolean_T emptyflag_idx_0;
  boolean_T emptyflag_idx_1;
  cnfixeddim = n;
  if ((m == 0) || (n == 0)) {
    emptyflag_idx_0 = true;
  } else {
    emptyflag_idx_0 = false;
  }
  if ((varargin_2->m == 0) || (varargin_2->n == 0)) {
    emptyflag_idx_1 = true;
  } else {
    emptyflag_idx_1 = false;
  }
  allEmpty = (emptyflag_idx_0 && emptyflag_idx_1);
  if ((!emptyflag_idx_1) && emptyflag_idx_0) {
    cnfixeddim = varargin_2->n;
  }
  numalloc = 0;
  cnvardim = 0;
  if (allEmpty || (!emptyflag_idx_0)) {
    numalloc = colidx[colidx.size(0) - 1] - 1;
    cnvardim = m;
  }
  if (allEmpty || (!emptyflag_idx_1)) {
    numalloc =
        (numalloc + varargin_2->colidx[varargin_2->colidx.size(0) - 1]) - 1;
    cnvardim += varargin_2->m;
  }
  c->m = cnvardim;
  c->n = cnfixeddim;
  if (numalloc < 1) {
    numalloc = 1;
  }
  c->d.set_size(numalloc);
  c->colidx.set_size(cnfixeddim + 1);
  c->colidx[0] = 1;
  c->rowidx.set_size(numalloc);
  for (i = 0; i < numalloc; i++) {
    c->d[i] = 0.0;
    c->rowidx[i] = 0;
  }
  for (cnvardim = 0; cnvardim < cnfixeddim; cnvardim++) {
    c->colidx[cnvardim + 1] = 1;
  }
  c->fillIn();
  cnvardim = -1;
  if ((m == 0) || (n == 0)) {
    emptyflag_idx_0 = true;
  } else {
    emptyflag_idx_0 = false;
  }
  if ((varargin_2->m == 0) || (varargin_2->n == 0)) {
    emptyflag_idx_1 = true;
  } else {
    emptyflag_idx_1 = false;
  }
  i = c->n;
  for (int ccol{0}; ccol < i; ccol++) {
    int i1;
    int kpend;
    int kpend_tmp;
    numalloc = 0;
    if (!emptyflag_idx_0) {
      cnfixeddim = colidx[ccol];
      kpend_tmp = colidx[ccol + 1];
      kpend = kpend_tmp - 1;
      for (int kp{cnfixeddim}; kp <= kpend; kp++) {
        i1 = ((cnvardim + kp) - cnfixeddim) + 1;
        c->rowidx[i1] = rowidx[kp - 1];
        c->d[i1] = d[kp - 1];
      }
      cnvardim = (cnvardim + kpend_tmp) - colidx[ccol];
      numalloc = m;
    }
    if (!emptyflag_idx_1) {
      cnfixeddim = varargin_2->colidx[ccol];
      kpend_tmp = varargin_2->colidx[ccol + 1];
      kpend = kpend_tmp - 1;
      for (int kp{cnfixeddim}; kp <= kpend; kp++) {
        i1 = ((cnvardim + kp) - cnfixeddim) + 1;
        c->rowidx[i1] = varargin_2->rowidx[kp - 1] + numalloc;
        c->d[i1] = varargin_2->d[kp - 1];
      }
      cnvardim = (cnvardim + kpend_tmp) - varargin_2->colidx[ccol];
    }
    c->colidx[ccol + 1] = cnvardim + 2;
  }
}

} // namespace coder

//
// File trailer for sparse1.cpp
//
// [EOF]
//
