#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
using namespace std;

int main() {
  vector<string> a;
  for (string s; cin >> s;) {
    a.push_back(s);
  }
  int n = a.size(), m = a[0].size();

  auto valid = [n, m](int x, int y) {
    return min(x, y) >= 0 && x < n && y < m;
  };

  auto neighbors = [n, m, valid](int x, int y) {
    const int dl[] = {-1, 0, 1};
    vector<pair<int, int>> ans;
    for (int dx : dl) {
      for (int dy : dl) {
        if (dx == 0 && dy == 0)
          continue;
        int nx = x + dx, ny = y + dy;
        if (!valid(nx, ny))
          continue;
        ans.push_back({nx, ny});
      }
    }
    return ans;
  };

  auto ok = [&](int x, int y) {
    if (a[x][y] != '@')
      return false;
    int cnt = 0;
    for (auto [nx, ny] : neighbors(x, y)) {
      if (a[nx][ny] == '@')
        cnt++;
    }
    return cnt < 4;
  };

  vector<vector<int>> vis(n, vector<int>(m));
  queue<array<int, 3>> q; // {x,y,gen}

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (ok(i, j)) {
        q.push({{i, j, 1}});
      }
    }
  }

  int ans = 0;
  while (!q.empty()) {
    auto [x, y, gen] = q.front();
    q.pop();
    vis[x][y] = gen;
    if (ok(x, y)) {
      debug("%d %d\n", x, y);
      ans++;
      a[x][y] = '.';
    } else {
      continue;
    }
    for (auto [nx, ny] : neighbors(x, y)) {
      if (a[nx][ny] == '.' || vis[nx][ny] >= gen + 1)
        continue;
      q.push({nx, ny, gen + 1});
    }
  }

  cout << ans << endl;
  return 0;
}
