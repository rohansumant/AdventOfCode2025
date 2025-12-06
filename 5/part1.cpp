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

  vector<ll> start, end;
  for (auto [s, e] : ranges) {
    assert(s <= e);
    start.push_back(s);
    end.push_back(e);
  }
  sort(start.begin(), start.end());
  sort(end.begin(), end.end());

  auto get = [](const vector<ll> &v, ll e) {
    return upper_bound(v.begin(), v.end(), e) - v.begin();
  };

  int ans = 0;
  for (auto q : queries) {
    int overlap = get(start, q) - get(end, q - 1);
    ans += overlap > 0 ? 1 : 0;
  }
  cout << ans << endl;
}
