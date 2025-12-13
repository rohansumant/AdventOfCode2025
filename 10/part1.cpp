#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
#include <fstream>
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

int parse_indicator_lights(const string &s) {
  int result = 0;
  for (int i = 1; i < s.size() - 1; i++) {
    result |= s[i] == '#' ? (1 << (i - 1)) : 0;
  }
  return result;
}

int parse_buttons(const string &s) {
  auto contents = s.substr(1, s.size() - 2);
  int result = 0;
  for (auto word : split(contents, ',')) {
    int num = stoi(word);
    result |= (1 << num);
  }
  return result;
}

int process(const int &target, const vector<int> &v) {
  // for (int i : v) {
  //   debug("%d ", i);
  // }
  // debug("\n");
  if (!target)
    return 0;

  int n = v.size(), ans = n + 1;
  for (int i = 1; i < (1 << n); i++) {
    int curr = 0, cost = 0;
    for (int j = 0; (curr != target) && j < n; j++) {
      if (i & (1 << j)) {
        curr ^= v[j];
        cost++;
      }
    }
    if (curr == target) {
      ans = min(ans, cost);
    }
  }
  assert(ans <= n);
  return ans;
}

int main() {
  ifstream input_file("inp2.txt");
  int ans = 0;
  for (string line; getline(input_file, line);) {
    const auto &v = split(line, ' ');
    int target = parse_indicator_lights(v[0]);
    vector<int> res;
    for (int i = 1; i < v.size() - 1; i++) {
      res.push_back(parse_buttons(v[i]));
    }
    ans += process(target, res);
  }
  cout << ans << endl;
  return 0;
}
