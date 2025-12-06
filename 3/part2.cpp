#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll process(const string &s) {
  int n = s.size();
  const int m = 13;
  vector<vector<ll>> dp(n, vector<ll>(m));
  dp[0][1] = s[0] - '0';
  for (int i = 1; i < n; i++) {
    int e = s[i] - '0';
    dp[i][0] = 0;
    for (int j = 1; j < m; j++) {
      dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - 1] * 10 + e);
    }
  }
  return dp[n - 1][m - 1];
}

int main() {
  string s;
  ll ans = 0;
  while (cin >> s) {
    ans += process(s);
  }
  cout << ans << endl;
  return 0;
}
