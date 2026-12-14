#include "data_structures/modint.hpp"
#include "data_structures/polynomial.hpp"
#include "starter.hpp"

using mint = Mint<998244353>;
using poly = Polynomial<mint>;

// https://judge.yosupo.jp/problem/convolution_mod
// 179ms
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  // mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

  int n, m;
  cin >> n >> m;
  poly a(n), b(m);
  cin >> a >> b;
  cout << a * b << '\n';
}
