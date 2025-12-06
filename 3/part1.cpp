#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
using namespace std;


inline int get_max(const string &s, int l, int r) {
    return max_element(s.begin() + l, s.begin() + r + 1) - s.begin();
}

int main() {
    string s;
    int ans = 0;
    while (cin >> s) {
        int n = s.size();
        int ix = get_max(s, 0, n-1);
        int num = s[ix]-'0';
        bool inv = 0;
        if (ix == n-1) {
            ix = get_max(s, 0, ix-1);
            inv = 1;
        } else {
            ix = get_max(s, ix+1, n-1);
        }
        if (inv) {
            num = 10 * (s[ix]-'0') + num;
        } else {
            num = num*10 + s[ix]-'0';
        }
        debug("%d\n", num);
        ans += num;
    }
    cout << ans;
    return 0;
}