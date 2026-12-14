#ifndef POLYNOMIAL_HPP
#define POLYNOMIAL_HPP

#include "algorithms/convolution.hpp"
#include "starter.hpp"

template <class T> struct Polynomial {
  vector<T> p;
  Polynomial(int n) : p(n) {}
  Polynomial(const vector<T>& p_) : p(p_) {}
  T& operator[](int i) { return p[i]; }
  const T& operator[](int i) const { return p[i]; }
  int size() const { return (int)p.size(); }
  Polynomial& operator*=(const Polynomial& rhs) {
    p = convolution(p, rhs.p);
    return *this;
  }
  friend Polynomial operator*(const Polynomial& lhs, const Polynomial& rhs) { return Polynomial(lhs) *= rhs; }
  friend ostream& operator<<(ostream& os, const Polynomial rhs) {
    int n = rhs.size();
    FOR(i,n) {
      os << rhs[i];
      if(i < n - 1) os << ' ';
    }
    return os;
  }
  friend istream& operator>>(istream& is, Polynomial& rhs) {
    int n = rhs.size();
    FOR(i,n) is >> rhs[i];
    return is;
  }
};

#endif
