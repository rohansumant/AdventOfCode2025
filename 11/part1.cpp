#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
#include <fstream>
using namespace std;

typedef long long ll;

unordered_map<string, set<string>> G;
unordered_map<string, int> dp;

vector<string> split(const string &line, const string &dm) {
  vector<string> words;
  int start = 0;
  for (auto ix = line.find(dm, start); ix != string::npos;
       start = ix + dm.size(), ix = line.find(dm, start)) {
    if (ix - start > 0)
      words.push_back(line.substr(start, ix - start));
  }
  words.push_back(line.substr(start));
  return words;
}

int dfs(const string &word) {
  if (word == "out") {
    return 1;
  }
  if (dp.count(word))
    return dp[word];
  int ans = 0;
  for (auto &ch : G[word]) {
    ans += dfs(ch);
  }
  dp[word] = ans;
  return ans;
}

int main() {
  ifstream input_file("inp2.txt");
  for (string line; getline(input_file, line);) {
    auto words = split(line, " ");
    words[0].pop_back();
    G[words[0]] = set<string>(words.begin() + 1, words.end());
  }
  cout << dfs("you") << endl;
  return 0;
}
