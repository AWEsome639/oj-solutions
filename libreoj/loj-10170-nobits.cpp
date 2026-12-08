// LOJ-10170 「一本通 5.4 例 1」国王 (SGU 223)
// n*n 棋盘放 k 个互不攻击（八向相邻）的国王的方案数。n<=10,k<=n^2。
// 状压 DP：预处理同行合法掩码（无相邻 1），逐行转移，相邻行需满足 mask&up==0 且斜向不冲突。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef unsigned __int128 u128;
static void print128(u128 x) {
    if (x == 0) { putchar('0'); putchar('\n'); return; }
    char buf[64]; int p = 0;
    while (x > 0) { buf[p++] = char('0' + (int)(x % 10)); x /= 10; }
    while (p > 0) putchar(buf[--p]);
    putchar('\n');
}
int main() {
    int n, K;
    if (scanf("%d %d", &n, &K) != 2) return 0;
    int full = 1 << n;
    vector<int> msks; vector<int> bits;
    for (int m = 0; m < full; m++) {
        if (m & (m << 1)) continue;
        msks.push_back(m); bits.push_back(__builtin_popcount((unsigned)m));
    }
    int S = (int)msks.size();
    if (K > n * n) { printf("0\n"); return 0; }
    vector<vector<u128>> cur(S, vector<u128>(K + 1, 0)), nxt;
    for (int i = 0; i < S; i++) if (bits[i] <= K) cur[i][bits[i]] = 1;   // 第一行
    for (int row = 2; row <= n; row++) {
        nxt.assign(S, vector<u128>(K + 1, 0));
        for (int i = 0; i < S; i++) {
            int mi = msks[i];
            for (int j = 0; j < S; j++) {
                int mj = msks[j];
                if (mi & mj) continue;
                if (mi & (mj << 1)) continue;
                if ((mi << 1) & mj) continue;
                for (int c = 0; c + bits[i] <= K; c++) {
                    if (cur[j][c] == 0) continue;
                    nxt[i][c + bits[i]] += cur[j][c];
                }
            }
        }
        cur.swap(nxt);
    }
    u128 ans = 0;
    for (int i = 0; i < S; i++) ans += cur[i][K];
    print128(ans);
    return 0;
}
