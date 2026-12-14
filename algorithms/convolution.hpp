#ifndef CONVOLUTION_HPP
#define CONVOLUTION_HPP

#include "starter.hpp"
#include "utilities/bits.hpp"

template <class T> 
vector<T> convolution(const vector<T>& a_, const vector<T>& b_) {
  if(a_.empty() || b_.empty()) return vector<T>();
  int m = (int)a_.size() + (int)b_.size() - 1;
  int n = bits::high_bit(m);
  if(n < m) n <<= 1;
  auto [g, order] = T::primitive_root_and_order();
  assert(order % n == 0);
  int lg = bits::high_bit_index(n);
  auto a = a_, b = b_;
  a.resize(n, 0), b.resize(n, 0);
  vector<T> w = {1}, w_inv = {1};
  w.reserve(n >> 1); w_inv.reserve(n >> 1);
  FOR(i,lg-1) {
    T pr = g.pow(order >> (i + 2));
    T pr_inv = pr.inv();
    FOR(j,(1 << i)) {
      w.push_back(w[j] * pr);
      w_inv.push_back(w_inv[j] * pr_inv);
    }
  }
  auto butterfly_x2 = [](T& x, T& y, T w_) {
    T x_tmp = x, y1 = y * w_;
    x += y1; y = x_tmp - y1;
  };
  auto butterfly = [&](vector<T>& v) {
    for(int i = lg - 1; i >= 0; i--) {
      for(int j = 0; j < n; j += 1 << (i + 1)) {
        T w_j = w[j >> (i + 1)];
        for(int k = j; k < (j | (1 << i)); k++)
          butterfly_x2(v[k], v[k | (1 << i)], w_j);
      }
    }
  };
  auto butterfly_x2_inv = [](T& x, T& y, T w_) {
    T x_tmp = x;
    x += y; y = (x_tmp - y) * w_;
  };
  auto butterfly_inv = [&](vector<T>& v) {
    FOR(i,lg) {
      for(int j = 0; j < n; j += 1 << (i + 1)) {
        T w_j = w_inv[j >> (i + 1)];
        for(int k = j; k < (j | (1 << i)); k++)
          butterfly_x2_inv(v[k], v[k | (1 << i)], w_j);
      }
    }
    T n_inv = T(n).inv();
    for(T& x: a) x *= n_inv;
  };
  butterfly(a); butterfly(b);
  FOR(i,n) a[i] *= b[i];
  butterfly_inv(a);
  a.resize(m);
  return a;
}

#endif