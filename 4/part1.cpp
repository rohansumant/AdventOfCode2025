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
  int ans = 0;

  auto ok = [&](int x, int y) {
    if (a[x][y] != '@')
      return false;
    const int dl[] = {-1, 0, 1};
    int cnt = 0;
    for (int dx : dl) {
      for (int dy : dl) {
        if (dx == 0 && dy == 0)
          continue;
        int nx = x + dx, ny = y + dy;
        if (min(nx, ny) >= 0 && nx < n && ny < m) {
          cnt += a[nx][ny] == '@' ? 1 : 0;
        }
      }
    }
    return cnt < 4;
  };

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      const int dl[] = {-1, 0, 1};
      if (ok(i, j)) {
        ans++;
      }
    }
  }
  cout << ans << endl;
  return 0;
}
