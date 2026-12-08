// UOJ #921 【NOIP2024】编辑字符串
// 标准输入输出，非交互。T 组数据，n <= 1e5。
//
// 记 tot_k = s_k 中 '1' 的个数。对位置 i，令 a_i / b_i 为 s1 / s2 最终的字符。
// s1 的一个交换块（t1 的极大 1 段，或 t1=0 的单点）内 '1' 的个数是固定的；
// 反解可得：匹配数 = n - tot_1 - tot_2 + 2*F，
// 其中 F 为如下二部图的最大流：左侧为 s1 的块（容量 = 该块 '1' 的个数），
// 右侧为 s2 的块（容量同），每个 "细胞"（两串块划分的公共细块）是一条容量为长度的边。
// 边按位置排列时左右块编号都单调不减 => 从左到右贪心取满即为最大流。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static char s1[100005], s2[100005], t1[100005], t2[100005];
static int id1[100005], id2[100005];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        scanf("%s %s %s %s", s1, s2, t1, t2);

        // 块编号：t=1 的极大连续段为一块；t=0 的每个位置单独成块（不可移动，且是分隔物）
        vector<int> cap1, cap2;
        int nb = 0;
        for (int i = 0; i < n; i++) {
            if (i == 0 || !(t1[i] == '1' && t1[i - 1] == '1')) { cap1.push_back(0); nb++; }
            id1[i] = nb - 1;
            if (s1[i] == '1') cap1[nb - 1]++;
        }
        nb = 0;
        for (int i = 0; i < n; i++) {
            if (i == 0 || !(t2[i] == '1' && t2[i - 1] == '1')) { cap2.push_back(0); nb++; }
            id2[i] = nb - 1;
            if (s2[i] == '1') cap2[nb - 1]++;
        }

        long long tot1 = 0, tot2 = 0;
        for (int x : cap1) tot1 += x;
        for (int x : cap2) tot2 += x;

        // 最大流：细胞按位置扫描，块编号双侧单调 => 贪心取满最优
        vector<int> rem1 = cap1, rem2 = cap2;
        long long F = 0;
        int i = 0;
        while (i < n) {
            int j = i;
            while (j + 1 < n && id1[j + 1] == id1[i] && id2[j + 1] == id2[i]) j++;
            int k = j - i + 1;
            int a = id1[i], b = id2[i];
            int take = min(k, min(rem1[a], rem2[b]));
            rem1[a] -= take;
            rem2[b] -= take;
            F += take;
            i = j + 1;
        }

        printf("%lld\n", (long long)n - tot1 - tot2 + 2LL * F);
    }
    return 0;
}
