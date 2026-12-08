// LOJ 557 「Antileaf's Round」你这衣服租来的吗
// 区间赋值 + 询问区间内第 k 个 v 的下标，强制在线（所有整数异或上次答案）。
// 分块：整块用一个 lazy 标记；非 lazy 块维护「值 -> 个数」的哈希表。
// 查询按块累加 v 的个数，定位到块后再逐格扫描。O(n sqrt n + m sqrt n)。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <unordered_map>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static int n, m, BS, NB;
static int arr[MAXN];
static int blkL[MAXN], blkR[MAXN];   // 每块的范围
static bool lazyFlag[MAXN];
static int lazyVal[MAXN];
static unordered_map<int, int> cntMap[MAXN];

static void buildBlock(int b) {
    cntMap[b].clear();
    for (int i = blkL[b]; i <= blkR[b]; i++) cntMap[b][arr[i]]++;
    lazyFlag[b] = false;
}
static void pushDown(int b) {
    if (!lazyFlag[b]) return;
    for (int i = blkL[b]; i <= blkR[b]; i++) arr[i] = lazyVal[b];
    lazyFlag[b] = false;
    buildBlock(b);
}

static void assignRange(int l, int r, int v) {
    int b0 = (l - 1) / BS, b1 = (r - 1) / BS;
    for (int b = b0; b <= b1; b++) {
        if (l <= blkL[b] && blkR[b] <= r) {
            lazyFlag[b] = true;
            lazyVal[b] = v;
            continue;
        }
        pushDown(b);
        int lo = max(l, blkL[b]), hi = min(r, blkR[b]);
        for (int i = lo; i <= hi; i++) {
            int old = arr[i];
            if (old == v) continue;
            unordered_map<int, int>::iterator it = cntMap[b].find(old);
            if (it != cntMap[b].end()) { if (--it->second == 0) cntMap[b].erase(it); }
            cntMap[b][v]++;
            arr[i] = v;
        }
    }
}

static long long queryKth(int l, int r, long long k, int v) {
    long long need = k;
    int b0 = (l - 1) / BS, b1 = (r - 1) / BS;
    for (int b = b0; b <= b1; b++) {
        bool full = (l <= blkL[b] && blkR[b] <= r);
        if (full && lazyFlag[b]) {
            if (lazyVal[b] == v) {
                long long len = blkR[b] - blkL[b] + 1;
                if (need <= len) return blkL[b] + need - 1;
                need -= len;
            }
            continue;
        }
        if (full && !lazyFlag[b]) {
            unordered_map<int, int>::iterator it = cntMap[b].find(v);
            long long c = (it == cntMap[b].end()) ? 0 : it->second;
            if (need > c) { need -= c; continue; }
            // 在本块内找第 need 个
            for (int i = blkL[b]; i <= blkR[b]; i++)
                if (arr[i] == v) { if (--need == 0) return i; }
            continue;
        }
        // 部分块：若整块 lazy 则直接算，否则逐格（arr 在 lazy 块里是旧值，不能读）
        int lo = max(l, blkL[b]), hi = min(r, blkR[b]);
        if (lazyFlag[b]) {
            if (lazyVal[b] == v) {
                long long len = hi - lo + 1;
                if (need <= len) return lo + need - 1;
                need -= len;
            }
            continue;
        }
        for (int i = lo; i <= hi; i++)
            if (arr[i] == v) { if (--need == 0) return i; }
    }
    return 0;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &arr[i]);
    BS = (int)sqrt((double)n) + 1;
    if (BS > n) BS = n;
    NB = (n + BS - 1) / BS;
    for (int b = 0; b < NB; b++) {
        blkL[b] = b * BS + 1;
        blkR[b] = min(n, (b + 1) * BS);
        lazyFlag[b] = false;
        buildBlock(b);
    }
    long long lastans = 0;
    char op[8];
    for (int qi = 0; qi < m; qi++) {
        scanf("%s", op);
        if (op[0] == 'M') {
            long long l, r, v;
            scanf("%lld %lld %lld", &l, &r, &v);
            l ^= lastans; r ^= lastans; v ^= lastans;
            assignRange((int)l, (int)r, (int)v);
        } else {
            long long l, r, k, v;
            scanf("%lld %lld %lld %lld", &l, &r, &k, &v);
            l ^= lastans; r ^= lastans; k ^= lastans; v ^= lastans;
            long long ans = queryKth((int)l, (int)r, k, (int)v);
            printf("%lld\n", ans);
            lastans = ans;
        }
    }
    return 0;
}
