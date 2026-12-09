#ifndef MAX_FLOW_HPP
#define MAX_FLOW_HPP

#include "starter.hpp"

// Mostly modified from https://github.com/atcoder/ac-library/blob/master/atcoder/maxflow.hpp
template <typename Cap>
Cap max_flow(const vector<vector<pair<int, Cap>>>& g, int s = 0, optional<int> t = nullopt) {
  struct FlowEdge {
    int v, rev;
    Cap cap;
  };
  int n = (int)g.size();
  int _t = t.value_or(n - 1);
  vector<vector<FlowEdge>> gr(n);
  FOR(u,n) {
    for(auto [v, cap]: g[u]) {
      if(u == v) continue;
      gr[u].emplace_back(v, (int)gr[v].size(), cap);
      gr[v].emplace_back(u, (int)gr[u].size() - 1, 0);
    }
  }
  vector<int> level(n), ptr(n);
  queue<int> q;
  auto bfs = [&]() -> bool {
    fill(level.begin(), level.end(), -1);
    level[s] = 0;
    q = {};
    q.push(s);
    while(!q.empty()) {
      int u = q.front();
      q.pop();
      for(auto e: gr[u]) {
        if(e.cap == 0 || level[e.v] != -1) continue;
        level[e.v] = level[u] + 1;
        if(e.v == _t) return true;
        q.push(e.v);
      }
    }
    return false;
  };
  auto dfs = [&](auto self, int u, Cap up) -> Cap {
    if(u == s) return up;
    Cap res = 0;
    int level_u = level[u];
    for(int& i = ptr[u]; i < (int)gr[u].size(); i++) {
      auto& e = gr[u][i];
      if(level[e.v] >= level_u || gr[e.v][e.rev].cap == 0) continue;
      Cap pushed = self(self, e.v, min(up - res, gr[e.v][e.rev].cap));
      if(pushed == 0) continue;
      e.cap += pushed;
      gr[e.v][e.rev].cap -= pushed;
      res += pushed;
      if(res == up) return res;
    }
    level[u] = n;
    return res;
  };
  Cap res = 0;
  while(true) {
    if(!bfs()) break;
    fill(ptr.begin(), ptr.end(), 0);
    Cap pushed = dfs(dfs, _t, numeric_limits<Cap>::max());
    if(pushed == 0) break; 
    res += pushed;
  }
  return res;
}

#endif