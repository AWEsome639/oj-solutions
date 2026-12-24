#include <bits/stdc++.h>
using namespace std;
struct Query { int l, r, idx, block; long long k; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> raw(N);
    for (int i = 0; i < N; ++i) cin >> raw[i];
    vector<long long> vals = raw;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> a(N);
    for (int i = 0; i < N; ++i) a[i] = (int)(lower_bound(vals.begin(), vals.end(), raw[i]) - vals.begin());
    int B = max(1, (int)(N / max(1.0, sqrt((double)max(1, Q)))));
    vector<Query> qs(Q);
    for (int i = 0; i < Q; ++i) {
        int l, r; long long k;
        cin >> l >> r >> k;
        --l; --r;
        qs[i] = {l, r, i, l / B, k};
    }
    sort(qs.begin(), qs.end(), [](const Query &x, const Query &y) {
        if (x.block != y.block) return x.block < y.block;
        if (x.block & 1) return x.r > y.r;
        return x.r < y.r;
    });
    int M = (int)vals.size();
    vector<int> cnt(M, 0), freqCnt(N + 1, 0);
    int maxFreq = 0;
    auto add = [&](int p) {
        int x = a[p];
        int c = cnt[x];
        if (c > 0) freqCnt[c]--;
        cnt[x] = c + 1;
        freqCnt[c + 1]++;
        if (c + 1 > maxFreq) maxFreq = c + 1;
    };
    auto rem = [&](int p) {
        int x = a[p];
        int c = cnt[x];
        freqCnt[c]--;
        cnt[x] = c - 1;
        if (c - 1 > 0) freqCnt[c - 1]++;
        if (c == maxFreq && freqCnt[c] == 0) maxFreq--;
    };
    vector<char> ans(Q, 0);
    int curL = 0, curR = -1;
    for (const Query &q : qs) {
        while (curL > q.l) add(--curL);
        while (curR < q.r) add(++curR);
        while (curL < q.l) rem(curL++);
        while (curR > q.r) rem(curR--);
        long long len = q.r - q.l + 1;
        ans[q.idx] = ((long long)maxFreq * q.k >= len);
    }
    string out;
    out.reserve((size_t)Q * 4);
    for (int i = 0; i < Q; ++i) {
        if (ans[i]) out += "YES\n";
        else out += "NO\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
