#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    for (int tc = 0; tc < t; ++tc) {
        ll n, S;
        scanf("%lld %lld", &n, &S);
        if (tc > 0) out.push_back('\n');
        ll M = n * (n - 1) / 2;
        if (llabs(S) > M || ((S + M) & 1LL)) {
            out += "No\n";
            continue;
        }
        ll T = (S + M) / 2;
        vector<char> up(n, 0); // up[i] for step i from 1..n-1
        for (ll w = n - 1; w >= 1; --w) {
            if (T >= w) { T -= w; up[n - w] = 1; }
        }
        ll a = 0;
        out += to_string(a); out.push_back('\n');
        for (ll i = 1; i < n; ++i) {
            a += up[i] ? 1 : -1;
            out += to_string(a); out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
