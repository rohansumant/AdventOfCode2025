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
    for (j = i + 1; j < n && s[j] != dm;) {
      j++;
    }
    if (j - i)
      ans.push_back(s.substr(i, j - i));
  }
  return ans;
}

int main() {
  string line;
  vector<pair<ll, ll>> ranges;
  vector<ll> queries;
  bool is_range = true;
  while (getline(cin, line)) {
    if (line.size() == 0) {
      is_range = false;
      continue;
    }
    if (is_range) {
      auto v = split(line, '-');
      ranges.push_back({stoll(v[0]), stoll(v[1])});
    } else {
      queries.push_back(stoll(line));
    }
  }

  ll ans = 0;
  map<ll, int> mp;
  for (auto [l, r] : ranges) {
    mp[l] += 1;
    mp[r + 1] -= 1;
  }

  ll prev = 0;
  int overlap = 0;
  for (auto [k, v] : mp) {
    assert(overlap >= 0);
    ans += min(1, overlap) * (k - prev);
    prev = k;
    overlap += v;
  }
  cout << ans << endl;
}
