#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> VI;

struct VecHash {
    size_t operator()(const VI &v) const {
        unsigned long long h = 1469598103934665603ULL;
        for (size_t i = 0; i < v.size(); ++i) {
            h ^= (unsigned long long)(unsigned)(v[i] + 0x9e3779b9);
            h *= 1099511628211ULL;
        }
        return (size_t)h;
    }
};

const ll INF = 1000000000000000000LL;
const ll MAX_ANS = 169073741990LL;
static unordered_map<VI, pair<ll,int>, VecHash> states[105];

int main() {
    freopen("book.in", "r", stdin);
    freopen("book.out", "w", stdout);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<vector<ll> > qw(T);
    vector<int> qn(T);
    int maxN = 1;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        scanf("%d", &n);
        qn[tc] = n;
        qw[tc].resize(n);
        for (int i = 0; i < n; ++i) scanf("%lld", &qw[tc][i]);
        if (n > maxN) maxN = n;
    }

    // states[n]: c-multiset (sorted ascending) -> (min S, lower bound of last split count)
    for (int i = 1; i <= maxN; ++i) states[i].reserve(4096);
    {
        VI v(1, 0);
        states[1][v] = make_pair(0LL, 1);
    }
    for (int n = 1; n <= maxN; ++n) {
        for (auto &cur : states[n]) {
            const VI &vec = cur.first;
            ll cur_cost = cur.second.first;
            int lim = cur.second.second;
            for (int cnt = lim; cnt <= n && n + cnt <= maxN; ++cnt) {
                ll new_cost = 2 * cur_cost + cnt + (n - 2);
                if (new_cost > MAX_ANS) break;
                VI nv;
                nv.reserve(n + cnt);
                int i = 0, j = 0;
                while (i < n || j < cnt) {
                    int a = (i < n) ? vec[i] : INT_MAX;
                    int b = (j < cnt) ? vec[j] + 1 : INT_MAX;
                    if (a <= b) { nv.push_back(a); ++i; }
                    else { nv.push_back(b); ++j; }
                }
                int nn = n + cnt;
                auto it = states[nn].find(nv);
                if (it != states[nn].end()) {
                    pair<ll,int> &info = it->second;
                    if (new_cost < info.first) { info.first = new_cost; info.second = cnt; }
                    else if (new_cost == info.first && cnt < info.second) info.second = cnt;
                } else {
                    states[nn][nv] = make_pair(new_cost, cnt);
                }
            }
        }
    }

    for (int tc = 0; tc < T; ++tc) {
        int n = qn[tc];
        vector<ll> w = qw[tc];
        sort(w.begin(), w.end(), greater<ll>());
        ll ans = INF;
        for (auto &state : states[n]) {
            const VI &c = state.first;
            ll sum = state.second.first;
            for (int i = 0; i < n && sum < ans; ++i) sum += w[i] * (ll)c[i];
            if (sum < ans) ans = sum;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
