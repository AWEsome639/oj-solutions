#include <bits/stdc++.h>
using namespace std;

/* JOI 2014 "History": answer = max over values t of t * count(t) in a range.
   Rollback Mo's algorithm: sort queries by block of the left end, process the
   right end with additions only (the answer only grows), and handle the short
   left part with temporary additions that are rolled back afterwards. */

struct Qry { int l, r, id; };

int N, Qn;
int a[100005], val[100005];
int cnt[100005], bcnt[100005];
long long ansv[100005];

int main() {
    if (scanf("%d %d", &N, &Qn) != 1 + 1) return 0;
    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
    /* coordinate compression, remembering the original values */
    {
        vector<int> s(a, a + N);
        sort(s.begin(), s.end());
        s.erase(unique(s.begin(), s.end()), s.end());
        for (int i = 0; i < N; ++i) {
            int id = (int)(lower_bound(s.begin(), s.end(), a[i]) - s.begin());
            val[id] = a[i];
            a[i] = id;
        }
    }
    vector<Qry> qs(Qn);
    for (int i = 0; i < Qn; ++i) {
        int l, r;
        scanf("%d %d", &l, &r);
        qs[i].l = l - 1; qs[i].r = r - 1; qs[i].id = i;
    }
    int B = max(1, (int)(N / sqrt((double)max(1, Qn))));
    sort(qs.begin(), qs.end(), [&](const Qry& x, const Qry& y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        return x.r < y.r;
    });

    vector<int> vis(N, -1);
    int stamp = 0;
    int idx = 0;
    long long curAns = 0;
    while (idx < Qn) {
        int b = qs[idx].l / B;
        int blockEnd = min(N - 1, (b + 1) * B - 1);
        int curR = blockEnd;
        curAns = 0;
        for (int i = 0; i < N; ++i) cnt[i] = 0;
        int j = idx;
        while (j < Qn && qs[j].l / B == b) {
            if (qs[j].r <= blockEnd) {
                /* inside the block: brute force with a timestamp array */
                ++stamp;
                long long best = 0;
                for (int i = qs[j].l; i <= qs[j].r; ++i) {
                    int v = a[i];
                    if (vis[v] != stamp) { vis[v] = stamp; bcnt[v] = 0; }
                    ++bcnt[v];
                    long long cand = (long long)val[v] * bcnt[v];
                    if (cand > best) best = cand;
                }
                ansv[qs[j].id] = best;
            } else {
                while (curR < qs[j].r) {
                    ++curR;
                    int v = a[curR];
                    ++cnt[v];
                    long long cand = (long long)val[v] * cnt[v];
                    if (cand > curAns) curAns = cand;
                }
                long long saved = curAns;
                for (int i = qs[j].l; i <= blockEnd; ++i) {
                    int v = a[i];
                    ++cnt[v];
                    long long cand = (long long)val[v] * cnt[v];
                    if (cand > curAns) curAns = cand;
                }
                ansv[qs[j].id] = curAns;
                for (int i = qs[j].l; i <= blockEnd; ++i) --cnt[a[i]];
                curAns = saved;
            }
            ++j;
        }
        idx = j;
    }
    for (int i = 0; i < Qn; ++i) printf("%lld\n", ansv[i]);
    return 0;
}
