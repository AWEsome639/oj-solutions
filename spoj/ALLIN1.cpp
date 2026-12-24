#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> types;
    vector<ll> args;
    ll t;
    while (cin >> t) {
        if (t == -1) break;
        ll x;
        if (!(cin >> x)) break;
        types.push_back((int)t);
        args.push_back(x);
    }
    vector<ll> coords;
    coords.reserve(types.size());
    for (size_t i = 0; i < types.size(); ++i)
        if (types[i] == 1) coords.push_back(args[i]);
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    int M = (int)coords.size();
    vector<int> freq(M, 0), bit(M + 1, 0);
    auto add = [&](int idx, int d) {
        freq[idx] += d;
        for (int i = idx + 1; i <= M; i += i & -i) bit[i] += d;
    };
    auto sumFirst = [&](int cntIdx) -> ll {
        ll s = 0;
        for (int i = cntIdx; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    int highMask = 1;
    while ((highMask << 1) <= M) highMask <<= 1;
    auto kth = [&](int k) -> int {
        int idx = 0;
        for (int step = highMask; step > 0; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= M && bit[nxt] < k) {
                idx = nxt;
                k -= bit[nxt];
            }
        }
        return idx; // 0-based coordinate index
    };
    ll total = 0;
    string out;
    out.reserve(types.size() * 3);
    for (size_t i = 0; i < types.size(); ++i) {
        int ty = types[i];
        ll x = args[i];
        if (ty == 1) {
            int idx = (int)(lower_bound(coords.begin(), coords.end(), x) - coords.begin());
            add(idx, 1);
            total++;
        } else if (ty == 2) {
            int idx = (int)(lower_bound(coords.begin(), coords.end(), x) - coords.begin());
            if (idx < M && coords[idx] == x && freq[idx] > 0) {
                add(idx, -1);
                total--;
            }
        } else if (ty == 3) {
            int idx = (int)(lower_bound(coords.begin(), coords.end(), x) - coords.begin());
            if (idx < M && coords[idx] == x && freq[idx] > 0) {
                out += to_string(sumFirst(idx) + 1);
                out.push_back('\n');
            } else out += "-1\n";
        } else if (ty == 4) {
            if (x < 1 || x > total) out += "-1\n";
            else {
                out += to_string(coords[kth((int)x)]);
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
