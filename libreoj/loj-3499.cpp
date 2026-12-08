// LOJ-3499 「联合省选 2021 A | B」卡牌游戏
// 目标：每张牌从 {a_i, b_i} 里选一个朝上（选 b_i 记 1 次翻面，翻面总数 <= m），
// 最小化 (最大值 - 最小值)。把所有 2n 个面值排序，枚举数值窗口 [L,R]：
// 每张牌必须至少有一个面值落在窗口内；若 a_i 在窗口内则免费，否则必须翻面。
// 代价关于窗口扩张单调不增 ⇒ 双指针滑动窗口，记录满足 (每张牌都有面值在窗口内 && 翻面数 <= m)
// 的最小宽度。
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

struct Ev {
    int v;    // 数值
    int c;    // 卡牌编号
    int s;    // 0 = 正面 a，1 = 背面 b
    bool operator<(const Ev &o) const { return v < o.v; }
};

static char buf[1 << 20];
static int bl = 0, bp = 0;

inline int gc() {
    if (bp == bl) {
        bl = (int)fread(buf, 1, sizeof(buf), stdin);
        bp = 0;
        if (bl <= 0) return -1;
    }
    return buf[bp++];
}
inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = x;
    return true;
}

int main() {
    int n, m;
    if (!readInt(n) || !readInt(m)) return 0;
    vector<Ev> ev;
    ev.resize((size_t)n * 2);
    for (int i = 0; i < n; i++) { readInt(ev[i].v); ev[i].c = i; ev[i].s = 0; }
    for (int i = 0; i < n; i++) { readInt(ev[i + n].v); ev[i + n].c = i; ev[i + n].s = 1; }
    sort(ev.begin(), ev.end());

    vector<unsigned char> cnt((size_t)n, 0);  // 每张牌当前窗口内的面值个数 (0..2)
    int bad = n;                              // 还没有任何面值进入窗口的牌数
    int cost = 0;                             // 只有背面 b 在窗口内、因而必须翻面的牌数
    long long ans = -1;
    int l = 0;
    const int tot = 2 * n;
    for (int r = 0; r < tot; r++) {
        // 加入 ev[r]
        int c = ev[r].c, s = ev[r].s;
        if (cnt[c] == 0) {
            bad--;
            if (s == 1) cost++;
        } else if (cnt[c] == 1) {
            if (s == 0) cost--;   // 原来窗口里只有 b，现在 a 也进来了 ⇒ 这张牌不必翻面
        }
        cnt[c]++;
        while (bad == 0 && cost <= m) {
            long long w = (long long)ev[r].v - ev[l].v;
            if (ans < 0 || w < ans) ans = w;
            // 移除 ev[l]
            int lc = ev[l].c, ls = ev[l].s;
            cnt[lc]--;
            if (cnt[lc] == 0) {
                bad++;
                if (ls == 1) cost--;                     // b 离开后这张牌彻底空出
            } else if (cnt[lc] == 1 && ls == 0) {
                cost++;                                  // 只剩 b
            }
            l++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
