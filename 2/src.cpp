#define DEBUG

#ifdef DEBUG
#define debug(...) printf(__VA_ARGS__)
#else
#define debug(...)
#endif

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

vector<string> split(const string &s, char d) {
    int n = s.size();
    int prev = -1;
    vector<string> ans;
    for (int i = 0; i < n; i++) {
        if (s[i] == d) {
            ans.push_back(s.substr(prev+1, i-prev-1));
            prev = i;
        }
    }
    ans.push_back(s.substr(prev+1, n-prev-1));
    return ans;
}

int gcd(int a, int b) {
    return !b ? a : gcd(b, a%b);
}

auto ok = [](ll x) -> bool {
        auto s = to_string(x);
        int n = s.size();
        int freq[10] = {};
        for (auto i: s) freq[i-'0']++;
        int g = 0;
        for (int i: freq) {
            g = gcd(g, i);
        }
        if (g == 1) return false;
        int len = 0;
        for (int i: freq) len += i / g;
        // cout << len << endl;
        // debug("%d\n", len);
        for (int i = 0; i < n; i += len) {
            if (s.substr(0, len) != s.substr(i, len)) return false;
        }
        return true;
    };

ll process(const string &_a, const string &_b) {
    ll a = stoll(_a), b = stoll(_b);
    assert(b >= a && b-a < 1000000);
    ll ans = 0;
    // a, b are close by in the input; just loop from a -> b
    for (ll i = a; i <= b; i++) {
        if (ok(i)) {
            debug("%lld\n", i);
            ans += i;
        }
    }
    return ans;
}

int main() {
    string inp;
    cin >> inp;
    vector<string> ranges = split(inp, ',');
    assert(ok(221221));
    ll ans = 0;
    for (auto s: ranges) {
        auto nums = split(s,'-');
        // cout << nums[0] << " " << nums[1] << endl;
        ans += process(nums[0], nums[1]);
    }
    cout << ans << endl;
    return 0;
}