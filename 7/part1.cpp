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
  int ans = 0;
  for (int i = 1; i < n; i++) {
    for (int j = 0; j < m; j++) {
      const char &above = inp[i - 1][j];
      char &curr = inp[i][j];
      if (above == 'S' || above == '|') {
        if (curr == '^') {
          if (j > 0)
            inp[i][j - 1] = '|';
          if (j < m - 1)
            inp[i][j + 1] = '|';
          ans++;
        } else {
          // if (curr != '.') {
          //   debug("%c at %d,%d\n", curr, i, j);
          // }
          // assert(curr == '.');
          curr = '|';
        }
      }
    }
  }
  cout << ans << endl;
}
