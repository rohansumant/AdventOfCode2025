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

bool intersect(int x1, int y1, int x2, int y2, int p1, int q1, int p2, int q2) {
  // no parallel lines intersect (not even overlapping ones)
  if (x1 == x2 && p1 == p2)
    return false;
  if (y1 == y2 && q1 == q2)
    return false;
  if (x1 == x2) {
    assert(q1 == q2);
    int l = min(y1, y2), r = max(y1, y2);
    if (q1 <= l || q1 >= r)
      return false;
    int u = min(p1, p2), d = max(p1, p2);
    if (x1 <= u || x1 >= d)
      return false;
  } else {
    assert(y1 == y2);
    assert(p1 == p2);
    int l = min(q1, q2), r = max(q1, q2);
    if (y1 <= l || y1 >= r)
      return false;
    int u = min(x1, x2), d = max(x1, x2);
    if (p1 <= u || p2 >= d)
      return false;
  }
  return true;
}

int main() {
  ifstream input_file("inp.txt");
  vector<array<int, 2>> inp;
  for (string line; getline(input_file, line);) {
    array<int, 2> arr;
    const auto &v = split(line, ',');
    transform(v.begin(), v.end(), arr.begin(),
              [](string x) { return stoi(x); });
    // to be consistent with standard 2d array representation
    swap(arr[0], arr[1]);
    inp.push_back(arr);
  }

  int n = inp.size();
  ll ans = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i == j)
        continue;
      auto [x1, y1] = inp[i]; // top left
      auto [x2, y2] = inp[j]; // bottom right
      if (!(x1 <= x2 && y1 <= y2))
        continue;

      /*
       * Check for 2 things:
       * 1. No rect edge intersects with polygon
       * 2. All 4 points are inside the polygon (ray cast algorithm)
       * */

      bool isect = false;
      for (int k = 0; k < n; k++) {
        auto [lx1, ly1] = inp[k];
        auto [lx2, ly2] = inp[(k + 1) % n];
        bool isect = intersect(x1, y1, x2, y1, lx1, ly1, lx2, ly2) ||
                     intersect(x2, y1, x2, y2, lx1, ly1, lx2, ly2) ||
                     intersect(x2, y2, x1, y2, lx1, ly1, lx2, ly2) ||
                     intersect(x1, y2, x1, y1, lx1, ly1, lx2, ly2);
        if (isect)
          break;
      }
      if (!isect) {
        ll area = (1LL + y2 - y1) * (1LL + x2 - x1);
        ans = max(ans, area);

        debug("%d %d %d %d: %d\n", x1, y1, x2, y2, area);
      }
    }
  }
  cout << ans << endl;
  return 0;
}
