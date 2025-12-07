#include <functional>
#include <numeric>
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
  vector<string> inp;
  while (getline(cin, line)) {
    inp.push_back(line);
  }
  int R = inp.size(), C = inp[0].size();
  ll ans = 0;
  vector<int> nums;
  for (int c = C - 1; c >= 0; c--) {
    int curr = 0;
    for (int r = 0; r < R - 1; r++) {
      if (inp[r][c] == ' ')
        continue;
      int e = inp[r][c] - '0';
      curr = curr * 10 + e;
    }
    nums.push_back(curr);
    if (inp[R - 1][c] != ' ') {
      for (auto it : nums)
        debug("%d\n", it);
      ll result;
      if (inp[R - 1][c] == '*')
        result = accumulate(nums.begin(), nums.end(), 1L, multiplies<ll>());
      else
        result = accumulate(nums.begin(), nums.end(), 0L, plus<ll>());
      ans += result;
      nums.clear();
      c--;
    }
  }
  assert(nums.empty());
  cout << ans << endl;
  return 0;
}
