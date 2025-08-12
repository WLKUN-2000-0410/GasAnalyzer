//
// File: introsort.cpp
//
// MATLAB Coder version            : 5.5
// C/C++ source code generated on  : 21-Jul-2025 17:47:14
//

// Include Files
#include "introsort.h"
#include "anonymous_function.h"
#include "cal_baseline_chongda_internal_types.h"
#include "heapsort.h"
#include "insertionsort.h"
#include "rt_nonfinite.h"
#include "stack1.h"
#include "coder_array.h"
#include "coder_bounded_array.h"

// Function Definitions
//
// Arguments    : ::coder::array<int, 1U> &x
//                int xend
//                const anonymous_function *cmp
// Return Type  : void
//
namespace coder {
namespace internal {
void introsort(::coder::array<int, 1U> &x, int xend,
               const anonymous_function *cmp)
{
  struct_T frame;
  if (xend > 1) {
    if (xend <= 32) {
      insertionsort(x, 1, xend, cmp);
    } else {
      stack st;
      int MAXDEPTH;
      int i;
      int j;
      int pmax;
      int pmin;
      int pow2p;
      boolean_T exitg1;
      pmax = 31;
      pmin = 0;
      exitg1 = false;
      while ((!exitg1) && (pmax - pmin > 1)) {
        j = (pmin + pmax) >> 1;
        pow2p = 1 << j;
        if (pow2p == xend) {
          pmax = j;
          exitg1 = true;
        } else if (pow2p > xend) {
          pmax = j;
        } else {
          pmin = j;
        }
      }
      MAXDEPTH = (pmax - 1) << 1;
      frame.xstart = 1;
      frame.xend = xend;
      frame.depth = 0;
      pmax = MAXDEPTH << 1;
      st.d.size[0] = pmax;
      for (i = 0; i < pmax; i++) {
        st.d.data[i] = frame;
      }
      st.d.data[0] = frame;
      st.n = 1;
      while (st.n > 0) {
        int frame_tmp_tmp;
        frame_tmp_tmp = st.n - 1;
        frame = st.d.data[st.n - 1];
        st.n--;
        i = frame.xend - frame.xstart;
        if (i + 1 <= 32) {
          insertionsort(x, frame.xstart, frame.xend, cmp);
        } else if (frame.depth == MAXDEPTH) {
          b_heapsort(x, frame.xstart, frame.xend, cmp);
        } else {
          int pivot;
          boolean_T varargout_1;
          pow2p = (frame.xstart + i / 2) - 1;
          i = x[frame.xstart - 1];
          pmax = cmp->workspace.a[x[pow2p] - 1];
          pmin = cmp->workspace.a[i - 1];
          if (pmax < pmin) {
            varargout_1 = true;
          } else if (pmax == pmin) {
            varargout_1 =
                (cmp->workspace.b[x[pow2p] - 1] < cmp->workspace.b[i - 1]);
          } else {
            varargout_1 = false;
          }
          if (varargout_1) {
            x[frame.xstart - 1] = x[pow2p];
            x[pow2p] = i;
          }
          if (cmp->workspace.a[x[frame.xend - 1] - 1] <
              cmp->workspace.a[x[frame.xstart - 1] - 1]) {
            varargout_1 = true;
          } else {
            i = x[frame.xend - 1] - 1;
            pmax = x[frame.xstart - 1] - 1;
            if (cmp->workspace.a[i] == cmp->workspace.a[pmax]) {
              varargout_1 = (cmp->workspace.b[i] < cmp->workspace.b[pmax]);
            } else {
              varargout_1 = false;
            }
          }
          if (varargout_1) {
            pmax = x[frame.xstart - 1];
            x[frame.xstart - 1] = x[frame.xend - 1];
            x[frame.xend - 1] = pmax;
          }
          if (cmp->workspace.a[x[frame.xend - 1] - 1] <
              cmp->workspace.a[x[pow2p] - 1]) {
            varargout_1 = true;
          } else {
            i = x[frame.xend - 1] - 1;
            if (cmp->workspace.a[i] == cmp->workspace.a[x[pow2p] - 1]) {
              varargout_1 =
                  (cmp->workspace.b[i] < cmp->workspace.b[x[pow2p] - 1]);
            } else {
              varargout_1 = false;
            }
          }
          if (varargout_1) {
            pmax = x[pow2p];
            x[pow2p] = x[frame.xend - 1];
            x[frame.xend - 1] = pmax;
          }
          pivot = x[pow2p] - 1;
          x[pow2p] = x[frame.xend - 2];
          x[frame.xend - 2] = pivot + 1;
          pmin = frame.xstart - 1;
          j = frame.xend - 2;
          int exitg2;
          do {
            int exitg3;
            exitg2 = 0;
            pmin++;
            do {
              exitg3 = 0;
              i = cmp->workspace.a[x[pmin] - 1];
              if (i < cmp->workspace.a[pivot]) {
                varargout_1 = true;
              } else if (i == cmp->workspace.a[pivot]) {
                varargout_1 =
                    (cmp->workspace.b[x[pmin] - 1] < cmp->workspace.b[pivot]);
              } else {
                varargout_1 = false;
              }
              if (varargout_1) {
                pmin++;
              } else {
                exitg3 = 1;
              }
            } while (exitg3 == 0);
            j--;
            do {
              exitg3 = 0;
              i = cmp->workspace.a[x[j] - 1];
              if (cmp->workspace.a[pivot] < i) {
                varargout_1 = true;
              } else if (cmp->workspace.a[pivot] == i) {
                varargout_1 =
                    (cmp->workspace.b[pivot] < cmp->workspace.b[x[j] - 1]);
              } else {
                varargout_1 = false;
              }
              if (varargout_1) {
                j--;
              } else {
                exitg3 = 1;
              }
            } while (exitg3 == 0);
            if (pmin + 1 >= j + 1) {
              exitg2 = 1;
            } else {
              pmax = x[pmin];
              x[pmin] = x[j];
              x[j] = pmax;
            }
          } while (exitg2 == 0);
          x[frame.xend - 2] = x[pmin];
          x[pmin] = pivot + 1;
          if (pmin + 2 < frame.xend) {
            st.d.data[frame_tmp_tmp].xstart = pmin + 2;
            st.d.data[frame_tmp_tmp].xend = frame.xend;
            st.d.data[frame_tmp_tmp].depth = frame.depth + 1;
            st.n = frame_tmp_tmp + 1;
          }
          if (frame.xstart < pmin + 1) {
            st.d.data[st.n].xstart = frame.xstart;
            st.d.data[st.n].xend = pmin + 1;
            st.d.data[st.n].depth = frame.depth + 1;
            st.n++;
          }
        }
      }
    }
  }
}

//
// Arguments    : ::coder::array<int, 1U> &x
//                int xstart
//                int xend
// Return Type  : void
//
void introsort(::coder::array<int, 1U> &x, int xstart, int xend)
{
  struct_T frame;
  int nsort;
  int pmax;
  if (xstart < xend) {
    nsort = (xend - xstart) + 1;
    if (nsort <= 32) {
      insertionsort(x, xstart, xend);
    } else {
      stack st;
      int MAXDEPTH;
      int pivot;
      int pmin;
      int pow2p;
      boolean_T exitg1;
      pmax = 31;
      pmin = 0;
      exitg1 = false;
      while ((!exitg1) && (pmax - pmin > 1)) {
        pivot = (pmin + pmax) >> 1;
        pow2p = 1 << pivot;
        if (pow2p == nsort) {
          pmax = pivot;
          exitg1 = true;
        } else if (pow2p > nsort) {
          pmax = pivot;
        } else {
          pmin = pivot;
        }
      }
      MAXDEPTH = (pmax - 1) << 1;
      frame.xstart = xstart;
      frame.xend = xend;
      frame.depth = 0;
      nsort = MAXDEPTH << 1;
      st.d.size[0] = nsort;
      for (pmax = 0; pmax < nsort; pmax++) {
        st.d.data[pmax] = frame;
      }
      st.d.data[0] = frame;
      st.n = 1;
      while (st.n > 0) {
        pow2p = st.n - 1;
        frame = st.d.data[st.n - 1];
        st.n--;
        pmax = frame.xend - frame.xstart;
        if (pmax + 1 <= 32) {
          insertionsort(x, frame.xstart, frame.xend);
        } else if (frame.depth == MAXDEPTH) {
          b_heapsort(x, frame.xstart, frame.xend);
        } else {
          nsort = (frame.xstart + pmax / 2) - 1;
          pmax = x[frame.xstart - 1];
          if (x[nsort] < pmax) {
            x[frame.xstart - 1] = x[nsort];
            x[nsort] = pmax;
          }
          if (x[frame.xend - 1] < x[frame.xstart - 1]) {
            pmin = x[frame.xstart - 1];
            x[frame.xstart - 1] = x[frame.xend - 1];
            x[frame.xend - 1] = pmin;
          }
          if (x[frame.xend - 1] < x[nsort]) {
            pmin = x[nsort];
            x[nsort] = x[frame.xend - 1];
            x[frame.xend - 1] = pmin;
          }
          pivot = x[nsort];
          x[nsort] = x[frame.xend - 2];
          x[frame.xend - 2] = pivot;
          nsort = frame.xstart - 1;
          pmax = frame.xend - 2;
          int exitg2;
          do {
            exitg2 = 0;
            for (nsort++; x[nsort] < pivot; nsort++) {
            }
            for (pmax--; pivot < x[pmax]; pmax--) {
            }
            if (nsort + 1 >= pmax + 1) {
              exitg2 = 1;
            } else {
              pmin = x[nsort];
              x[nsort] = x[pmax];
              x[pmax] = pmin;
            }
          } while (exitg2 == 0);
          x[frame.xend - 2] = x[nsort];
          x[nsort] = pivot;
          if (nsort + 2 < frame.xend) {
            st.d.data[pow2p].xstart = nsort + 2;
            st.d.data[pow2p].xend = frame.xend;
            st.d.data[pow2p].depth = frame.depth + 1;
            st.n = pow2p + 1;
          }
          if (frame.xstart < nsort + 1) {
            st.d.data[st.n].xstart = frame.xstart;
            st.d.data[st.n].xend = nsort + 1;
            st.d.data[st.n].depth = frame.depth + 1;
            st.n++;
          }
        }
      }
    }
  }
}

} // namespace internal
} // namespace coder

//
// File trailer for introsort.cpp
//
// [EOF]
//
