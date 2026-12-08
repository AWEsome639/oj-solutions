// LOJ P5483 「UOI 2016 Stage 4 Day1」拉夫鲁什卡与数组划分
// gcd(a_i,a_j)>1 的两点必须分居两组 -> 带奇偶并查集判二分图。
// 不合法：某素数出现 >=3 次（三角形），或出现奇环 -> -1。
// 合法：各连通块独立取较大的颜色类使其入 b（最大化 |b|）；两类等大则取含块内最小下标的
// 那一类（使 b 的升序序列字典序最小）。
#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

static const int MAXA = 2000001;
static int spf[MAXA];
static int fst[MAXA], pcnt[MAXA];
static int par[100005], rel[100005];

static int find(int x, int &r) {
    if (par[x] == x) { r = 0; return x; }
    int rp;
    int root = find(par[x], rp);
    r = rp ^ rel[x];
    par[x] = root; rel[x] = r;
    return root;
}

int main() {
    for (int i = 2; i < MAXA; i++)
        if (!spf[i]) for (int j = i; j < MAXA; j += i) if (!spf[j]) spf[j] = i;

    int Z;
    if (scanf("%d", &Z) != 1) return 0;
    while (Z--) {
        int N;
        if (scanf("%d", &N) != 1) return 0;
        vector<int> a(N + 1);
        for (int i = 1; i <= N; i++) scanf("%d", &a[i]);

        for (int i = 1; i <= N; i++) { par[i] = i; rel[i] = 0; }
        bool bad = false;
        for (int i = 1; i <= N && !bad; i++) {
            int x = a[i];
            while (x > 1) {
                int p = spf[x];
                while (x % p == 0) x /= p;
                if (++pcnt[p] > 2) { bad = true; break; }     // 同一素数 >=3 个数 -> 三角形
                if (fst[p] == 0) { fst[p] = i; }
                else {
                    int u = fst[p], r1, r2;
                    int ru = find(u, r1), ri = find(i, r2);
                    if (ru == ri) { if ((r1 ^ r2) != 1) { bad = true; break; } }
                    else { par[ru] = ri; rel[ru] = r1 ^ r2 ^ 1; }
                }
            }
        }
        if (bad) printf("-1\n");
        else {
            vector<int> c0(N + 1, 0), c1(N + 1, 0), minIdx(N + 1, 0), minCol(N + 1, 0), colr(N + 1, 0);
            for (int i = 1; i <= N; i++) {
                int r;
                int root = find(i, r);
                colr[i] = r;
                if (r) c1[root]++; else c0[root]++;
                if (minIdx[root] == 0) { minIdx[root] = i; minCol[root] = r; }
            }
            vector<int> chosen(N + 1, -1);
            for (int i = 1; i <= N; i++) {
                int root = find(i, colr[i]);
                if (chosen[root] != -1) continue;
                if (c0[root] > c1[root]) chosen[root] = 0;
                else if (c1[root] > c0[root]) chosen[root] = 1;
                else chosen[root] = minCol[root];
            }
            vector<int> out;
            for (int i = 1; i <= N; i++) {
                int r;
                int root = find(i, r);
                if (r == chosen[root]) out.push_back(i);
            }
            printf("%d\n", (int)out.size());
            for (size_t k = 0; k < out.size(); k++) printf("%d%c", out[k], k + 1 == out.size() ? '\n' : ' ');
            if (out.empty()) printf("\n");
        }
        // 清理本回合用到的素数表
        for (int i = 1; i <= N; i++) {
            int x = a[i];
            while (x > 1) { int p = spf[x]; while (x % p == 0) x /= p; pcnt[p] = 0; fst[p] = 0; }
        }
    }
    return 0;
}
