#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

vector<string> split(const string &s, const char &dm) {
  int n = s.size();
  vector<string> ans;
  for (int i = 0, j; i < n; i = j + 1) {
    for (j = i; j < n && s[j] != dm;) {
      j++;
    }
    if (j - i)
      ans.push_back(s.substr(i, j - i));
  }
  return ans;
}

int main() {
  vector<string> inp;
  for (string line; cin >> line;) {
    inp.push_back(line);
  }
  int n = inp.size(), m = inp[0].size();
  vector<vector<ll>> dp(n, vector<ll>(m));
  for (int j = 0; j < m; j++) {
    if (inp[0][j] == 'S') {
      dp[0][j] = 1;
    }
  }

  for (int i = 1; i < n; i++) {
    for (int j = 0; j < m; j++) {
      const char &above = inp[i - 1][j];
      char &curr = inp[i][j];
      if (above == 'S' || above == '|') {
        if (curr == '^') {
          if (j > 0) {
            inp[i][j - 1] = '|';
            dp[i][j - 1] += dp[i - 1][j];
          }
          if (j < m - 1) {
            inp[i][j + 1] = '|';
            dp[i][j + 1] += dp[i - 1][j];
          }
        } else {
          // if (curr != '.') {
          //   debug("%c at %d,%d\n", curr, i, j);
          // }
          // assert(curr == '.');
          curr = '|';
          dp[i][j] += dp[i - 1][j];
        }
      }
    }
  }
  // cout << ans << endl;
  ll ans = 0;
  for (int j = 0; j < m; j++) {
    ans += dp[n - 1][j];
  }
  cout << ans << endl;
}
