#include <fstream>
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
  ifstream input_file("inp2.txt");
  vector<array<int, 2>> inp;
  for (string line; getline(input_file, line);) {
    array<int, 2> arr;
    const auto &v = split(line, ',');
    transform(v.begin(), v.end(), arr.begin(),
              [](string x) { return stoi(x); });
    swap(arr[0], arr[1]);
    inp.push_back(arr);
  }

  int n = inp.size();
  debug("inp size: %d\n", n);
  sort(inp.begin(), inp.end(), [](const auto &x, const auto &y) {
    if (x[0] == y[0]) {
      return x[1] < y[1];
    }
    return x[0] < y[0];
  });
  debug("%d %d\n", inp[n - 1][0], inp[n - 1][1]);
  debug("%d %d\n", inp[0][0], inp[0][1]);

  ll ans = 0;
  for (int i = 1; i < n; i++) {
    for (int j = 0; j < i; j++) {
      auto [x1, y1] = inp[j];
      auto [x2, y2] = inp[i];
      assert(x1 <= x2);
      ans = max(ans, (x2 - x1 + 1LL) * (1LL + abs(y1 - y2)));
    }
  }
  cout << ans << endl;
  return 0;
}
