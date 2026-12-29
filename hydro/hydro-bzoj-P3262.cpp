#include <bits/stdc++.h>
using namespace std;
struct Point { int s, c, m, cnt; long long res; };
static const int MAXK = 200000 + 5;
int bit[MAXK];
int Kmax;
void bitAdd(int i, int v) { for (; i <= Kmax; i += i & -i) bit[i] += v; }
int bitSum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
vector<Point> pts, tmp;
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        while (i <= mid && pts[i].c <= pts[j].c) {
            bitAdd(pts[i].m, pts[i].cnt);
            i++;
        }
        pts[j].res += bitSum(pts[j].m);
    }
    for (int t = l; t < i; t++) bitAdd(pts[t].m, -pts[t].cnt);
    // merge by c
    int p = l, q = mid + 1, tot = l;
    while (p <= mid && q <= r) {
        if (pts[p].c <= pts[q].c) tmp[tot++] = pts[p++];
        else tmp[tot++] = pts[q++];
    }
    while (p <= mid) tmp[tot++] = pts[p++];
    while (q <= r) tmp[tot++] = pts[q++];
    for (int t = l; t <= r; t++) pts[t] = tmp[t];
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N >> Kmax)) return 0;
    vector<Point> raw(N);
    for (int i = 0; i < N; i++) cin >> raw[i].s >> raw[i].c >> raw[i].m;
    sort(raw.begin(), raw.end(), [](const Point &a, const Point &b) {
        if (a.s != b.s) return a.s < b.s;
        if (a.c != b.c) return a.c < b.c;
        return a.m < b.m;
    });
    pts.clear();
    for (int i = 0; i < N; ) {
        int j = i;
        while (j < N && raw[j].s == raw[i].s && raw[j].c == raw[i].c && raw[j].m == raw[i].m) j++;
        pts.push_back({raw[i].s, raw[i].c, raw[i].m, j - i, 0});
        i = j;
    }
    int M = (int)pts.size();
    tmp.resize(M);
    cdq(0, M - 1);
    vector<long long> ans(N + 1, 0);
    for (int i = 0; i < M; i++) {
        long long level = pts[i].res + pts[i].cnt - 1;
        if (level >= 0 && level < N) ans[(int)level] += pts[i].cnt;
    }
    for (int i = 0; i < N; i++) cout << ans[i] << "\n";
    return 0;
}
