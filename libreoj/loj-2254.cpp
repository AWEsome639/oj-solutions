#include <bits/stdc++.h>
using namespace std;

/* sum over values x of get(l1,r1,x)*get(l2,r2,x).
   With F(t,x) = occurrences of x in the prefix of length t,
     sum_x F(a,x)F(b,x) =: g(a,b)
   and the answer is g(r1,r2) - g(l1-1,r2) - g(r1,l2-1) + g(l1-1,l2-1).
   All four terms are answered offline with Mo's algorithm over the point
   (a,b): adding an element of value v to the first prefix adds cnt2[v] to g,
   and symmetrically for the second prefix. */

struct Qry { int a, b, id, sign, blk; };

int N, Q;
int arr[100005];
int cnt1[100005], cnt2[100005];
long long gcur;
long long res[100005];

static inline void addA(int v) { gcur += cnt2[v]; ++cnt1[v]; }
static inline void delA(int v) { --cnt1[v]; gcur -= cnt2[v]; }
static inline void addB(int v) { gcur += cnt1[v]; ++cnt2[v]; }
static inline void delB(int v) { --cnt2[v]; gcur -= cnt1[v]; }

int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 1; i <= N; ++i) scanf("%d", &arr[i]);
    if (scanf("%d", &Q) != 1) return 0;
    vector<Qry> qs;
    qs.reserve(4 * Q + 5);
    for (int i = 0; i < Q; ++i) {
        int l1, r1, l2, r2;
        scanf("%d %d %d %d", &l1, &r1, &l2, &r2);
        qs.push_back((Qry){r1, r2, i, 1, 0});
        qs.push_back((Qry){l1 - 1, r2, i, -1, 0});
        qs.push_back((Qry){r1, l2 - 1, i, -1, 0});
        qs.push_back((Qry){l1 - 1, l2 - 1, i, 1, 0});
    }
    int blk = max(1, (int)(N / max(1.0, sqrt((double)qs.size()))));
    for (size_t i = 0; i < qs.size(); ++i) qs[i].blk = qs[i].a / blk;
    sort(qs.begin(), qs.end(), [](const Qry& x, const Qry& y) {
        if (x.blk != y.blk) return x.blk < y.blk;
        if (x.blk & 1) return x.b > y.b;
        return x.b < y.b;
    });

    int ca = 0, cb = 0;
    for (size_t i = 0; i < qs.size(); ++i) {
        while (ca < qs[i].a) { ++ca; addA(arr[ca]); }
        while (ca > qs[i].a) { delA(arr[ca]); --ca; }
        while (cb < qs[i].b) { ++cb; addB(arr[cb]); }
        while (cb > qs[i].b) { delB(arr[cb]); --cb; }
        res[qs[i].id] += (long long)qs[i].sign * gcur;
    }
    for (int i = 0; i < Q; ++i) printf("%lld\n", res[i]);
    return 0;
}
