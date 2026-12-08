// LOJ 10224 「一本通 6.5 练习 2」GT 考试（KMP 自动机 + 矩阵快速幂）
// 状态 = 当前已匹配不吉利串的前缀长度（0..m-1）；拼一个数字做 KMP 转移，到 m 即非法。
// 转移矩阵自乘 n 次，答案 = 第 0 行之和（模 K）。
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

typedef long long ll;
ll n;
int m;
ll K;
string s;
int failArr[25];
ll go[25][10];
int sz;
ll A[25][25], B[25][25], C[25][25];

void mul(ll X[25][25], ll Y[25][25]) {
    for (int i = 0; i < sz; i++)
        for (int j = 0; j < sz; j++) {
            ll acc = 0;
            for (int k = 0; k < sz; k++) acc += X[i][k] * Y[k][j] % K;
            C[i][j] = acc % K;
        }
    for (int i = 0; i < sz; i++)
        for (int j = 0; j < sz; j++) X[i][j] = C[i][j];
}

int main() {
    scanf("%lld %d %lld", &n, &m, &K);
    char buf[64];
    scanf("%s", buf);
    s = buf;
    s.resize(m, '0');   // 防御性：m 位

    // KMP fail
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && s[i] != s[j]) j = failArr[j];
        if (s[i] == s[j]) j++;
        failArr[i + 1] = j;
    }
    sz = m;
    for (int j = 0; j < m; j++)
        for (int d = 0; d < 10; d++) {
            int k = j;
            while (k > 0 && s[k] != char('0' + d)) k = failArr[k];
            if (s[k] == char('0' + d)) k++;
            if (k == m) go[j][d] = -1;      // 出现不吉利串，丢弃
            else go[j][d] = k;
        }

    for (int a = 0; a < sz; a++)
        for (int b = 0; b < sz; b++) A[a][b] = 0;
    for (int a = 0; a < sz; a++)
        for (int d = 0; d < 10; d++)
            if (go[a][d] >= 0) A[a][(int)go[a][d]]++;

    // 单位矩阵
    for (int a = 0; a < sz; a++)
        for (int b = 0; b < sz; b++) B[a][b] = (a == b);
    ll e = n;
    while (e > 0) {
        if (e & 1) mul(B, A);
        mul(A, A);
        e >>= 1;
    }
    ll ans = 0;
    for (int b = 0; b < sz; b++) ans = (ans + B[0][b]) % K;
    printf("%lld\n", ans % K);
    return 0;
}
