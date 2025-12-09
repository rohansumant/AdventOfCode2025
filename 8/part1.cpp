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

ll dist(const array<int, 3> &a, const array<int, 3> &b) {
  ll dist = 0;
  for (int i = 0; i < 3; i++) {
    dist += (0LL + a[i] - b[i]) * (0LL + a[i] - b[i]);
  }
  return dist;
}

struct DSU {
  int n;
  vector<int> size, par;
  DSU(int _n) : n(_n) {
    size.resize(n);
    par.resize(n);
    for (int i = 0; i < n; i++) {
      par[i] = i;
      size[i] = 1;
    }
  }

  int find(int x) {
    if (x == par[x]) {
      return x;
    }
    return par[x] = find(par[x]);
  }

  void merge(int _x, int _y) {
    auto x = find(_x), y = find(_y);
    debug("%d %d: %d %d\n", _x, _y, x, y);
    if (x == y)
      return;
    if (size[x] < size[y]) {
      par[x] = y;
      size[y] += size[x];
      size[x] = 0;
      debug("merging %d into %d: %d\n", x, y, size[y]);
    } else {
      par[y] = x;
      size[x] += size[y];
      size[y] = 0;
      debug("merging %d into %d: %d\n", y, x, size[x]);
    }
  }
};

int main() {
  vector<array<int, 3>> inp;
  ifstream input_file("inp2");
  for (string line; getline(input_file, line);) {
    auto res = split(line, ',');
    array<int, 3> arr;
    for (int i = 0; i < 3; i++) {
      arr[i] = stoi(res[i]);
      debug("%d, ", arr[i]);
    }
    debug("\n");
    inp.push_back(arr);
  }
  int n = inp.size();
  debug("inp size: %d\n", n);

  vector<array<ll, 3>> pairs;
  pairs.reserve(n * (n - 1) / 2);
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      pairs.push_back({i, j, dist(inp[i], inp[j])});
    }
  }
  sort(pairs.begin(), pairs.end(),
       [](auto &p1, auto &p2) { return p1[2] < p2[2]; });

  const int N = 1000;
  DSU dsu(n);
  for (int i = 0; i < N; i++) {
    dsu.merge(pairs[i][0], pairs[i][1]);
  }

  auto sz = dsu.size;
  sort(sz.begin(), sz.end(), greater<int>());

  ll ans = 1;
  for (int i = 0; i < 3; i++)
    ans *= sz[i];

  cout << ans << endl;

  return 0;
}
