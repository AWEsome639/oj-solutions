#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MAXS = 31;
int main() {
    int n; if (scanf("%d", &n) != 1) return 1;
    vector<int> A(n);
    for (int i = 0; i < n; i++) scanf("%d", &A[i]);
    int m; scanf("%d", &m);
    vector<int> B(m);
    for (int i = 0; i < m; i++) scanf("%d", &B[i]);
    ll k; scanf("%lld", &k);
    ll total = 0;
    for (int i = 0; i < n; i++) if (A[i]) total += (ll)(A[i] & -A[i]);
    sort(A.begin(), A.end()); sort(B.begin(), B.end());
    vector<int> vals; vals.reserve(n + m);
    for (int i = 0; i < n; i++) if (A[i]) vals.push_back(A[i]);
    for (int i = 0; i < m; i++) if (B[i]) vals.push_back(B[i]);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = vals.size();
    vector<ll> ca(V, 0), cb(V, 0);
    for (int i = 0; i < n; i++) if (A[i]) ca[lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin()]++;
    for (int i = 0; i < m; i++) if (B[i]) cb[lower_bound(vals.begin(), vals.end(), B[i]) - vals.begin()]++;
    static vector<int> ids[MAXS];      // indices in class
    static vector<int> seq[MAXS];      // b copies in consumption order
    static ll cbsum[MAXS];
    static size_t pos1[MAXS];
    for (int s = 0; s < MAXS; s++) { ids[s].clear(); seq[s].clear(); cbsum[s] = 0; pos1[s] = 0; }
    for (int i = 0; i < V; i++) {
        int s = __builtin_ctz(vals[i]); if (s >= MAXS) s = MAXS - 1;
        ids[s].push_back(i); cbsum[s] += cb[i];
    }
    for (int s = 0; s < MAXS; s++) {
        // tier A: ca==0 (all copies useless for exact)
        for (size_t q = 0; q < ids[s].size(); q++) { int i = ids[s][q]; if (ca[i] == 0) for (ll t = 0; t < cb[i]; t++) seq[s].push_back(i); }
        // tier B: surplus copies beyond exact matching
        for (size_t q = 0; q < ids[s].size(); q++) { int i = ids[s][q]; if (ca[i] > 0 && cb[i] > ca[i]) for (ll t = 0; t < cb[i] - ca[i]; t++) seq[s].push_back(i); }
        // tier C: matchable core
        for (size_t q = 0; q < ids[s].size(); q++) { int i = ids[s][q]; if (ca[i] > 0) { ll core = min(ca[i], cb[i]); for (ll t = 0; t < core; t++) seq[s].push_back(i); } }
    }
    ll save = 0, ops = 0;
    int ptr = 0;
    for (int s = MAXS - 1; s >= 0; s--) {
        if (ids[s].empty()) continue;
        for (size_t q = 0; q < ids[s].size(); q++) {
            int i = ids[s][q];
            if (!ca[i] || !cb[i]) continue;
            ll x = min(min(ca[i], cb[i]), k - ops);
            if (x <= 0) continue;
            save += x * (1LL << s);
            ops += x; ca[i] -= x; cb[i] -= x; cbsum[s] -= x;
        }
        ll rem = 0;
        for (size_t q = 0; q < ids[s].size(); q++) rem += ca[ids[s][q]];
        while (rem > 0 && ops < k) {
            while (ptr < s && cbsum[ptr] == 0) ptr++;
            if (ptr >= s) break;
            ll take = min(min(rem, cbsum[ptr]), k - ops);
            save += take * ((1LL << s) - (1LL << ptr));
            ops += take; rem -= take;
            for (ll t = 0; t < take; t++) {
                int i = seq[ptr][pos1[ptr]++];
                cb[i]--;
            }
            cbsum[ptr] -= take;
            if (cbsum[ptr] == 0) ptr++;
        }
    }
    printf("%lld\n", total - save);
    return 0;
}
