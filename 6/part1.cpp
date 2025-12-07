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

typedef long long ll;

int main() {
  string line;
  vector<vector<string>> inp;
  while (getline(cin, line)) {
    inp.push_back(split(line, ' '));
    // for (auto it : inp.back()) {
    //   debug("%s, ", it.c_str());
    // }
    // debug("\n");
  }
  int R = inp.size(), C = inp[0].size();
  ll ans = 0;
  for (int c = 0; c < C; c++) {
    ll curr = inp[R - 1][c] == "*" ? 1 : 0;
    for (int r = 0; r < R - 1; r++) {
      if (inp[R - 1][c] == "*") {
        curr *= stoi(inp[r][c]);
      } else {
        curr += stoi(inp[r][c]);
      }
    }
    // debug("%lld\n", curr);
    ans += curr;
  }
  cout << ans << endl;
  return 0;
}
