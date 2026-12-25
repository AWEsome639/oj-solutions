#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        char buf[100005];
        if (scanf("%d %s", &n, buf) != 2) break;
        string s(buf, buf + n);
        vector<int> ones;
        ones.reserve(n);
        for (int i = 0; i < n; i++) if (s[i] == '1') ones.push_back(i);
        if (ones.empty()) { out += "0\n"; continue; }
        vector<int> items;
        items.reserve(n + 2);
        int pre = ones[0];
        int suf = n - 1 - ones.back();
        if (pre > 0) items.push_back(2 * pre);
        if (suf > 0) items.push_back(2 * suf);
        for (size_t k = 0; k + 1 < ones.size(); k++) {
            int g = ones[k + 1] - ones[k] - 1;
            if (g > 0) { items.push_back(g); items.push_back(g); }
        }
        sort(items.begin(), items.end(), greater<int>());
        ll S2 = 0;
        for (int idx = 0; idx < (int)items.size(); idx++) {
            ll val = (ll)items[idx] - 2LL * idx;
            if (val <= 0) break;
            S2 += val;
        }
        ll saved = (S2 + 1) / 2;
        out += to_string((ll)n - saved);
        out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
