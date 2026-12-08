// P5736 【深基7.例2】质数筛
// n<=100, a_i<=1e5：埃氏筛后按顺序输出质数
#include <cstdio>

const int MAXV = 100000;
bool comp[MAXV + 1];   // comp[v] = true 表示合数

int main() {
    for (int i = 2; (long long)i * i <= MAXV; ++i) {
        if (!comp[i]) {
            for (int j = i * i; j <= MAXV; j += i) comp[j] = true;
        }
    }

    int n;
    if (scanf("%d", &n) != 1) return 0;

    bool first = true;
    for (int i = 0; i < n; ++i) {
        int v;
        if (scanf("%d", &v) != 1) break;
        if (v >= 2 && !comp[v]) {   // 1 不是质数
            if (!first) putchar(' ');
            printf("%d", v);
            first = false;
        }
    }
    putchar('\n');
    return 0;
}
