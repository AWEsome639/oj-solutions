#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct SplitMixHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(ll x) const {
        static const uint64_t FIXED_RANDOM = 0x123456789abcdefULL;
        return splitmix64((uint64_t)x + FIXED_RANDOM);
    }
};

struct Frame { ll s; int idx; ll digit; Frame(ll a=0,int b=0,ll c=0):s(a),idx(b),digit(c){} };

int main() {
    ll K; int Q, D, M;
    if (!(cin >> K >> Q >> D >> M)) return 0;
    vector<vector<ll>> bucket((size_t)K);
    bool *isDigit = new bool[2 * M + 1];
    for (int i = 0; i <= 2 * M; ++i) isDigit[i] = false;
    for (int i = 0; i < D; ++i) {
        ll x; cin >> x;
        ll r = x % K; if (r < 0) r += K;
        bucket[(size_t)r].push_back(x);
        isDigit[x + M] = true;
    }
    while (Q--) {
        ll n; cin >> n;
        unordered_set<ll, SplitMixHash> vis;
        vis.reserve(1024);
        vector<Frame> st;
        st.reserve(1024);
        st.push_back(Frame(n, 0, 0));
        vis.insert(n);
        bool found = false;
        while (!st.empty()) {
            Frame &f = st.back();
            if (f.s >= -M && f.s <= M && isDigit[f.s + M]) {
                vector<ll> digs;
                digs.reserve(st.size());
                for (size_t i = 1; i < st.size(); ++i) digs.push_back(st[i].digit);
                digs.push_back(f.s);
                reverse(digs.begin(), digs.end());
                for (size_t i = 0; i < digs.size(); ++i) {
                    if (i) cout << ' ';
                    cout << digs[i];
                }
                cout << '\n';
                found = true;
                break;
            }
            ll r = f.s % K; if (r < 0) r += K;
            vector<ll> &bk = bucket[(size_t)r];
            if (f.idx >= (int)bk.size()) { st.pop_back(); continue; }
            ll d = bk[f.idx++];
            ll ns = (f.s - d) / K;
            if (vis.find(ns) == vis.end()) {
                vis.insert(ns);
                st.push_back(Frame(ns, 0, d));
            }
        }
        if (!found) cout << "IMPOSSIBLE\n";
    }
    delete[] isDigit;
    return 0;
}
