// UOJ #738 【统一省选2022】序列变换
// 括号树：第 i 层的点权多重集 B[i]；操作 1 = 把同层两点 a(吸收者)、b(下放者) 合并，
// 代价 x*w(a) + y*w(b)，b 落到下一层；操作 2 = 同层任意换序（免费）。
// 每层从浅到深处理，最终每层只剩 1 个点（链）。
// 每层代价 = (sz-2)*min + w(留在本层的点)。
//   x=0,y=0: 0
//   x=0,y=1: sum - max            （留 max 在本层）
//   x=1,y=1: (sz-2)*min + sum     （留 max 在本层）
//   x=1,y=0: 见下（按 sz 形态分两路取 min）
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <set>
#include <queue>
#include <algorithm>
using namespace std;

static const int MAXN = 400005;
static const long long INF = (long long)4e18;

int n, x, y;
static char s[2 * MAXN + 5];
static int w[MAXN];
static vector<long long> B[MAXN];   // B[i] = 嵌套深度 i 上的点权（i>=1）

int main() {
    // ---------------- 读入 ----------------
    {
        // 最坏输入 ~4.5MB（串 0.8MB + 4e5 个 8 位数），缓冲取 32MB 并读到 EOF
        static char *buf = (char *)malloc(1 << 25);
        size_t cap = (1 << 25) - 1, len = 0, rd;
        while (len < cap && (rd = fread(buf + len, 1, cap - len, stdin)) > 0) len += rd;
        buf[len] = 0;
        char *p = buf;
        n = (int)strtol(p, &p, 10);
        x = (int)strtol(p, &p, 10);
        y = (int)strtol(p, &p, 10);
        // 串
        while (*p && *p != '(' ) ++p;
        for (int i = 0; i < 2 * n; i++) s[i] = *p++;
        s[2 * n] = 0;
        for (int i = 0; i < n; i++) {
            while (*p && (*p < '0' || *p > '9')) ++p;
            w[i] = (int)strtol(p, &p, 10);
        }
    }
    // ---------------- 合法性（超限直接 abort） ----------------
    if (n < 2 || n > 400000 || (x != 0 && x != 1) || (y != 0 && y != 1)) abort();
    {
        int dep = 0;
        for (int i = 0; i < 2 * n; i++) {
            if (s[i] == '(') ++dep; else --dep;
            if (dep < 0) abort();
        }
        if (dep != 0) abort();
        for (int i = 0; i < n; i++) if (w[i] < 1 || w[i] > 10000000) abort();
    }
    // ---------------- 建括号树分层 ----------------
    {
        vector<int> st; st.reserve(n);
        int j = 0;
        for (int i = 0; i < 2 * n; i++) {
            if (s[i] == '(') { st.push_back(j++); }
            else {
                int idx = st.back(); st.pop_back();
                B[(int)st.size() + 1].push_back(w[idx]);
            }
        }
    }
    if (x == 0 && y == 0) { printf("0\n"); return 0; }

    if (x == 0 && y == 1) {
        priority_queue<long long> q; long long sum = 0, ans = 0;
        for (int i = 1; i < n; i++) {
            for (long long v : B[i]) { q.push(v); sum += v; }
            sum -= q.top(); q.pop();     // 最大的留在本层
            ans += sum;                  // 其余（都要下放）各付一次
        }
        printf("%lld\n", ans); return 0;
    }
    if (x == 1 && y == 1) {
        multiset<long long> S; long long sum = 0, ans = 0;
        for (int i = 1; i < n; i++) {
            for (long long v : B[i]) { S.insert(v); sum += v; }
            ans += (long long)((long long)S.size() - 2) * (*S.begin()) + sum;
            sum -= *S.rbegin(); S.erase(prev(S.end()));
        }
        printf("%lld\n", ans); return 0;
    }
    // ---------------- x=1,y=0 ----------------
    // 每层代价 = (sz-2)*min + w(留下者)，sz 形态只有"先 1、再 2、再 >=3"两段可贪，
    // 其余部分 min 段与"最大值留到最后（不付钱）"冲突，故两路模拟取 min。
    {
        static int sz[MAXN];
        static long long mn[MAXN], mx[MAXN];
        for (int i = 0; i <= n; i++) { mn[i] = INF; mx[i] = 0; }
        sz[0] = 1;
        for (int i = 1; i < n; i++) sz[i] = (int)B[i].size() + sz[i - 1] - 1;
        int u = 1, v;
        while (u < n && sz[u] == 1) u++;
        v = u;
        while (v < n && sz[v] == 2) v++;
        long long sum = 0;
        for (int i = u; i < n; i++) {
            if (i != v) { mn[i] = mn[i - 1]; mx[i] = mx[i - 1]; }
            for (long long val : B[i]) {
                sum += val;
                if (val < mn[i]) mn[i] = val;
                if (val > mx[i]) mx[i] = val;
            }
        }
        long long r1 = sum - mx[n - 1];                                  // 最小值一路下放
        long long r2 = sum - max(mx[n - 1], mx[v - 1]);                   // 最大值一路下放
        for (int i = v; i < n; i++) {
            r1 += (long long)(sz[i] - 2) * min(mn[i], mn[v - 1]);
            r2 += (long long)(sz[i] - 2) * mn[i];
        }
        printf("%lld\n", min(r1, r2));
    }
    return 0;
}
